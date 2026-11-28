/*
 * platform/ps2/main.c - the native PS2 build's entry point.
 *
 * Start-up, in order (docs/PLATFORM.md):
 *   1. IOP reset and module loading from EE memory (runtime/src/iop.c), then
 *      the USB storage stack and the game folder (runtime/src/storage.c):
 *      mass:/AC3EXT/, or host: under PCSX2.
 *   2. SIO2MAN + PADMAN from the console ROM, libpad on both ports.
 *   3. The GS (runtime GPU front end + GS backend) and the SPU2 (libsd +
 *      sdrdrv: the game's voices and the CD audio stream).
 *   4. DISC1.BIN opened as the game disc; ACE3.BIN loaded into guest RAM for
 *      its data (the code in it is not run: the game is our C).
 *   5. The game's frame loop: boot, then one phase step after another.
 *
 * Timing: the game advances the logical field clock itself (VSync in
 * platform/machine.c). At the end of each field the frame is presented and
 * the loop waits for the real vertical blank (runtime/src/gs_backend.c), so
 * the game runs at the PS1's speed; when a field overruns, the next ones
 * catch up instead of slowing the game down. Each field also flushes the
 * sound register batch and deferred memory card writes.
 */
#include "core/mem.h"
#include "core/state.h"
#include "flow/boot.h"
#include "flow/frame.h"
#include "flow/phase.h"
#include "platform/machine.h"

#include <kernel.h>
#include <loadfile.h>
#include <sifrpc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void iop_init(void);
const char *storage_init(const char *override);
FILE *storage_open_mode(const char *name, const char *mode);
int rt_display_init(void);   /* runtime/src/display.c, renamed in this build */
void rt_log(const char *fmt, ...);
void rt_fatal(const char *fmt, ...);

int disc_open(void);
void ps2_pad_init(void);
void ps2_pad_poll(u32 field, struct psx_pad pads[2]);
void card_store_tick(void);
void gpu_vblank(void);   /* runtime/src/gpu.c: present the field, wait for the real vblank */
int spu2_init(void);
void music_init(void);
void spu2_flush(void);
void spu2_report(void);

extern u8 g_ram[];                 /* guest RAM, shared with the runtime GPU */
static u8 scratchpad[MEM_SCRATCH_SIZE] __attribute__((aligned(64)));

/* Once per field: deferred memory card writes, and a heartbeat in the log
 * every ten seconds of game time (field count and the running phase). */
static u32 current_phase;
/* End of a field: show it and wait for the TV's vertical blank, which paces
 * the game at the PS1's 60 fields per second. */
extern int gte_subpixel_on, gte_widescreen_on, gte_note_on, gte_fast_on, g_terrain_fade, g_view_distance, g_gs_zbuffer;

static void on_vblank(u32 field)
{
    (void)field;
    gpu_vblank();
}

/* AC3EXT.CFG in the game folder: one "key=value" per line.
 *   widescreen=1   16:9 field of view (anamorphic: set the TV to 16:9 / full)
 *   subpixel=0     PS1-style whole-pixel vertices
 *   terrain_fade=0 terrain tiles pop in at the draw distance as on the PS1
 *   view_distance=N terrain drawn to 2^N times the original distance (0-3) */
static void read_options(void)
{
    gte_subpixel_on = 1;
    g_terrain_fade = 1;
    g_view_distance = 1;
    FILE *f = storage_open_mode("AC3EXT.CFG", "r");
    if (!f)
        return;
    char line[80];
    while (fgets(line, sizeof line, f)) {
        int v;
        if (sscanf(line, " widescreen = %d", &v) == 1)
            gte_widescreen_on = v != 0;
        else if (sscanf(line, " subpixel = %d", &v) == 1)
            gte_subpixel_on = v != 0;
        else if (sscanf(line, " terrain_fade = %d", &v) == 1)
            g_terrain_fade = v != 0;
        else if (sscanf(line, " zbuffer = %d", &v) == 1)
            g_gs_zbuffer = v != 0;
        else if (sscanf(line, " view_distance = %d", &v) == 1)
            g_view_distance = v < 0 ? 0 : v > 3 ? 3 : v;
    }
    fclose(f);
}

static void log_options(void)
{
    gte_note_on = gte_subpixel_on || g_terrain_fade || g_view_distance;
    gte_fast_on = gte_subpixel_on;   /* VU0 terrain projection with exact fractions */
    rt_log("options: widescreen %d, sub-pixel vertices %d, terrain fade %d, view distance %d, Z buffer %d\n",
           gte_widescreen_on, gte_subpixel_on, g_terrain_fade, g_view_distance, g_gs_zbuffer);
}

void pcprof_init(void);
void pcprof_dump(void);

static void on_field(void)
{
    card_store_tick();
    spu2_flush();   /* the field's sound register changes, in one RPC */
    if (g_psx.field % 600 == 0)
    {
        rt_log("field %u, phase %08X\n", (unsigned)g_psx.field, (unsigned)current_phase);
        pcprof_dump();
#ifdef AC3_TEST_SCRIPT
        spu2_report();
#endif
    }
}

/* Reads ACE3.BIN from the game folder into guest RAM. */
static int load_executable(void)
{
    FILE *f = storage_open_mode("ACE3.BIN", "rb");
    if (!f)
        return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    u8 *exe = size > 0 ? malloc((size_t)size) : NULL;
    int ok = exe && fread(exe, 1, (size_t)size, f) == (size_t)size && boot_load_executable(exe, (u32)size);
    free(exe);
    fclose(f);
    return ok;
}

int main(int argc, char **argv)
{
    rt_log("AC3ext native\n");
    iop_init();
    const char *base = storage_init(argc > 1 ? argv[1] : NULL);
    if (!base)
        rt_fatal("game files not found (need ACE3.BIN and DISC1.BIN in mass:/AC3EXT/ or host:)\n");
    rt_log("game files: %s\n", base);

    if (SifLoadModule("rom0:SIO2MAN", 0, NULL) < 0 || SifLoadModule("rom0:PADMAN", 0, NULL) < 0)
        rt_log("pad: could not load SIO2MAN/PADMAN\n");
    else
        ps2_pad_init();
    rt_display_init();
    spu2_init();   /* all sound: libsd + sdrdrv, voices and CD stream on SPU2 */

    g_mem_ram = g_ram;
    g_mem_scratch = scratchpad;
    psx_machine_init();
    g_psx.poll_input = ps2_pad_poll;
    g_psx.on_vblank = on_vblank;
    g_psx.on_field = on_field;

    if (!disc_open())
        rt_fatal("could not open DISC1.BIN (run tools/prepare_gamefiles.py)\n");
    if (!load_executable())
        rt_fatal("could not load ACE3.BIN\n");
    music_init();   /* remastered music, if MUSIC/ was prepared */
    read_options();
    log_options();
    pcprof_init();

    u32 phase = boot_game();
    for (;;) {
        current_phase = phase;
        if (!phase_run(phase))
            rt_fatal("phase %08X is not implemented\n", phase);
        phase = main_loop_step(g_ac3.phase_result);
    }
    return 0;
}

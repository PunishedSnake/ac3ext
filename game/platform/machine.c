/*
 * platform/machine.c - core PsyQ-level services on the logical field clock.
 * See platform/machine.h and docs/PLATFORM.md.
 */
#include "platform/machine.h"
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif
#include "core/hw.h"
#include "core/mem.h"

#include <string.h>

/* Runs a guest function (a game callback registered with a PsyQ service). */
u32 call_guest(u32 fn, u32 a0, u32 a1);

struct psx_machine g_psx;

/* NTSC: 263 horizontal blanks per field; root counter 1 counts hblanks,
 * counter 0 the system clock / 8 (approximated as 8 per hblank here, which
 * is all the game uses it for: coarse timing). */
#define HBLANKS_PER_FIELD 263u

/* Event descriptors handed to the game: base + slot. */
#define EVENT_DESC_BASE 0xF1000000u

/* VSync never spins longer than this many fields (10 s): guards a game wait
 * on something the machine will never deliver. */
#define VSYNC_GUARD_FIELDS 600

void psx_machine_init(void)
{
    memset(&g_psx, 0, sizeof g_psx);
    g_psx.pad_com = 1;
    for (int i = 0; i < 2; i++) {
        g_psx.pads[i].type = 0x73;
        g_psx.pads[i].lx = g_psx.pads[i].ly = g_psx.pads[i].rx = g_psx.pads[i].ry = 0x80;
    }
    g_psx.pads[0].connected = 1;
}

/* ---- pads ------------------------------------------------------------
 *
 * The game keeps a buffer per port and finds the controller's report there
 * every field, as the PS1's libpad left it. */

#define G_PADS       0x800BCB84u   /* pointer to the game's pad block: the two ports' reports first */
#define PAD_REPORT   0x22u

enum { PAD_STATE_DISCONNECTED = 0, PAD_STATE_STABLE = 6 };
enum { PAD_INFO_CUR_ID = 1, PAD_INFO_CUR_EX_ID = 2, PAD_INFO_CUR_EX_OFFS = 3, PAD_INFO_ID_TABLE = 4 };

static u32 pad_rx_buffer(int port)
{
    const u32 pads = mem_r32(G_PADS);
    return pads >= 0x80000000u && pads < 0x80200000u ? pads + PAD_REPORT * (u32)port : 0;
}

/* A PS1 pad report: status (0 = ok, 0xFF = no pad), type id, inverted
 * buttons, then for an analog pad right X/Y and left X/Y. */
static void pad_write_report(const struct psx_pad *p, u32 buf)
{
    if (!p->connected) {
        mem_w8(buf + 0, 0xFF);
        mem_w8(buf + 1, 0x00);
        mem_w8(buf + 2, 0xFF);
        mem_w8(buf + 3, 0xFF);
        return;
    }
    u16 inverted = (u16)~p->buttons;
    mem_w8(buf + 0, 0x00);
    mem_w8(buf + 1, p->type);
    mem_w8(buf + 2, inverted & 0xFF);
    mem_w8(buf + 3, inverted >> 8);
    if (p->type == 0x73) {
        mem_w8(buf + 4, p->rx);
        mem_w8(buf + 5, p->ry);
        mem_w8(buf + 6, p->lx);
        mem_w8(buf + 7, p->ly);
    }
}

static void pads_deliver(void)
{
    for (int port = 0; port < 2; port++) {
        u32 buf = pad_rx_buffer(port);
        if (buf)
            pad_write_report(&g_psx.pads[port], buf);
    }
}

/* The motor values the game keeps for a port (PadSetAct names the bytes
 * once; they are read every field): the small motor, then the big one. */
static struct { u32 data, len; } s_act[2];
void psx_pad_set_act(u32 port, u32 data, u32 len) { s_act[(port & 0x10) != 0].data = data; s_act[(port & 0x10) != 0].len = len; }
void psx_pad_actuators(int port, u8 *small, u8 *big)
{
    *small = *big = 0;
    if (port & 1) { extern u8 g_pad_two[2] __attribute__((weak)); if (&g_pad_two) { *small = g_pad_two[0]; *big = g_pad_two[1]; } return; }     /* (the second player's: logic/seat.c) */
    const u32 data = s_act[port & 1].data, len = s_act[port & 1].len;
    if (!g_psx.pad_com || data < 0x80000000u || data >= 0x80200000u) return;
    if (len > 0) *small = mem_r8(data);
    if (len > 1) *big = mem_r8(data + 1);
}

/* libpad port numbers: 0x00 = port 1, 0x10 = port 2. */
static const struct psx_pad *pad_of(u32 port)
{
    return &g_psx.pads[(port & 0x10) ? 1 : 0];
}

u32 psx_pad_get_state(u32 port)
{
    return pad_of(port)->connected ? PAD_STATE_STABLE : PAD_STATE_DISCONNECTED;
}

u32 psx_pad_info_mode(u32 port, u32 term, u32 offs)
{
    const struct psx_pad *p = pad_of(port);
    if (!p->connected)
        return 0;
    switch (term) {
    case PAD_INFO_CUR_ID:      return p->type >> 4;
    case PAD_INFO_CUR_EX_ID:   return p->type == 0x73 ? 7 : 0;  /* DualShock */
    case PAD_INFO_CUR_EX_OFFS: return 0;
    case PAD_INFO_ID_TABLE:    return offs == 0 ? (u32)(p->type >> 4) : 0;
    default:                   return 0;
    }
}

/* PadInfoAct: a DualShock has two actuators (small and large motor). */
u32 psx_pad_info_act(u32 port, u32 act, u32 term)
{
    (void)act; (void)term;
    return pad_of(port)->type == 0x73 ? 2 : 0;
}


u32 psx_pad_enable_com(u32 mode)
{
    u32 prev = g_psx.pad_com;
    g_psx.pad_com = mode;
    return prev;
}

/* ---- the field clock (libetc VSync, root counters) -------------------- */

u32 psx_field_count(void) { return g_psx.field; }

void psx_field_advance(void)
{
    /* (smooth_leave would undo what a field changes: voices, discs, pads) */
#ifdef AC3_TEST_SCRIPT
    extern int g_smooth_now;
    extern void rt_fatal(const char *fmt, ...);
    if (g_smooth_now) rt_fatal("a field passed while the game's RAM was half-way between two ticks\n");
#elif !defined(AC3_NATIVE_PS2)
    extern int g_smooth_now;
    if (g_smooth_now) __builtin_trap();
#endif
    if (g_psx.on_vblank)
        g_psx.on_vblank(g_psx.field);
    g_psx.field++;
    if (g_psx.poll_input)
        g_psx.poll_input(g_psx.field, g_psx.pads);
    pads_deliver();
    dev_cd_tick();
    dev_spu_pump();
    if (g_psx.on_field)
        g_psx.on_field();
}

/* Real time the game could not keep up with (platform/ps2: vertical
 * blanks missed beyond its schedule's slack): the drive streams on for
 * those fields, as the PS1's would while the game was busy. The field
 * counter the game sees does not move. */
__attribute__((weak)) int xa_voice_room(void) { return 1; }
void psx_cd_catch_up(int fields)
{
    for (int i = 0; i < fields && xa_voice_room(); i++) {
#ifdef AC3_NATIVE_PS2
        hw_stats.extra_cd_ticks++;
#endif
        dev_cd_tick();
    }
}

/* VSync(mode): -1 returns the field counter; 0 waits one field; n > 1 waits
 * until n fields have passed since the last call; 1 only reports. Either
 * way, fields owed to a CD read the game is blocked on are paid here, the
 * way the PS1 would have spent them. Returns the hblanks elapsed since the
 * last call. */
u32 psx_vsync(s32 mode)
{
    if (mode < 0)
        return g_psx.field;
#ifdef AC3_NATIVE_PS2
    const u32 before_wait = g_psx.field;
#endif
    if (mode > 1) {
        for (int guard = 0; (s32)(g_psx.field - g_psx.vsync_ref) < mode && guard < VSYNC_GUARD_FIELDS; guard++)
            psx_field_advance();
    } else if (mode == 0) {
        psx_field_advance();
    }
#ifdef AC3_NATIVE_PS2
    hw_stats.paced_fields += g_psx.field - before_wait;
#endif
    for (int guard = 0; guard < VSYNC_GUARD_FIELDS && dev_cd_debt_frames() > 0; guard++) {
#ifdef AC3_NATIVE_PS2
        hw_stats.debt_fields++;
#endif
        psx_field_advance();
    }
    u32 elapsed = (g_psx.field - g_psx.vsync_ref) * HBLANKS_PER_FIELD;
    if (mode != 1)
        g_psx.vsync_ref = g_psx.field;
    return elapsed;
}

/* Until n fields have passed since the last VSync that waited, without being
 * one itself (a picture between two ticks: flow/frame.c). */
void psx_vsync_reach(s32 n)
{
#ifdef AC3_NATIVE_PS2
    const u32 before = g_psx.field;
#endif
    for (int guard = 0; (s32)(g_psx.field - g_psx.vsync_ref) < n && guard < VSYNC_GUARD_FIELDS; guard++) psx_field_advance();
#ifdef AC3_NATIVE_PS2
    hw_stats.paced_fields += g_psx.field - before;
#endif
}

/* GetRCnt(spec): counters derived from the field clock. */
u32 psx_get_rcnt(u32 spec)
{
    switch (spec & 3) {
    case 1:  return (g_psx.field * HBLANKS_PER_FIELD) & 0xFFFF;       /* hblanks */
    case 3:  return g_psx.field & 0xFFFF;                             /* vblanks */
    default: return (g_psx.field * HBLANKS_PER_FIELD * 8) & 0xFFFF;   /* system clock */
    }
}

/* SetRCnt / StartRCnt: the derived counters need no programming. */
u32 psx_set_rcnt(u32 spec, u32 target, u32 mode) { (void)spec; (void)target; (void)mode; return 1; }
u32 psx_start_rcnt(u32 spec) { (void)spec; return 1; }

/* ---- BIOS events --------------------------------------------------- */

static struct psx_event *event_of(u32 desc)
{
    u32 slot = desc - EVENT_DESC_BASE;
    return slot < 32 && g_psx.events[slot].used ? &g_psx.events[slot] : 0;
}

void psx_deliver_event(u32 cls, u32 spec)
{
    for (int i = 0; i < 32; i++) {
        struct psx_event *e = &g_psx.events[i];
        if (!e->used || e->state != EVENT_ENABLED || e->cls != cls || !(e->spec & spec))
            continue;
        if (e->mode == EVENT_MODE_CALLBACK && e->func)
            call_guest(e->func, 0, 0);
        else
            e->state = EVENT_READY;
    }
}

void psx_deliver_event_hw(u32 cls, u32 spec) { psx_deliver_event(cls, spec); }

u32 psx_open_event(u32 cls, u32 spec, u32 mode, u32 func)
{
    for (u32 i = 0; i < 32; i++) {
        struct psx_event *e = &g_psx.events[i];
        if (e->used)
            continue;
        *e = (struct psx_event){ .used = 1, .cls = cls, .spec = spec, .mode = mode, .func = func,
                                 .state = EVENT_DISABLED };
        return EVENT_DESC_BASE + i;
    }
    return 0xFFFFFFFFu;
}

u32 psx_close_event(u32 desc)
{
    struct psx_event *e = event_of(desc);
    if (!e)
        return 0;
    e->used = 0;
    e->state = 0;
    return 1;
}

u32 psx_enable_event(u32 desc)
{
    struct psx_event *e = event_of(desc);
    if (!e)
        return 0;
    e->state = EVENT_ENABLED;
    return 1;
}

u32 psx_disable_event(u32 desc)
{
    struct psx_event *e = event_of(desc);
    if (!e)
        return 0;
    e->state = EVENT_DISABLED;
    return 1;
}

/* WaitEvent: causes are delivered synchronously, so this only consumes a
 * ready event. */
u32 psx_wait_event(u32 desc)
{
    struct psx_event *e = event_of(desc);
    if (e && e->state == EVENT_READY)
        e->state = EVENT_ENABLED;
    return 1;
}

u32 psx_test_event(u32 desc)
{
    struct psx_event *e = event_of(desc);
    if (!e || e->state != EVENT_READY)
        return 0;
    e->state = EVENT_ENABLED;
    return 1;
}

u32 psx_enter_critical_section(void) { return g_psx.critical_depth++ == 0 ? 1 : 0; }

u32 psx_exit_critical_section(void)
{
    if (g_psx.critical_depth > 0)
        g_psx.critical_depth--;
    return 0;
}

/* ---- callback registration (libetc / libapi) -------------------------
 * The machine delivers device work synchronously, so registered handlers
 * are only recorded (the game reads back the previous handler). */

u32 psx_reset_callback(void)
{
    g_psx.vsync_hook = 0;
    g_psx.callbacks_stopped = 0;
    return 0;
}
u32 psx_stop_callback(void)    { g_psx.callbacks_stopped = 1; return 0; }
u32 psx_restart_callback(void) { g_psx.callbacks_stopped = 0; return 0; }
u32 psx_check_callback(void)   { return g_psx.callbacks_stopped ? 0 : 1; }

u32 psx_interrupt_callback(u32 irq, u32 fn)
{
    u32 prev = g_psx.irq_handler[irq & 15];
    g_psx.irq_handler[irq & 15] = fn;
    return prev;
}

u32 psx_dma_callback(u32 ch, u32 fn)
{
    u32 prev = g_psx.dma_handler[ch & 7];
    g_psx.dma_handler[ch & 7] = fn;
    return prev;
}

u32 psx_vsync_callback(u32 fn)
{
    u32 prev = g_psx.vsync_hook;
    g_psx.vsync_hook = fn;
    return prev;
}

u32 psx_vsync_callbacks(u32 slot, u32 fn)
{
    (void)slot;
    g_psx.vsync_hook = fn;
    return 0;
}

u32 psx_get_intr_mask(void) { return g_psx.intr_mask; }

u32 psx_set_intr_mask(u32 mask)
{
    u32 prev = g_psx.intr_mask;
    g_psx.intr_mask = mask;
    return prev;
}

/* ---- graphics (libgpu) -------------------------------------------- */

void psx_put_disp_env(u32 env) { g_psx.disp_env = env; dev_gpu_put_disp_env(env); }
void psx_put_draw_env(u32 env) { g_psx.draw_env = env; dev_gpu_put_draw_env(env); }
void psx_get_disp_env(u32 env) { dev_gpu_get_disp_env(env); }
void psx_get_draw_env(u32 env) { dev_gpu_get_draw_env(env); }

void psx_draw_table(u32 ot)
{
    dev_gpu_draw_table(ot);
    if (g_psx.on_draw)
        g_psx.on_draw(ot);
}

void psx_clear_image(u32 rect, u32 r, u32 g, u32 b)   { dev_gpu_clear_image(rect, r, g, b); }
void psx_load_image(u32 rect, u32 src)                { dev_gpu_load_image(rect, src); }
void psx_store_image(u32 rect, u32 dst)               { dev_gpu_store_image(rect, dst); }
void psx_move_image(u32 rect, u32 x, u32 y)           { dev_gpu_move_image(rect, x, y); }
void psx_reset_graph(u32 mode)                        { dev_gpu_reset_graph(mode); }
void psx_set_disp_mask(u32 on)                        { dev_gpu_set_disp_mask(on); }

/* ---- MDEC (libpress) ------------------------------------------------ */

/* DecDCTin: start a decode, and let the movie stream read ahead meanwhile. */
u32 psx_dec_dct_in(u32 buf, u32 mode)
{
    if (!buf)
        return 0;
    dev_mdec_in(buf, mode);
    dev_cd_stream_ahead();
    return 0;
}

u32 psx_dec_dct_out_sync(u32 mode) { (void)mode; return 0; }

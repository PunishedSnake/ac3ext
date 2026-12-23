/*
 * logic/game_options.c - the game's own options (controls, sound, screen
 * position, what the menu's SETTINGS page sets) kept in AC3EXT.CFG.
 *
 * The game keeps them in a pilot's record on the memory card, and its SAVE
 * writes that record. In the Mission Simulator there is no mission to save
 * with them, so SAVE keeps the options alone, here (ports/o2_a/engine_pages.c):
 *
 *   game_options=PILOT VOLUME VOLUME MONO SETTINGS X Y     (PILOT in hex)
 *   game_pad1=...  to  game_pad6=...                       (68 bytes in hex)
 *
 * They are what the game starts with from then on. A pilot who is loaded
 * brings his record's options, as ever; but the pilot who was flying when
 * they were saved gets them back over his record's older ones, until his
 * record itself is written again.
 */
#include "logic/port.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define K_DISPLAY 0x800BCE48u
enum { PADS = 6, PAD_BYTES = 68, SCENE_PAD = 370, SCENE_PAD_BYTES = 92, SCENE_PILOT_ID = 2408 };

static struct {
    bool have;
    u32 pilot, volume[2], mono, settings;
    s32 x, y;
    u8 pads[PADS][PAD_BYTES];
} s_options;

/* A controller's 68 bytes lie in the scene as in a pilot's record, but for
 * two bytes after the twenty buttons: 40 bytes, then 28. */
static u32 pad_byte(u32 scene, u32 pad, u32 k) { return scene + SCENE_PAD + SCENE_PAD_BYTES * pad + k + (k < 40 ? 0 : 2); }

/* the bits of the SETTINGS page: scene + 924 bit 0, + 288 bits 0 to 2, + 2394 */
static u32 read_settings(u32 scene)
{
    return (mem_r8(scene + 924) & 1u) | (mem_r32(scene + 288) & 7u) << 1 | (mem_r8(scene + 2394) == 1) << 4;
}
static void write_settings(u32 scene, u32 bits)
{
    mem_w8(scene + 924, (mem_r8(scene + 924) & 254u) | (bits & 1u));
    mem_w32(scene + 288, (mem_r32(scene + 288) & ~7u) | (bits >> 1 & 7u));
    mem_w8(scene + 2394, bits >> 4 & 1u);
}

/* The options as they are now, and whose they are. */
void game_options_keep(void)
{
    const u32 scene = mem_r32(G_SCENE), display = mem_r32(K_DISPLAY);
    s_options.have = true;
    s_options.pilot = mem_r32(scene + SCENE_PILOT_ID);
    s_options.volume[0] = mem_r8(scene + 920);
    s_options.volume[1] = mem_r8(scene + 921);
    s_options.mono = mem_r8(scene + 922) & 1u;
    s_options.settings = read_settings(scene);
    s_options.x = mem_r16s(display + 8);
    s_options.y = mem_r16s(display + 12);
    for (u32 pad = 0; pad < PADS; ++pad)
        for (u32 k = 0; k < PAD_BYTES; ++k) s_options.pads[pad][k] = (u8)mem_r8(pad_byte(scene, pad, k));
}

static void put(void)
{
    const u32 scene = mem_r32(G_SCENE), display = mem_r32(K_DISPLAY);
    for (u32 pad = 0; pad < PADS; ++pad)
        for (u32 k = 0; k < PAD_BYTES; ++k) mem_w8(pad_byte(scene, pad, k), s_options.pads[pad][k]);
    write_settings(scene, s_options.settings);
    mem_w32(display + 8, (u32)s_options.x);
    mem_w32(display + 12, (u32)s_options.y);
    mem_w32(display, mem_r32(display) | 2u);
    mem_w8(scene + 920, s_options.volume[0]);
    mem_w8(scene + 921, s_options.volume[1]);
    mem_w8(scene + 922, s_options.mono);
    req_stereo_set(s_options.mono);
    req_volume_apply();
}

/* The game has started (flow_init): they are its defaults. */
void game_options_started(void) { if (s_options.have) put(); }

/* A pilot's record was loaded, its options with it. */
void game_options_pilot_loaded(void)
{
    if (s_options.have && s_options.pilot && s_options.pilot == mem_r32(mem_r32(G_SCENE) + SCENE_PILOT_ID)) put();
}

/* A pilot's record was written: from now on its options are the newer ones. */
void game_options_pilot_saved(void)
{
    if (!s_options.have || !s_options.pilot || s_options.pilot != mem_r32(mem_r32(G_SCENE) + SCENE_PILOT_ID)) return;
    game_options_keep();
    s_options.pilot = 0;
    settings_save();
}

/* ---- AC3EXT.CFG ---- */

int game_options_format(char *buf, int size)
{
    static const char hex[] = "0123456789abcdef";
    if (!s_options.have) return 0;
    int n = snprintf(buf, (size_t)size, "game_options=%X %u %u %u %u %d %d\n", (unsigned)s_options.pilot, (unsigned)s_options.volume[0],
                     (unsigned)s_options.volume[1], (unsigned)s_options.mono, (unsigned)s_options.settings, (int)s_options.x, (int)s_options.y);
    for (u32 pad = 0; pad < PADS && n + 16 + 2 * PAD_BYTES < size; ++pad) {
        n += snprintf(buf + n, (size_t)(size - n), "game_pad%u=", (unsigned)pad + 1);
        for (u32 k = 0; k < PAD_BYTES; ++k) {
            buf[n++] = hex[s_options.pads[pad][k] >> 4];
            buf[n++] = hex[s_options.pads[pad][k] & 15];
        }
        buf[n++] = '\n';
        buf[n] = 0;
    }
    return n < size ? n : size - 1;
}

/* A line of the file; the options count once all seven are there. */
int game_options_parse_line(const char *line)
{
    static u32 seen;
    if (!strncmp(line, "game_options=", 13)) {
        unsigned pilot, volume[2], mono, settings;
        int x, y;
        if (sscanf(line + 13, "%x %u %u %u %u %d %d", &pilot, &volume[0], &volume[1], &mono, &settings, &x, &y) != 7) return 0;
        if (volume[0] > 255 || volume[1] > 255 || mono > 1 || settings > 31 || abs(x) > 1023 || abs(y) > 1023) return 0;
        s_options.pilot = pilot;
        s_options.volume[0] = volume[0];
        s_options.volume[1] = volume[1];
        s_options.mono = mono;
        s_options.settings = settings;
        s_options.x = x;
        s_options.y = y;
        seen = 1u << PADS;              /* (the first of the seven) */
    } else if (!strncmp(line, "game_pad", 8) && line[8] >= '1' && line[8] < '1' + PADS && line[9] == '=') {
        const u32 pad = (u32)(line[8] - '1');
        u8 bytes[PAD_BYTES];
        for (u32 k = 0; k < PAD_BYTES; ++k) {
            const char two[3] = { line[10 + 2 * k], line[10 + 2 * k] ? line[11 + 2 * k] : 0, 0 };
            if (!isxdigit((u8)two[0]) || !isxdigit((u8)two[1])) return 0;
            bytes[k] = (u8)strtoul(two, NULL, 16);
        }
        memcpy(s_options.pads[pad], bytes, sizeof bytes);
        seen |= 1u << pad;
    } else return 0;
    s_options.have = seen == (2u << PADS) - 1u;
    return 1;
}

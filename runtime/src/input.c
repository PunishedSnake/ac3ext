/* Controller input for the PS1 pad model (active-low button bits, PS1 order:
 * Select L3 R3 Start Up Right Down Left | L2 R2 L1 R1 Triangle Circle Cross Square).
 * libpad on the PS2 uses the same bit layout, so DualShock 2 buttons pass through.
 *
 * Scripted input (testing): AC3_PAD_SCRIPT="frame:buttons,..." on the host, or a
 * PADSCRIPT.TXT file with the same text in the game folder (both targets);
 * buttons are hex, active-high, held from that VBlank on ("300:0008,310:0000"
 * taps Start at frame 300). A script overrides the real pad while it lasts.
 * "T<first>/<period>/<buttons>" in the same list taps buttons every <period>
 * frames from frame <first> on (host: also AC3_PAD_TAP="first,period,buttons"). */
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include "ac3rt.h"
#include "devices.h"

#ifdef _EE
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
static char s_padbuf[256] __attribute__((aligned(64)));
static int  s_pad_ok;

int input_init(void)
{
    SifInitRpc(0);
    if (SifLoadModule("rom0:SIO2MAN", 0, NULL) < 0 || SifLoadModule("rom0:PADMAN", 0, NULL) < 0) {
        rt_log("input: could not load SIO2MAN/PADMAN\n");
        return -1;
    }
    padInit(0);
    s_pad_ok = padPortOpen(0, 0, s_padbuf) != 0;
    rt_log("input: pad port 0 %s\n", s_pad_ok ? "open" : "failed");
    return s_pad_ok ? 0 : -1;
}

static uint16_t real_pad(void)
{
    struct padButtonStatus st;
    if (!s_pad_ok) return 0xFFFF;
    int state = padGetState(0, 0);
    if (state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1) return 0xFFFF;
    if (padRead(0, 0, &st) == 0) return 0xFFFF;
    return st.btns;
}
#else
int input_init(void) { return 0; }
static uint16_t real_pad(void) { return 0xFFFF; }
#endif

#define MAX_STEPS 64
static uint32_t s_frame;
static struct { uint32_t frame; uint16_t buttons; } s_script[MAX_STEPS];
static int s_steps = -1;
static uint32_t s_tap_first, s_tap_period, s_tap_hold = 6;
static uint16_t s_tap_buttons;

void input_vblank(void) { s_frame++; }

static void load_script(void)
{
    static char text[512];
    const char *e = NULL;
    s_steps = 0;
#ifndef _EE
    e = getenv("AC3_PAD_SCRIPT");
#endif
    if (!e) {
        FILE *f = storage_open("PADSCRIPT.TXT");
        if (f) { size_t n = fread(text, 1, sizeof text - 1, f); text[n] = 0; fclose(f); e = text; }
    }
    while (e && *e && s_steps < MAX_STEPS) {
        while (*e == ' ' || *e == '\n' || *e == '\r') e++;
        if (!*e) break;
        char *end;
        if (*e == 'T') {
            s_tap_first = (uint32_t)strtoul(e + 1, &end, 0);
            if (*end == '/') s_tap_period = (uint32_t)strtoul(end + 1, &end, 0);
            if (*end == '/') s_tap_buttons = (uint16_t)strtoul(end + 1, &end, 16);
            e = (*end == ',') ? end + 1 : end;
            continue;
        }
        uint32_t f = (uint32_t)strtoul(e, &end, 0);
        if (*end != ':') break;
        uint16_t bt = (uint16_t)strtoul(end + 1, &end, 16);
        s_script[s_steps].frame = f; s_script[s_steps].buttons = bt; s_steps++;
        e = (*end == ',') ? end + 1 : end;
    }
    if (s_steps) rt_log("input: pad script with %d steps\n", s_steps);
}

/* Host testing: AC3_PAD_TAP="first,period,buttons[,hold]" taps buttons every period
 * frames from frame `first` on (after any AC3_PAD_SCRIPT steps). */
static uint16_t tap_buttons(void)
{
#ifndef _EE
    static int init;
    if (!init) {
        init = 1;
        const char *e = getenv("AC3_PAD_TAP");
        if (e) sscanf(e, "%" SCNu32 ",%" SCNu32 ",%" SCNx16 ",%" SCNu32, &s_tap_first, &s_tap_period, &s_tap_buttons, &s_tap_hold);
    }
#endif
    if (s_tap_period && s_frame >= s_tap_first && (s_frame - s_tap_first) % s_tap_period < s_tap_hold) return s_tap_buttons;
    return 0;
}

static uint16_t buttons_now(void)
{
    uint16_t tap = tap_buttons();
    if (tap) return (uint16_t)~tap;
    if (s_steps > 0 && s_frame <= s_script[s_steps - 1].frame + 60) {
        uint16_t pressed = 0;
        for (int i = 0; i < s_steps; i++)
            if (s_frame >= s_script[i].frame) pressed = s_script[i].buttons;
        return (uint16_t)~pressed;
    }
    return real_pad();
}

uint16_t pad_buttons(int port)
{
    if (port != 0) return 0xFFFF;
    if (s_steps < 0) load_script();
    uint16_t b = buttons_now();
    static uint16_t last = 0xFFFF;
    static uint32_t logged;
    static uint32_t calls;
    if ((calls++ & 1023) == 0) rt_log("input: pad_buttons call %" PRIu32 " frame %" PRIu32 " steps %d\n", calls, s_frame, s_steps);
    if (b != last && logged++ < 64) rt_log("input: frame %" PRIu32 " buttons %04X\n", s_frame, (unsigned)(uint16_t)~b);
    last = b;
    return b;
}

/* Analog sticks: centred until the PS2 driver feeds real values (M3). */
uint8_t pad_analog(int port, int axis) { (void)port; (void)axis; return 0x80; }

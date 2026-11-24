/* Controller input for the PS1 pad model (active-low button bits, PS1 order:
 * Select L3 R3 Start Up Right Down Left | L2 R2 L1 R1 Triangle Circle Cross Square).
 *
 * Host harness: AC3_PAD_SCRIPT="frame:buttons,frame:buttons,..." presses buttons
 * (hex, active-high) from the given VBlank onward, e.g. "300:0008,310:0000" taps
 * Start at frame 300. PS2: DualShock 2 through libpad (M1, pending). */
#include <stdlib.h>
#include "ac3rt.h"
#include "devices.h"

#define MAX_STEPS 64
static uint32_t s_frame;
static struct { uint32_t frame; uint16_t buttons; } s_script[MAX_STEPS];
static int s_steps = -1;

void input_vblank(void) { s_frame++; }

static void load_script(void)
{
    s_steps = 0;
#ifndef _EE
    const char *e = getenv("AC3_PAD_SCRIPT");
    while (e && *e && s_steps < MAX_STEPS) {
        char *end;
        uint32_t f = (uint32_t)strtoul(e, &end, 0);
        if (*end != ':') break;
        uint16_t b = (uint16_t)strtoul(end + 1, &end, 16);
        s_script[s_steps].frame = f; s_script[s_steps].buttons = b; s_steps++;
        e = (*end == ',') ? end + 1 : end;
    }
#endif
}

uint16_t pad_buttons(int port)
{
    if (port != 0) return 0xFFFF;
    if (s_steps < 0) load_script();
    uint16_t pressed = 0;
    for (int i = 0; i < s_steps; i++)
        if (s_frame >= s_script[i].frame) pressed = s_script[i].buttons;
    return (uint16_t)~pressed;
}

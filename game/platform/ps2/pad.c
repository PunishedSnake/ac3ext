/*
 * platform/ps2/pad.c - controllers on the PS2 through libpad (sio2man +
 * padman on the IOP).
 *
 * A DualShock 2 reports its buttons in the same bit order as the PS1 pad
 * (active low), so they pass straight through; in analog mode the sticks
 * come too and the game sees a PS1 DualShock (type 0x73). Each field the
 * platform's input hook copies the latest report into g_psx.pads.
 */
#include "platform/machine.h"

#include <libpad.h>

void rt_log(const char *fmt, ...);

static char pad_buffer[2][256] __attribute__((aligned(64)));
static int port_open[2];

/* Opens both controller ports (padman must already be loaded). */
void pad_init(void)
{
    padInit(0);
    for (int port = 0; port < 2; port++) {
        port_open[port] = padPortOpen(port, 0, pad_buffer[port]) != 0;
        rt_log("pad: port %d %s\n", port + 1, port_open[port] ? "open" : "failed");
    }
}

static void read_port(int port, struct psx_pad *out)
{
    struct padButtonStatus st;
    int state = port_open[port] ? padGetState(port, 0) : PAD_STATE_DISCONN;
    if ((state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1) || padRead(port, 0, &st) == 0) {
        out->connected = 0;
        return;
    }
    out->connected = 1;
    out->buttons = (u16)(st.btns ^ 0xFFFF);
    /* Analog reports (mode 7 in the high nibble) carry the sticks. */
    if ((st.mode >> 4) == 7) {
        out->type = 0x73;
        out->rx = st.rjoy_h;
        out->ry = st.rjoy_v;
        out->lx = st.ljoy_h;
        out->ly = st.ljoy_v;
    } else {
        out->type = 0x41;
        out->rx = out->ry = out->lx = out->ly = 0x80;
    }
}

/* The platform's poll_input hook. Port 1 stays "connected" as a DualShock
 * when nothing answers, as on the PS1 model, so the game does not stop on a
 * controller warning while a USB pad adapter starts up. */
void pad_poll(u32 field, struct psx_pad pads[2])
{
    (void)field;
    for (int port = 0; port < 2; port++)
        read_port(port, &pads[port]);
    if (!pads[0].connected) {
        pads[0].connected = 1;
        pads[0].type = 0x73;
        pads[0].buttons = 0;
        pads[0].lx = pads[0].ly = pads[0].rx = pads[0].ry = 0x80;
    }
}

/* SIO0: controller and memory-card serial port (1F801040-1F80104F).
 *   40 JOY_DATA (TX/RX byte)   44 JOY_STAT   48 JOY_MODE   4A JOY_CTRL   4E JOY_BAUD
 *
 * Devices: a digital pad (ID 41h) on port 1, nothing on port 2, no memory cards
 * yet (no /ACK, RX FFh). Each TX byte is answered immediately; when the device
 * acknowledges, JOY_STAT bit 7 is set and, if JOY_CTRL bit 12 is set, IRQ7 is
 * raised. Buttons come from pad_buttons() (input.c), active low. */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

static uint16_t s_ctrl, s_mode, s_baud;
static uint8_t  s_rx, s_rx_full, s_ack, s_irq;
static int      s_dev;            /* 0 none, 1 pad, 2 memcard (absent) */
static int      s_seq;
static uint8_t  s_ack_pending;   /* /ACK arrives some cycles after the byte: delivered on the next status poll */            /* byte index within the current exchange */

uint16_t pad_buttons(int port);   /* input.c: 0xFFFF = nothing pressed */

/* ---- DualShock (SCPH-1200) ----
 * Byte 0: host 01h, reply HiZ. Byte 1: host command, reply ID (41h digital,
 * 73h analog, F3h config). Byte 2: reply 5Ah. Then 2*(ID & 0Fh) payload bytes.
 * Config mode (43h 01) unlocks 44h (analog on/off), 45h/46h/47h/4Ch (info) and
 * 4Dh (rumble mapping). Every byte but the last is acknowledged. */
static struct {
    uint8_t analog, config, cmd, id, len;
    uint8_t param[8];
    uint8_t rumble_map[6];
    uint8_t resp[8];
} s_pad = { .rumble_map = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF } };

uint8_t pad_analog(int port, int axis);   /* input.c: 0..255, 80h = centred */

static uint8_t pad_id(void) { return s_pad.config ? 0xF3 : s_pad.analog ? 0x73 : 0x41; }

static void pad_fill_read(int port)
{
    uint16_t b = pad_buttons(port);
    s_pad.resp[0] = (uint8_t)b; s_pad.resp[1] = (uint8_t)(b >> 8);
    for (int i = 0; i < 4; i++) s_pad.resp[2 + i] = pad_analog(port, i);   /* RX RY LX LY */
}

static uint8_t pad_payload(int port, int i, uint8_t tx)
{
    if (i < 8) s_pad.param[i] = tx;
    if (i == 0) {                                   /* response decided on the first payload byte */
        memset(s_pad.resp, 0, sizeof s_pad.resp);
        switch (s_pad.cmd) {
        case 0x42: pad_fill_read(port); break;
        case 0x43: if (!s_pad.config) pad_fill_read(port); break;
        case 0x45: { static const uint8_t r[6] = { 0x03, 0x02, 0, 0x02, 0x01, 0x00 };
                     memcpy(s_pad.resp, r, 6); s_pad.resp[2] = s_pad.analog; break; }
        case 0x47: { static const uint8_t r[6] = { 0, 0, 0x02, 0, 0x01, 0 }; memcpy(s_pad.resp, r, 6); break; }
        case 0x4D: memcpy(s_pad.resp, s_pad.rumble_map, 6); break;
        }
    }
    if (i == 1) {                                   /* 46h / 4Ch replies depend on the index in byte 0 */
        if (s_pad.cmd == 0x46) {
            static const uint8_t r0[4] = { 0x01, 0x02, 0x00, 0x0A }, r1[4] = { 0x01, 0x01, 0x01, 0x14 };
            if (s_pad.param[0] == 0) memcpy(s_pad.resp + 2, r0, 4);
            else if (s_pad.param[0] == 1) memcpy(s_pad.resp + 2, r1, 4);
        } else if (s_pad.cmd == 0x4C) {
            s_pad.resp[3] = s_pad.param[0] == 0 ? 0x04 : s_pad.param[0] == 1 ? 0x07 : 0;
        }
    }
    uint8_t r = i < 8 ? s_pad.resp[i] : 0;
    if (i == s_pad.len - 1) {                       /* command complete: apply its effect */
        switch (s_pad.cmd) {
        case 0x43: s_pad.config = s_pad.param[0] & 1; break;
        case 0x44: if (s_pad.config) s_pad.analog = s_pad.param[0] & 1; break;
        case 0x4D: if (s_pad.config) memcpy(s_pad.rumble_map, s_pad.param, 6); break;
        }
    }
    return r;
}

static uint8_t exchange(uint8_t tx, int *ack)
{
    int port = (s_ctrl >> 13) & 1;
    *ack = 0;
#if defined(AC3_TRACE) || defined(AC3_SIO_TRACE)
    { static char line[160]; static int len; static uint32_t lines;
      if (s_seq == 0 && len) { if (lines++ < 40 || (lines % 500) == 0) rt_log("sio0 tx:%s\n", line); len = 0; }
      if (len < 150) len += snprintf(line + len, sizeof line - len, " %d:%02X", port, tx); }
#endif
    int seq = s_seq++;
    if (seq == 0) {
        s_dev = 0;
        if (tx == 0x01 && port == 0) { s_dev = 1; *ack = 1; return 0xFF; }
        if (tx == 0x81) s_dev = 2;                   /* memory card: none inserted */
        return 0xFF;
    }
    if (s_dev != 1) return 0xFF;
    if (seq == 1) {
        s_pad.cmd = tx;
        s_pad.id = pad_id();
        if (!s_pad.config && tx != 0x42 && tx != 0x43) { s_dev = 0; return 0xFF; }   /* config-only command */
        s_pad.len = (uint8_t)(2 * (s_pad.id & 0x0F));
        *ack = 1;
        return s_pad.id;
    }
    if (seq == 2) { *ack = 1; return 0x5A; }
    int i = seq - 3;
    if (i >= s_pad.len) return 0xFF;
    *ack = i < s_pad.len - 1;
    uint8_t r = pad_payload(port, i, tx);
#ifdef AC3_TRACE
    if (s_pad.cmd == 0x42 && i == 1) {
        static uint32_t n; static uint16_t last = 0xFFFF; uint16_t b = (uint16_t)(s_pad.resp[0] | s_pad.resp[1] << 8); n++;
        if (b != last || (n & 0x3FF) == 0) rt_log("sio0: pad read #%" PRIu32 " -> %04X (id %02X)\n", n, b, s_pad.id);
        last = b;
    }
#endif
    return r;
}

void sio0_deliver_ack(void)
{
    if (!s_ack_pending) return;
    s_ack_pending = 0;
    s_ack = 1;
    if (s_ctrl & 0x1000) { s_irq = 1; irq_raise(RT_IRQ_PAD); }
}

uint32_t sio0_read(uint32_t off, int width)
{
    (void)width;
    switch (off) {
    case 0x0: { uint8_t v = s_rx_full ? s_rx : 0xFF; s_rx_full = 0; return v; }
    case 0x4: return 0x5u | (s_rx_full ? 0x2u : 0) | (s_ack ? 0x80u : 0) | (s_irq ? 0x200u : 0);
    case 0x8: return s_mode;
    case 0xA: return s_ctrl;
    case 0xE: return s_baud;
    }
    return 0;
}

void sio0_write(uint32_t off, uint32_t v, int width)
{
    (void)width;
#ifdef AC3_TRACE
#endif
    switch (off) {
    case 0x0: {
        int ack;
        s_rx = exchange((uint8_t)v, &ack);
        s_rx_full = 1;
        s_ack = 0;
        s_ack_pending = (uint8_t)ack;
        break;
    }
    case 0x8: s_mode = (uint16_t)v; break;
    case 0xA:
        if (v & 0x10) { s_irq = 0; s_ack = 0; }          /* acknowledge */
        if (v & 0x40) { s_rx_full = 0; s_irq = 0; s_ack = 0; s_ack_pending = 0; s_seq = 0; }   /* reset */
        if (!(v & 0x02)) s_seq = 0;                      /* /JOYn deselected: next exchange */
        s_ctrl = (uint16_t)(v & ~0x50u);
        break;
    case 0xE: s_baud = (uint16_t)v; break;
    }
}

/* SIO0: controller and memory-card serial port (1F801040-1F80104F).
 *   40 JOY_DATA (TX/RX byte)   44 JOY_STAT   48 JOY_MODE   4A JOY_CTRL   4E JOY_BAUD
 *
 * Devices: a digital pad (ID 41h) on port 1, nothing on port 2, no memory cards
 * yet (no /ACK, RX FFh). Each TX byte is answered immediately; when the device
 * acknowledges, JOY_STAT bit 7 is set and, if JOY_CTRL bit 12 is set, IRQ7 is
 * raised. Buttons come from pad_buttons() (input.c), active low. */
#include "ac3rt.h"
#include "devices.h"

static uint16_t s_ctrl, s_mode, s_baud;
static uint8_t  s_rx, s_rx_full, s_ack, s_irq;
static int      s_dev;            /* 0 none, 1 pad, 2 memcard (absent) */
static int      s_seq;            /* byte index within the current exchange */

uint16_t pad_buttons(int port);   /* input.c: 0xFFFF = nothing pressed */

static uint8_t exchange(uint8_t tx, int *ack)
{
    int port = (s_ctrl >> 13) & 1;
    *ack = 0;
    if (s_seq == 0) {
        s_dev = 0;
        if (tx == 0x01 && port == 0) { s_dev = 1; *ack = 1; s_seq++; return 0xFF; }
        if (tx == 0x81) s_dev = 2;                       /* memory card: none inserted */
        s_seq++;
        return 0xFF;
    }
    if (s_dev == 1) {
        uint16_t b = pad_buttons(port);
        switch (s_seq++) {
        case 1: *ack = 1; return 0x41;                   /* digital pad, 1 halfword of data */
        case 2: *ack = 1; return 0x5A;
        case 3: *ack = 1; return (uint8_t)b;
        case 4: *ack = 0; return (uint8_t)(b >> 8);      /* last byte: no ACK */
        }
    }
    s_seq++;
    return 0xFF;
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
    switch (off) {
    case 0x0: {
        int ack;
        s_rx = exchange((uint8_t)v, &ack);
        s_rx_full = 1;
        s_ack = (uint8_t)ack;
        if (ack && (s_ctrl & 0x1000)) { s_irq = 1; irq_raise(RT_IRQ_PAD); }
        break;
    }
    case 0x8: s_mode = (uint16_t)v; break;
    case 0xA:
        if (v & 0x10) { s_irq = 0; s_ack = 0; }          /* acknowledge */
        if (v & 0x40) { s_rx_full = 0; s_irq = 0; s_ack = 0; s_seq = 0; }   /* reset */
        if (!(v & 0x02)) s_seq = 0;                      /* /JOYn deselected: next exchange */
        s_ctrl = (uint16_t)(v & ~0x50u);
        break;
    case 0xE: s_baud = (uint16_t)v; break;
    }
}

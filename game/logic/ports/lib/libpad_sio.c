/*
 * ports/lib/libpad_sio.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libpad_sio.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PAD_PORTS (0x800C7CB8u)

#define K_PORT_SIZE (240u)

#define K_PORT_MODES (0)
#define K_PORT_ACTS (4)
#define K_PORT_COMBS (8)

#define K_PORT_SUB_PORTS (12)

#define K_PORT_REQUEST (20)

#define K_PORT_RESULT (24)

#define K_PORT_ALIGN (32)

#define K_PORT_PARAM (36)

#define K_PORT_ACT_DATA (40)

#define K_PORT_SEND_DATA (44)

#define K_PORT_RECV (48)

#define K_PORT_ACT_LEN (52)

#define K_PORT_RECV_LEN (53)

#define K_PORT_SEND_LEN (54)

#define K_PORT_COMMAND (55)

#define K_PORT_LAST_COMMAND (56)

#define K_PORT_RX (60)
#define K_PORT_TX (64)

#define K_PORT_RX_COUNT (68)
#define K_PORT_TX_COUNT (69)

#define K_PORT_STATE (70)

#define K_PORT_STEP (71)
#define K_PORT_SUB_STEP (72)

#define K_PORT_RESET (73)

#define K_PORT_FAILS (74)

#define K_PORT_CONFIG (80)

#define K_PORT_MODE (81)
#define K_PORT_LOCK (82)
#define K_PORT_SAME_MODE (83)

#define K_PORT_ACT_SENDS (87)

#define K_PORT_IDS (93)

#define K_PORT_MODE_COUNT (227)
#define K_PORT_CUR_MODE (228)

#define K_PORT_STABLE (230)

#define K_PORT_TYPE (232)

#define K_PORT_ACT_COUNT (233)
#define K_PORT_COMB_COUNT (234)
#define K_PORT_RETRY (235)

#define K_PORT_CHECK (238)

#define K_PORT_TABLE_END (227)

#define K_END_FN (0x800B4684u)

#define K_RESET_FN (0x800B4688u)

#define K_TX_BYTE_FN (0x800B468Cu)

#define K_ACT_PREPARE_FN (0x800B4690u)

#define K_PORT_LOOKUP_FN (0x800B4698u)

#define K_REQUEST_FN (0x800B469Cu)

#define K_BUSY_FN (0x800B46A0u)

#define K_RESULT_FN (0x800B46A4u)

#define K_DONE_FN (0x800B46A8u)

#define K_HOOK_A (0x800B46B0u)
#define K_HOOK_B (0x800B46B4u)
#define K_HOOKS_ON (0x800B46C0u)

#define K_PORT_ARRAY (0x800B46B8u)

#define K_CUR_PORT (0x800B46C4u)

#define K_XFER_STATE (0x800B46C8u)

#define K_ACT_BUDGET (0x800B46CCu)

#define K_MULTITAP (0x800B46D0u)

#define K_FIRST_PORT (0x800B46D4u)
#define K_LAST_PORT (0x800B46D8u)

#define K_TAP_SLOTS (0x800B46DCu)

#define K_I_STAT_PTR (0x800B46E4u)

#define K_SIO_PTR (0x800B46E8u)

#define K_BYTES_LEFT (0x800B46FCu)

#define K_SIO2_PTR (0x800B4700u)

#define K_REQUESTED (0x800B4704u)

#define K_TAP_POLL (0x800B4708u)

#define K_XFER_FNS (0x800B470Cu)

#define K_SIO3_PTR (0x800B472Cu)

#define K_COMB_CURSOR (0x800C7C18u)

#define K_WAIT_START (0x800C7E98u)

#define K_WAIT_TICKS (0x800C7E9Cu)

#define K_SIO_DATA (0)
#define K_SIO_STAT (4)
#define K_SIO_CTRL (10)
#define K_SIO_BAUD (14)

#define K_SIO_TX_READY (1)
#define K_SIO_RX_READY (2)

#define K_RC2_COUNT (0x1F801120u)
#define K_RC2_MODE (0x1F801124u)
#define K_RC2_TARGET (0x1F801128u)

#define K_IRQ_PAD (0x80u)

#define K_CLR_INT_SIO0 (0)

#define K_INIT_SIO_MODE (0)

#define K_RECV_AT_LOAD_INFO (1)

/* 8009E8F0 */
u32 pad_wait_set(u32 ticks)
{
    
    const u32 count = mem_r16(K_RC2_COUNT);
    mem_w32(K_WAIT_TICKS, ticks);
    mem_w32(K_WAIT_START, count);
    return count;
}

/* 8009E910 */
u32 pad_wait_over(void)
{
    
    u32 count = mem_r16(K_RC2_COUNT);
    if (count < mem_r32(K_WAIT_START)) count += mem_r16(K_RC2_TARGET) ? mem_r16(K_RC2_TARGET) : 0x10000u;
    u32 elapsed;
    if (mem_r16(K_RC2_MODE) & 0x200u) elapsed = count - mem_r32(K_WAIT_START);
    else elapsed = (count - mem_r32(K_WAIT_START)) >> 3;
    return elapsed < mem_r32(K_WAIT_TICKS) ? 0u : 1u;
}

/* 8009C194 */
s32 pad_sio_next(u32 port, u32 send)
{
    
    GUEST_FRAME(f, 0x28);
    if (((s32)(send)) < 0) {
        u32 sio = mem_r32(K_SIO_PTR);
        const u32 tx = mem_r32(port + K_PORT_TX);
        const u32 got = mem_r8(sio + K_SIO_DATA);
        mem_w8(port + K_PORT_RX_COUNT, 0xFF);
        mem_w8(port + K_PORT_TX_COUNT, 1);
        mem_w8(tx, ~send);
        sio = mem_r32(K_SIO_PTR);
        while (!(mem_r16(sio + K_SIO_STAT) & K_SIO_TX_READY)) {
        }
        while (!pad_wait_over()) {
        }
        mem_w8(mem_r32(K_SIO_PTR) + K_SIO_DATA, ~send);
        return ((s32)(got));
    }
    u32 baud = 0x88;
    if ((mem_r8(mem_r32(port + K_PORT_RX)) >> 4) == 8 && mem_r8(port + K_PORT_RX_COUNT) >= 9) baud = 0x22;
    const u32 count = mem_r16(K_RC2_COUNT);
    u32 sio = mem_r32(K_SIO_PTR);
    const u32 stat = mem_r16(sio + K_SIO_STAT);
    mem_w32(K_WAIT_TICKS, 0x1AE);
    mem_w32(K_WAIT_START, count);
    if (!(stat & K_SIO_RX_READY))
        while (!(mem_r16(sio + K_SIO_STAT) & K_SIO_RX_READY)) {
        }
    sio = mem_r32(K_SIO_PTR);
    const u32 istat = mem_r32(K_I_STAT_PTR);
    const u32 got = mem_r8(sio + K_SIO_DATA);
    mem_w16(sio + K_SIO_BAUD, baud);
    if (!(mem_r32(istat) & K_IRQ_PAD)) {
        do {
            if (pad_wait_over()) return -20;
        } while (!(mem_r32(mem_r32(K_I_STAT_PTR)) & K_IRQ_PAD));
    }
    mem_w8(mem_r32(K_SIO_PTR) + K_SIO_DATA, send);
    if (baud == 0x22) {
        const u32 ack = mem_r32(K_I_STAT_PTR);
        sio = mem_r32(K_SIO_PTR);
        mem_w32(ack, ~K_IRQ_PAD);
        mem_w16(sio + K_SIO_CTRL, mem_r16(sio + K_SIO_CTRL) | 0x10u);
    }
    const u32 sent = mem_r8(port + K_PORT_TX_COUNT), at = mem_r8(port + K_PORT_RX_COUNT);
    const u32 rx = mem_r32(port + K_PORT_RX);
    mem_w8(port + K_PORT_TX_COUNT, sent + 1);
    mem_w8(rx + at, got);
    mem_w8(port + K_PORT_RX_COUNT, mem_r8(port + K_PORT_RX_COUNT) + 1);
    return ((s32)(got));
}

/* 8009C3A4 */
s32 pad_sio_first(u32 port, u32 send)
{
    
    GUEST_FRAME(f, 0x28);
    u32 baud = 0x88;
    if ((mem_r8(mem_r32(port + K_PORT_RX)) >> 4) == 8 && mem_r8(port + K_PORT_RX_COUNT) >= 9) baud = 0x22;
    u32 sio = mem_r32(K_SIO_PTR);
    while (!(mem_r16(sio + K_SIO_STAT) & K_SIO_RX_READY)) {
    }
    pad_wait_set(0x190);
    sio = mem_r32(K_SIO_PTR);
    const u32 got = mem_r8(sio + K_SIO_DATA);
    mem_w16(sio + K_SIO_BAUD, mem_r8(port + K_PORT_RX_COUNT) == 0 && (got >> 4) == 8 ? 0x22u : baud);
    const u32 istat = mem_r32(K_I_STAT_PTR);
    if (!(mem_r32(istat) & K_IRQ_PAD)) {
        const u32 start = mem_r32(K_WAIT_START), ticks = mem_r32(K_WAIT_TICKS);
        do {
            u32 count = mem_r16(K_RC2_COUNT);
            if (count < start) count += mem_r16(K_RC2_TARGET) ? mem_r16(K_RC2_TARGET) : 0x10000u;
            const u32 elapsed = (mem_r16(K_RC2_MODE) & 0x200u) ? count - start : (count - start) >> 3;
            if (!(elapsed < ticks)) return -2;
        } while (!(mem_r32(istat) & K_IRQ_PAD));
    }
    if (mem_r8(port + K_PORT_TYPE) != 8 && mem_r32(K_XFER_STATE) == 2) {
        pad_wait_set(0x3C);
        while (!pad_wait_over()) {
        }
    }
    mem_w8(mem_r32(K_SIO_PTR) + K_SIO_DATA, send);
    if (mem_r32(K_XFER_STATE) == 3 && got == 0x80) {
        const u32 ack = mem_r32(K_I_STAT_PTR);
        sio = mem_r32(K_SIO_PTR);
        mem_w32(ack, ~K_IRQ_PAD);
        mem_w16(sio + K_SIO_CTRL, mem_r16(sio + K_SIO_CTRL) | 0x10u);
    }
    const u32 sent = mem_r8(port + K_PORT_TX_COUNT), at = mem_r8(port + K_PORT_RX_COUNT);
    mem_w8(port + K_PORT_TX_COUNT, sent + 1);
    if (at != 0xFF) mem_w8(mem_r32(port + K_PORT_RX) + mem_r8(port + K_PORT_RX_COUNT), got);
    mem_w8(port + K_PORT_RX_COUNT, mem_r8(port + K_PORT_RX_COUNT) + 1);
    return ((s32)(got));
}

/* 8009C6E0 */
s32 pad_xfer_start(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 requested = lib_call(mem_r32(K_REQUEST_FN), port, 0, 0, 0);
    const u32 rx = mem_r32(port + K_PORT_RX);
    mem_w32(K_REQUESTED, requested);
    mem_w8(rx, 0);
    return pad_sio_next(port, 0xFFFFFFFEu);
}

/* 8009C728 */
s32 pad_xfer_command(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r32(K_CUR_PORT) == mem_r32(K_FIRST_PORT) && mem_r32(K_HOOKS_ON)) {
        lib_call(mem_r32(K_HOOK_B), port, 0, 0, 0);
        lib_call(mem_r32(K_HOOK_A), port, 0, 0, 0);
    }
    if (mem_r32(K_REQUESTED)) {
        lib_call(mem_r32(K_REQUEST_FN), mem_r32(port + K_PORT_SUB_PORTS), 0, 0, 0);
        lib_call(mem_r32(K_REQUEST_FN), mem_r32(port + K_PORT_SUB_PORTS) + K_PORT_SIZE, 0, 0, 0);
    }
    const u32 command = mem_r8(port + K_PORT_COMMAND) ? mem_r8(port + K_PORT_COMMAND) : 0x42u;
    return pad_sio_first(port, command);
}

/* 8009C800 */
s32 pad_xfer_id(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r32(K_REQUESTED)) {
        lib_call(mem_r32(K_REQUEST_FN), mem_r32(port + K_PORT_SUB_PORTS) + 2 * K_PORT_SIZE, 0, 0, 0);
        lib_call(mem_r32(K_REQUEST_FN), mem_r32(port + K_PORT_SUB_PORTS) + 3 * K_PORT_SIZE, 0, 0, 0);
    }
    const u32 send = mem_r8(port + K_PORT_COMMAND) ? 0u : mem_r32(K_MULTITAP);
    const s32 got = pad_sio_first(port, send);
    if (got < 0) return got;
    const u32 bytes = (((u32)(got)) & 0xFu) << 1;
    mem_w32(K_BYTES_LEFT, bytes);
    if (!bytes) mem_w32(K_BYTES_LEFT, 0x20);
    return 0;
}

/* 8009C8AC */
s32 pad_xfer_ready(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    u32 tap = 0;
    if (mem_r32(K_MULTITAP) && (mem_r8(mem_r32(port + K_PORT_RX)) >> 4) == 8) tap = mem_r8(port + K_PORT_COMMAND) == 0 ? 1u : 0u;
    mem_w32(K_TAP_POLL, tap);
    if (!tap) lib_call(mem_r32(K_ACT_PREPARE_FN), port, 0, 0, 0);
    const u32 send = lib_call(mem_r32(K_TX_BYTE_FN), port, mem_r32(K_TAP_POLL), 0, 0);
    const s32 got = pad_sio_first(port, send & 0xFFu);
    if (got == 0x5A || got == 0) return got;
    return got >= 0 ? -4 : got;
}

/* 8009C970 */
s32 pad_xfer_data(u32 port)
{
    
    GUEST_FRAME(f, 0x30);
    if (mem_r32(K_TAP_POLL)) lib_call(mem_r32(K_ACT_PREPARE_FN), port, 0, 0, 0);
    const u32 tap = mem_r32(K_TAP_POLL);
    if (tap) {
        for (s32 k = -1; k < 4; ++k) {
            const s32 left = mem_r32s(K_BYTES_LEFT) - 1;
            mem_w32(K_BYTES_LEFT, ((u32)(left)));
            if (left <= 0) break;
            if (k >= 0) lib_call(mem_r32(K_ACT_PREPARE_FN), mem_r32(port + K_PORT_SUB_PORTS) + K_PORT_SIZE * ((u32)(k)), 0, 0, 0);
            const u32 send = lib_call(mem_r32(K_TX_BYTE_FN), port, 1, 0, 0);
            const s32 got = pad_sio_first(port, send & 0xFFu);
            if (got < 0) return got;
            pad_wait_set(0x3C);
            if (!K_CLR_INT_SIO0) return -3;
        }
    }
    u32 sub = 0;
    if (mem_r32s(K_BYTES_LEFT) >= 2) {
        const u32 other = mem_r32(K_CUR_PORT) == 0 ? 1u : 0u;
        const u32 slot = K_TAP_SLOTS + 4 * other;
        do {
            const s32 n = mem_r32s(slot);
            if (n < 0) break;
            if (n > 0) {
                sub = mem_r32(mem_r32(K_PORT_ARRAY) + K_PORT_SIZE * other + K_PORT_SUB_PORTS) + K_PORT_SIZE * ((u32)(n)) -
                      K_PORT_SIZE;
                lib_call(mem_r32(K_RESULT_FN), sub, 0, 0, 0);
            }
            const s32 state = mem_r32s(slot);
            if (state == 3) {
                lib_call(mem_r32(K_RESULT_FN), sub - K_PORT_SIZE, 0, 0, 0);
                mem_w32(slot, 1);
            } else if (state == 4) {
                mem_w32(slot, 3);
            } else if (state == 0 || state == 1) {
                sub = mem_r32(K_PORT_ARRAY) + K_PORT_SIZE * other;
                lib_call(mem_r32(K_RESULT_FN), sub, 0, 0, 0);
                lib_call(mem_r32(K_DONE_FN), sub, 0, 0, 0);
                mem_w32(slot, 0xFFFFFFFFu);
            }
            const u32 send = lib_call(mem_r32(K_TX_BYTE_FN), port, tap, 0, 0);
            const s32 got = pad_sio_next(port, send & 0xFFu);
            if (got < 0) return got;
            pad_wait_set(0x3C);
            if (!K_CLR_INT_SIO0) return -3;
            mem_w32(K_BYTES_LEFT, mem_r32(K_BYTES_LEFT) - 1);
        } while (mem_r32s(K_BYTES_LEFT) >= 2);
    }
    for (;;) {
        const s32 left = mem_r32s(K_BYTES_LEFT) - 1;
        mem_w32(K_BYTES_LEFT, ((u32)(left)));
        if (left <= 0) break;
        const u32 send = lib_call(mem_r32(K_TX_BYTE_FN), port, tap, 0, 0);
        const s32 got = pad_sio_next(port, send & 0xFFu);
        if (got < 0) return got;
        if (mem_r16(mem_r32(K_SIO2_PTR) + K_SIO_BAUD) != 0x22) {
            pad_wait_set(0x3C);
            if (!K_CLR_INT_SIO0) return -3;
        }
    }
    const u32 at = mem_r8(port + K_PORT_RX_COUNT);
    mem_w8(port + K_PORT_RX_COUNT, at + 1);
    const u32 sio = mem_r32(K_SIO2_PTR);
    mem_w8(mem_r32(port + K_PORT_RX) + at, mem_r8(sio + K_SIO_DATA));
    lib_call(mem_r32(K_END_FN), 0, 0, 0, 0);
    return 0;
}

/* 8009C0A4 */
void pad_xfer_step(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 state = mem_r32(K_XFER_STATE);
    const u32 handler = mem_r32(K_XFER_FNS + 4 * state);
    mem_w32(K_XFER_STATE, state + 1);
    const s32 result = ((s32)(lib_call(handler, port, 0, 0, 0)));
    if (result < 0) {
        lib_call(mem_r32(K_END_FN), ((u32)(result)), 0, 0, 0);
        return;
    }
    s32 next = mem_r32s(K_XFER_STATE);
    if (next != 0) {
        if (!(next == 3 && mem_r8(mem_r32(port + K_PORT_RX)) == 0x80)) {
            pad_wait_set(0x3C);
            if (!K_CLR_INT_SIO0) lib_call(mem_r32(K_END_FN), 0xFFFFFFFDu, 0, 0, 0);
        }
        next = mem_r32s(K_XFER_STATE);
    }
    if (next >= 5) mem_w32(K_XFER_STATE, ((u32)(next - 1)));
}

/* 8009DF30 */
void pad_port_reset(u32 port)
{
    
    if (!mem_r8(port + K_PORT_RESET)) return;
    mem_w8(port + K_PORT_RESET, 0);
    mem_w8(port + K_PORT_STATE, 0);
    mem_w16(port + K_PORT_STABLE, 0);
    mem_w32(port + K_PORT_REQUEST, 0);
    mem_w32(port + K_PORT_RESULT, 0);
    mem_w8(port + K_PORT_MODE_COUNT, 0);
    mem_w8(port + K_PORT_CUR_MODE, 0);
    mem_w16(port + K_PORT_STABLE, 0);
    mem_w8(port + K_PORT_ACT_COUNT, 0);
    mem_w8(port + K_PORT_COMB_COUNT, 0);
    mem_w32(port + K_PORT_MODES, 0);
    mem_w32(port + K_PORT_ACTS, 0);
    mem_w32(port + K_PORT_COMBS, 0);
    for (u32 i = 0; i < 6; ++i) mem_w8(port + K_PORT_IDS + i, 0xFF);
}

/* 8009E08C */
u32 pad_command_done(u32 port)
{
    
    const u32 command = mem_r8(port + K_PORT_COMMAND);
    mem_w8(port + K_PORT_COMMAND, 0);
    mem_w8(port + K_PORT_LAST_COMMAND, command);
    return command;
}

/* 8009DF98 */
u32 pad_xfer_end(u32 code)
{
    
    GUEST_FRAME(f, 0x28);
    for (;;) {
        u32 cur = mem_r32(K_CUR_PORT);
        if (code != 0xFFFFFFF7u) {
            if (code == 0) mem_w32(K_TAP_SLOTS + 4 * cur, 0);
            else pad_command_done(K_PAD_PORTS + K_PORT_SIZE * cur);
        }
        const u32 sio = mem_r32(K_SIO3_PTR);
        cur = mem_r32(K_CUR_PORT);
        mem_w32(K_XFER_STATE, 0);
        mem_w16(sio + K_SIO_CTRL, 0);
        const s32 last = mem_r32s(K_LAST_PORT);
        mem_w32(K_CUR_PORT, cur + 1);
        code = 0xFFFF;
        if (last < ((s32)(cur + 1)) || K_INIT_SIO_MODE) return 1;
    }
}

/* 8009E09C */
u32 pad_tx_byte(u32 port)
{
    
    const s32 n = ((s32)(mem_r8(port + K_PORT_TX_COUNT))) - 3;
    const u32 command = mem_r8(port + K_PORT_COMMAND);
    if (command == 0) {
        if (n < 6 && !mem_r8(port + K_PORT_ACT_SENDS + ((u32)(n)))) return 0;
        if (!(n < ((s32)(mem_r8(port + K_PORT_ACT_LEN))))) return 0;
        return mem_r8(mem_r32(port + K_PORT_ACT_DATA) + ((u32)(n)));
    }
    if (!(n < ((s32)(mem_r8(port + K_PORT_SEND_LEN))))) return command == 0x4D ? 0xFFu : 0u;
    return mem_r8(mem_r32(port + K_PORT_SEND_DATA) + ((u32)(n)));
}

/* 8009E158 */
void pad_act_prepare(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    mem_fill(port + K_PORT_ACT_SENDS, 0, 6);
    if (mem_r16(port + K_PORT_STABLE) && mem_r32(port + K_PORT_ACT_DATA)) {
        const u32 n = mem_r8(port + K_PORT_ACT_LEN) < 7 ? mem_r8(port + K_PORT_ACT_LEN) : 6u;
        if (!mem_r8(port + K_PORT_ACT_COUNT)) return;
        for (u32 act = 0;; ++act) {
            const u32 entry = mem_r32(port + K_PORT_ACTS) + 5 * act;
            const u32 mask = mem_r8(entry + 2) ? 0xFFu : 1u;
            bool wanted = false;
            const u32 data = mem_r32(port + K_PORT_ACT_DATA);
            for (u32 i = 0; i < n; ++i) {
                if (mem_r8(port + K_PORT_IDS + i) == act && (mem_r8(data + i) & mask)) {
                    wanted = true;
                    break;
                }
            }
            if (wanted) {
                const s32 used = mem_r32s(K_ACT_BUDGET) + mem_r8(mem_r32(port + K_PORT_ACTS) + 5 * act + 3);
                if (used < 0x3D) {
                    mem_w32(K_ACT_BUDGET, ((u32)(used)));
                    for (u32 i = 0; i < n; ++i)
                        if (mem_r8(port + K_PORT_IDS + i) == act) mem_w8(port + K_PORT_ACT_SENDS + i, 1);
                }
            }
            if (!(((s32)(act + 1)) < ((s32)(mem_r8(port + K_PORT_ACT_COUNT))))) return;
        }
    }
    const u32 type = mem_r8(port + K_PORT_TYPE);
    if ((type - 4 < 2 || type == 7) && !mem_r16(port + K_PORT_STABLE) && mem_r8(port + K_PORT_ACT_LEN) >= 2) {
        const u32 data = mem_r32(port + K_PORT_ACT_DATA);
        if ((mem_r8(data) & 0xC0u) != 0x40u) return;
        if (!(mem_r8(data + 1) & 1u)) return;
        if (!(mem_r32s(K_ACT_BUDGET) + 10 < 0x3D)) return;
        mem_w8(port + K_PORT_ACT_SENDS + 1, 1);
        mem_w8(port + K_PORT_ACT_SENDS, 1);
        mem_w32(K_ACT_BUDGET, mem_r32(K_ACT_BUDGET) + 10);
        return;
    }
    if (mem_r8(port + K_PORT_TYPE) == 3) {
        mem_w8(port + K_PORT_ACT_SENDS, 1);
        return;
    }
    if (mem_r16(port + K_PORT_STABLE)) return;
    for (s32 i = 5; i >= 0; --i) mem_w8(port + K_PORT_ACT_SENDS + ((u32)(i)), 1);
}

/* 8009E3D4 */
u32 pad_port_number(u32 port)
{
    
    for (u32 k = 0; k < 2; ++k)
        if (port == K_PAD_PORTS + K_PORT_SIZE * k) return 0x10 * (k + 1);
    return 0xFF;
}

/* 8009E40C */
u32 libpad_port(u32 port)
{
    
    return (port & 0xF0u) ? K_PAD_PORTS + K_PORT_SIZE : K_PAD_PORTS;
}

/* 8009E8B8 */
u32 libpad_busy(u32 p)
{
    
    if (!mem_r16(p + K_PORT_STABLE)) return 1;
    return mem_r8(p + K_PORT_STATE) != 0xFFu ? 1u : 0u;
}

/* 8009E464 */
u32 pad_direct_request(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r8(mem_r32(port + K_PORT_RX)) == 0xF3) {
        if (!mem_r8(port + K_PORT_TYPE)) return 0;
        if (mem_r8(port + K_PORT_STATE) == 0xFF) return 0;
        if (mem_r8(port + K_PORT_RESET) == 2) lib_call(mem_r32(K_RESET_FN), port, 0, 0, 0);
    }
    const u32 state = mem_r8(port + K_PORT_STATE);
    if (state == 1 || state == 0 || state == 0xFE || state == 0xFF) return 0;
    { const u32 request = mem_r32(port + K_PORT_REQUEST); if (request) lib_call(request, port, 0, 0, 0); }
    return 0;
}

/* 8009E574 */
void pad_direct_result(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 id = mem_r8(mem_r32(port + K_PORT_RX));
    if (!(id & 0xF0u)) {
        mem_w8(mem_r32(port + K_PORT_RECV), 0xFF);
        mem_w8(mem_r32(port + K_PORT_RECV) + 1, 0);
        mem_w8(port + K_PORT_TYPE, 0);
        mem_w8(port + K_PORT_RECV_LEN, 0);
        lib_call(mem_r32(K_RESET_FN), port, 0, 0, 0);
        return;
    }
    const u32 type = id >> 4, old_type = mem_r8(port + K_PORT_TYPE);
    mem_w8(port + K_PORT_TYPE, type);
    if (type == 0xF) {
        mem_w8(port + K_PORT_TYPE, old_type);
    } else {
        mem_w8(mem_r32(port + K_PORT_RECV), 0);
        mem_w8(mem_r32(port + K_PORT_RECV) + 1, mem_r8(mem_r32(port + K_PORT_RX)));
        mem_w8(port + K_PORT_RECV_LEN, mem_r8(port + K_PORT_RX_COUNT));
        for (u32 i = 2; ((s32)(i)) < ((s32)(mem_r8(port + K_PORT_RX_COUNT))); ++i)
            mem_w8(mem_r32(port + K_PORT_RECV) + i, mem_r8(mem_r32(port + K_PORT_RX) + i));
    }
    bool reset;
    if (mem_r8(mem_r32(port + K_PORT_RX) + 1) != 0) reset = mem_r8(port + K_PORT_TYPE) != old_type;
    else if (mem_r8(port + K_PORT_STATE) == 1 && !mem_r32(port + K_PORT_REQUEST)) reset = mem_r8(port + K_PORT_TYPE) != old_type;
    else if (!mem_r8(port + K_PORT_CONFIG)) reset = true;
    else reset = mem_r8(port + K_PORT_TYPE) != old_type;
    if (reset) lib_call(mem_r32(K_RESET_FN), port, 0, 0, 0);

    u32 state = mem_r8(port + K_PORT_STATE);
    mem_w8(port + K_PORT_FAILS, 0);
    if (state == 0xFF) return;
    if (state != 0 && !mem_r8(port + K_PORT_COMMAND)) return;
    if (((state - 2) & 0xFFu) < 0xFC && mem_r8(mem_r32(port + K_PORT_RX)) != 0xF3) {
        lib_call(mem_r32(K_RESET_FN), port, 0, 0, 0);
        return;
    }
    state = mem_r8(port + K_PORT_STATE);
    if (state == 1) {
        const u32 s = mem_r8(port + K_PORT_STATE);
        mem_w8(port + K_PORT_STEP, 0);
        mem_w8(port + K_PORT_STATE, s + 1);
    } else if (state == 0) {
        const u32 s = mem_r8(port + K_PORT_STATE);
        mem_w8(port + K_PORT_RESET, 1);
        mem_w8(port + K_PORT_STATE, s + 1);
    } else if (state == 0xFE) {
        mem_w8(port + K_PORT_STATE, 0xFF);
    } else {
        const u32 result = mem_r32(port + K_PORT_RESULT);
        const u32 step = result ? lib_call(result, port, 0, 0, 0) : K_RECV_AT_LOAD_INFO;
        mem_w8(port + K_PORT_STATE, mem_r8(port + K_PORT_STATE) + step);
    }
}

u32 pad_command(u32 fn, u32 port, u32 param)
{
    
    u32 command;
    switch (fn) {
    case 0x8009DD44u: command = 0x45; break;
    case 0x8009DDB8u: command = 0x4B; break;
    case 0x8009DD58u: command = 0x4C; break;
    case 0x8009DD78u: command = 0x46; break;
    default: command = 0x47; break;
    }
    mem_w8(port + K_PORT_COMMAND, command);
    if (fn == 0x8009DD44u || fn == 0x8009DDB8u) {
        mem_w32(port + K_PORT_SEND_DATA, 0);
        mem_w8(port + K_PORT_SEND_LEN, 0);
        return command;
    }
    mem_w32(port + K_PORT_SEND_DATA, port + K_PORT_PARAM);
    mem_w8(port + K_PORT_PARAM, param);
    mem_w8(port + K_PORT_SEND_LEN, 1);
    return 1;
}

/* 8009D5EC */
void pad_info_request(u32 port)
{
    
    GUEST_FRAME(f, 0x18);
    switch (mem_r8(port + K_PORT_STATE)) {
    case 2: pad_command(0x8009DD58u, port, mem_r8(port + K_PORT_STEP)); break;
    case 3: pad_command(0x8009DD78u, port, mem_r8(port + K_PORT_STEP)); break;
    case 4:
        if (!mem_r8(port + K_PORT_SUB_STEP)) pad_command(0x8009DD98u, port, mem_r8(port + K_PORT_STEP));
        else pad_command(0x8009DDB8u, port, 0);
        break;
    default: break;
    }
}

/* 8009D694 */
u32 pad_info_result(u32 port)
{
    
    switch (mem_r8(port + K_PORT_STATE)) {
    case 2: {
        const u32 rx = mem_r32(port + K_PORT_RX);
        if (mem_r8(rx + 2) || mem_r8(rx + 3)) return 0;
        mem_w16(mem_r32(port + K_PORT_MODES) + 2 * mem_r8(port + K_PORT_STEP), mem_r8(rx + 5) + (((u32)(mem_r8(rx + 4))) << 8));
        const u32 id = mem_r16(mem_r32(port + K_PORT_MODES) + 2 * mem_r8(port + K_PORT_STEP));
        if (mem_r16(port + K_PORT_CHECK) != id) {
            mem_w16(port + K_PORT_CHECK, id);
            return 0;
        }
        const u32 next = mem_r8(port + K_PORT_STEP) + 1u, count = mem_r8(port + K_PORT_MODE_COUNT);
        mem_w16(port + K_PORT_CHECK, 0);
        mem_w8(port + K_PORT_RETRY, 0);
        mem_w8(port + K_PORT_STEP, next);
        if ((next & 0xFFu) < count) return 0;
        mem_w8(port + K_PORT_STEP, 0);
        return 1;
    }
    case 3: {
        const u32 rx = mem_r32(port + K_PORT_RX);
        if (mem_r8(rx + 2) || mem_r8(rx + 3)) return 0;
        const u32 entry = mem_r32(port + K_PORT_ACTS) + 5 * mem_r8(port + K_PORT_STEP);
        const bool same = mem_r8(entry) == mem_r8(rx + 4) && mem_r8(entry + 1) == (mem_r8(rx + 5) & 0x7Fu) &&
                          mem_r8(entry + 2) == mem_r8(rx + 6) && mem_r8(entry + 3) == mem_r8(rx + 7) &&
                          mem_r8(entry + 4) == (mem_r8(rx + 5) >> 7);
        mem_w16(port + K_PORT_CHECK, same ? 0u : 0xFFFFu);
        mem_w8(entry, mem_r8(mem_r32(port + K_PORT_RX) + 4));
        mem_w8(entry + 1, mem_r8(mem_r32(port + K_PORT_RX) + 5) & 0x7Fu);
        mem_w8(entry + 2, mem_r8(mem_r32(port + K_PORT_RX) + 6));
        mem_w8(entry + 3, mem_r8(mem_r32(port + K_PORT_RX) + 7));
        mem_w8(entry + 4, mem_r8(mem_r32(port + K_PORT_RX) + 5) >> 7);
        if (mem_r16(port + K_PORT_CHECK)) return 0;
        const u32 next = mem_r8(port + K_PORT_STEP) + 1u, count = mem_r8(port + K_PORT_ACT_COUNT);
        mem_w8(port + K_PORT_RETRY, 0);
        mem_w8(port + K_PORT_STEP, next);
        if ((next & 0xFFu) < count) return 0;
        mem_w8(port + K_PORT_STEP, 0);
        mem_w8(port + K_PORT_SUB_STEP, 0);
        return 1;
    }
    case 4: {
        const u32 rx = mem_r32(port + K_PORT_RX);
        if (mem_r8(rx + 2)) {
            mem_w8(port + K_PORT_SUB_STEP, 0);
            return 0;
        }
        const u32 list = mem_r32(port + K_PORT_COMBS) + 8 * mem_r8(port + K_PORT_STEP);
        u32 src;
        s32 bytes;
        if (!mem_r8(port + K_PORT_SUB_STEP)) {
            const u32 length = mem_r8(rx + 4);
            mem_w8(port + K_PORT_SUB_STEP, length);
            mem_w8(list, length);
            src = mem_r32(port + K_PORT_RX) + 5;
            u32 data;
            if (!mem_r8(port + K_PORT_STEP)) data = mem_r32(port + K_PORT_COMBS) + (((u32)(mem_r8(port + K_PORT_COMB_COUNT))) << 3);
            else data = mem_r32(list - 4) + ((mem_r8(list - 8) + 3u) & 0x1FCu);
            mem_w32(list + 4, data);
            mem_w32(K_COMB_CURSOR, data);
            bytes = 3;
        } else {
            src = rx + 3;
            bytes = 5;
        }
        bool ended = false;
        for (; bytes > 0; --bytes) {
            if (!mem_r8(port + K_PORT_SUB_STEP)) {
                ended = true;
                break;
            }
            const u32 cursor = mem_r32(K_COMB_CURSOR);
            if (!(cursor < port + K_PORT_TABLE_END)) {
                mem_w8(port + K_PORT_STEP, 0);
                mem_w8(port + K_PORT_SUB_STEP, 0);
                return 0;
            }
            if (mem_r8(cursor) != mem_r8(src)) mem_w16(port + K_PORT_CHECK, 0xFFFF);
            const u32 at = mem_r32(K_COMB_CURSOR);
            mem_w8(at, mem_r8(src));
            ++src;
            mem_w32(K_COMB_CURSOR, at + 1);
            mem_w8(port + K_PORT_SUB_STEP, mem_r8(port + K_PORT_SUB_STEP) - 1u);
        }
        if (!ended && mem_r8(port + K_PORT_SUB_STEP)) return 0;
        if (mem_r16(port + K_PORT_CHECK)) {
            mem_w16(port + K_PORT_CHECK, 0);
            mem_w8(port + K_PORT_SUB_STEP, 0);
            return 0;
        }
        const u32 next = mem_r8(port + K_PORT_STEP) + 1u, count = mem_r8(port + K_PORT_COMB_COUNT);
        mem_w8(port + K_PORT_STEP, next);
        if ((next & 0xFFu) < count) {
            mem_w8(port + K_PORT_SUB_STEP, 0);
            mem_w8(port + K_PORT_RETRY, 0);
            return 0;
        }
        mem_w8(port + K_PORT_RESET, 6);
        mem_w8(port + K_PORT_STATE, 0xFE);
        mem_w8(port + K_PORT_RETRY, 0);
        return 0;
    }
    default: return 1;
    }
}

/* 8009DA8C */
u32 pad_align_queue(u32 p, u32 data)
{
    
    GUEST_FRAME(f, 0x20);
    if (lib_call(mem_r32(K_BUSY_FN), p, 0, 0, 0)) return 0;
    mem_w8(p + K_PORT_STATE, 1);
    mem_w32(p + K_PORT_REQUEST, 0x8009DAF4u);
    mem_w32(p + K_PORT_ALIGN, data);
    mem_w32(p + K_PORT_RESULT, 0x8009DB10u);
    return 1;
}

/* 8009DAF4 */
u32 pad_align_request(u32 p)
{
    
    const u32 data = mem_r32(p + K_PORT_ALIGN);
    mem_w8(p + K_PORT_COMMAND, 0x4D);
    mem_w8(p + K_PORT_SEND_LEN, 6);
    mem_w32(p + K_PORT_SEND_DATA, data);
    return 6;
}

/* 8009DB10 */
u32 pad_align_result(u32 p)
{
    
    if (mem_r8(p + K_PORT_ACT_COUNT)) {
        for (u32 act = 0;; ++act) {
            u32 data = mem_r32(p + K_PORT_ALIGN);
            s32 given = 0;
            for (u32 i = 0; i < 6; ++i)
                if (mem_r8(data + i) == act) ++given;
            s32 size = mem_r8(mem_r32(p + K_PORT_ACTS) + 5 * act + 2);
            data = mem_r32(p + K_PORT_ALIGN);
            if (!size) size = 1;
            for (u32 i = 0; i < 6; ++i) {
                if (mem_r8(data + i) != act) continue;
                if (given < size) {
                    mem_w8(p + K_PORT_IDS + i, 0xFF);
                    --given;
                } else {
                    mem_w8(p + K_PORT_IDS + i, act);
                }
            }
            if (!(((s32)(act + 1)) < ((s32)(mem_r8(p + K_PORT_ACT_COUNT))))) break;
        }
    }
    mem_w8(p + K_PORT_STATE, 0xFE);
    return 0;
}

/* 8009DBD8 */
u32 pad_mode_queue(u32 p, u32 mode, u32 lock)
{
    
    GUEST_FRAME(f, 0x28);
    if (lib_call(mem_r32(K_BUSY_FN), p, 0, 0, 0)) return 0;
    const u32 current = mem_r8(p + K_PORT_CUR_MODE);
    mem_w8(p + K_PORT_STATE, 1);
    mem_w32(p + K_PORT_REQUEST, 0x8009DC70u);
    mem_w32(p + K_PORT_RESULT, 0x8009DCC4u);
    mem_w8(p + K_PORT_MODE, mode);
    mem_w8(p + K_PORT_LOCK, lock);
    mem_w8(p + K_PORT_SAME_MODE, (mode & 0xFFu) == current ? 1u : 0u);
    return 1;
}

/* 8009DC70 */
u32 pad_mode_request(u32 p)
{
    
    const u32 step = mem_r8(p + K_PORT_STATE);
    if (step == 2) {
        mem_w8(p + K_PORT_COMMAND, 0x44);
        mem_w32(p + K_PORT_SEND_DATA, p + K_PORT_MODE);
        mem_w8(p + K_PORT_SEND_LEN, 2);
        return p + K_PORT_MODE;
    }
    if (step == 3) {
        mem_w8(p + K_PORT_COMMAND, 0x4D);
        mem_w32(p + K_PORT_SEND_DATA, p + K_PORT_IDS);
        mem_w8(p + K_PORT_SEND_LEN, 6);
        return 6;
    }
    return 0x4D;
}

/* 8009DCC4 */
u32 pad_mode_result(u32 p)
{
    
    GUEST_FRAME(f, 0x18);
    if (mem_r8(p + K_PORT_SAME_MODE)) {
        if (mem_r8(p + K_PORT_STATE) == 2) return 1;
        mem_w8(p + K_PORT_STATE, 0xFE);
        return 0;
    }
    lib_call(mem_r32(K_RESET_FN), p, 0, 0, 0);
    return 0;
}

/* 8009D1D0 */
void pad_act_set(u32 p, u32 data, u32 len)
{
    
    mem_w32(p + K_PORT_ACT_DATA, data);
    mem_w8(p + K_PORT_ACT_LEN, len);
}

/* 8009D0FC */
u32 libpad_set_act_align(u32 port, u32 data)
{
    
    GUEST_FRAME(f, 0x18);
    return pad_align_queue(lib_call(mem_r32(K_PORT_LOOKUP_FN), port, data, 0, 0), data);
}

/* 8009D134 */
u32 libpad_set_main_mode(u32 port, u32 mode, u32 lock)
{
    
    GUEST_FRAME(f, 0x20);
    return pad_mode_queue(lib_call(mem_r32(K_PORT_LOOKUP_FN), port, mode, lock, 0), mode & 0xFFu, lock & 0xFFu);
}

/* 8009D17C */
void libpad_set_act(u32 port, u32 data, u32 len)
{
    
    GUEST_FRAME(f, 0x20);
    pad_act_set(lib_call(mem_r32(K_PORT_LOOKUP_FN), port, data, len, 0), data, len);
}

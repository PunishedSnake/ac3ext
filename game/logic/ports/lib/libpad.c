/*
 * ports/lib/libpad.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libpad.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PAD_PORTS (0x800C7CB8u)

#define K_PORT_SIZE (240u)

#define K_CMD_BUF_A (0x800C7C28u)

#define K_CMD_BUF_B (0x800C7C70u)

#define K_CMD_BUF_SIZE (35u)

#define K_HANDLERS (0x800B4684u)

#define K_DIRECT_CMDS (0x800B469Cu)

#define K_IDLE_HANDLER (0x800B46A8u)

#define K_PORT_ARRAY (0x800B46B8u)

#define K_READY (0x800B46BCu)

#define K_MULTITAP (0x800B46D0u)

#define K_VSYNC_PARAM (0x800C7BF8u)

#define K_PORT_ZERO (12)
#define K_PORT_SELF (16)
#define K_PORT_RECV (48)
#define K_PORT_CMD_A (60)
#define K_PORT_CMD_B (64)

#define K_PORT_IDS (93)
#define K_PORT_ID_COUNT (6)

static const u32 K_HANDLER_FNS[6] = {0x8009DF98u, 0x8009DF30u, 0x8009E09Cu, 0x8009E158u, 0x8009E3D4u,
                                0x8009E40Cu};

#define K_IDLE_FN (0x8009E08Cu)

static const u32 K_DIRECT_FNS[3] = {0x8009E464u, 0x8009E8B8u, 0x8009E574u};

static const u32 K_VSYNC_FNS[2] = {0x8009BABCu, 0x8009BA54u};

#define K_BZERO_SIZE (2 * K_PORT_SIZE)

/* 8009BA28 */
u32 pad_set_vsync_param(void)
{
    
    mem_w32(K_VSYNC_PARAM + 4, K_VSYNC_FNS[0]);
    mem_w32(K_VSYNC_PARAM + 8, K_VSYNC_FNS[1]);
    mem_w32(K_VSYNC_PARAM, 0);
    mem_w32(K_VSYNC_PARAM + 12, 0);
    return K_VSYNC_PARAM + 4;
}

/* 8009E430 */
u32 pad_direct_handlers(void)
{
    
    for (u32 k = 0; k < 3; ++k) mem_w32(K_DIRECT_CMDS + 4 * k, K_DIRECT_FNS[k]);
    return K_DIRECT_FNS[2];
}

/* 8009DDD0 */
u32 pad_init_direct(u32 buf0, u32 buf1)
{
    
    GUEST_FRAME(f, 0x20);
    mem_w32(K_READY, 0);
    mem_w32(K_MULTITAP, 0);
    pad_direct_handlers();
    for (u32 k = 0; k < 6; ++k) mem_w32(K_HANDLERS + 4 * k, K_HANDLER_FNS[k]);
    mem_w32(K_PORT_ARRAY, K_PAD_PORTS);
    mem_w32(K_IDLE_HANDLER, K_IDLE_FN);
    mem_fill(K_PAD_PORTS, 0, K_BZERO_SIZE);
    mem_w32(K_PAD_PORTS + K_PORT_RECV, buf0);
    mem_w32(K_PAD_PORTS + K_PORT_SIZE + K_PORT_RECV, buf1);
    for (u32 k = 0; k < 2; ++k) {
        const u32 port = K_PAD_PORTS + K_PORT_SIZE * k;
        mem_w32(port + K_PORT_ZERO, 0);
        mem_w32(port + K_PORT_SELF, port);
        mem_w8(mem_r32(port + K_PORT_RECV), 0xFF);
        mem_w8(mem_r32(port + K_PORT_RECV) + 1, 0);
        mem_w32(port + K_PORT_CMD_A, K_CMD_BUF_A + K_CMD_BUF_SIZE * k);
        mem_w32(port + K_PORT_CMD_B, K_CMD_BUF_B + K_CMD_BUF_SIZE * k);
        for (u32 i = 0; i < K_PORT_ID_COUNT; ++i) mem_w8(port + K_PORT_IDS + i, 0xFF);
    }
    pad_set_vsync_param();
    mem_w32(K_READY, 1);
    return 1;
}

/* 8009CD10 */
u32 pad_chk_vsync_api(void)
{
    
    GUEST_FRAME(f, 0x18);
    return psx_pad_chk_vsync();
}

/* 8009CD30 */
u32 pad_start_com_api(void)
{
    
    GUEST_FRAME(f, 0x18);
    return psx_pad_start_com();
}

/* 8009CD50 */
u32 pad_stop_com_api(void)
{
    
    GUEST_FRAME(f, 0x18);
    return 0;
}

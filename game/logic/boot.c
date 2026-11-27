/*
 * boot.c - translated from upstream AC3-decomp engine/sim/game/boot.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BSS_START (0x800BCE40u)

#define K_BSS_END (0x800CBFE8u)

#define K_STACK_TOP_WORD (0x800257DCu)

#define K_CRT0_RETURN (0x800257D4u)

bool load_exe(const std::vector<u8> exe)
{
    if (exe.size() < 0x800 || memcmp(exe.data(), "PS-X EXE", 8) != 0) return false;
    u32 t_addr = 0, t_size = 0;
    memcpy(&t_addr, exe.data() + 0x18, 4);
    memcpy(&t_size, exe.data() + 0x1C, 4);
    if (exe.size() < 0x800u + t_size) return false;
    u8* dst = mem_ptr(t_addr, t_size);
    if (!dst) return false;
    memcpy(dst, exe.data() + 0x800, t_size);
    return true;
}

/* 8002572C */
u32 up_boot(void)
{
    
    for (u32 a = K_BSS_START; a < K_BSS_END; a += 4) mem_w32(a, 0);
    g_ac3.sp = mem_r32(K_STACK_TOP_WORD) | 0x80000000u;
    return main_start(K_CRT0_RETURN);
}

/* 800261A8 */
u32 main_start(u32 ra)
{
    
    g_ac3.sp -= 0x18;
    mem_w32(g_ac3.sp + 0x10, ra);
    flow_init();
    psx_vsync(0);
    psx_set_disp_mask(1);
    return frame_start();
}

/* 80026044 */
u32 boot_phase(void)
{
    
    return 0x60000004u;
}

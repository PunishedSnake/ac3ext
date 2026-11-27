/*
 * flow/boot.c - program start: load ACE3.BIN, run crt0 and main().
 *
 * Ported from upstream AC3-decomp (sim/game/boot.cpp).
 */
#include "flow/boot.h"

#include "core/guest.h"
#include "core/hw.h"
#include "core/mem.h"
#include "core/state.h"
#include "flow/frame.h"
#include "logic/port.h"   /* the translated game logic */

#include <string.h>

#define PSX_EXE_HEADER_SIZE  0x800u
#define PSX_EXE_TEXT_ADDR    0x18u   /* header: load address */
#define PSX_EXE_TEXT_SIZE    0x1Cu   /* header: bytes to load */

bool boot_load_executable(const u8 *exe, u32 size)
{
    u32 text_addr, text_size;
    u8 *dest;
    if (size < PSX_EXE_HEADER_SIZE || memcmp(exe, "PS-X EXE", 8) != 0) return false;
    memcpy(&text_addr, exe + PSX_EXE_TEXT_ADDR, 4);
    memcpy(&text_size, exe + PSX_EXE_TEXT_SIZE, 4);
    if (size < PSX_EXE_HEADER_SIZE + text_size) return false;
    dest = mem_ptr(text_addr, text_size);
    if (!dest) return false;
    memcpy(dest, exe + PSX_EXE_HEADER_SIZE, text_size);
    return true;
}

/* 8002572C: crt0. Clears BSS, sets the stack and calls main(). */
u32 boot_game(void)
{
    for (u32 addr = EXE_BSS_START; addr < EXE_BSS_END; addr += 4) mem_w32(addr, 0);
    g_ac3.sp = mem_r32(EXE_STACK_TOP_WORD) | 0x80000000u;
    return boot_main_start(EXE_CRT0_RETURN);
}

/* 800261A8: main(), up to the first frame. main()'s 0x18-byte frame holds
 * its return address; the frame loop (flow/frame.c) keeps it open. */
u32 boot_main_start(u32 return_address)
{
    g_ac3.sp -= 0x18;
    mem_w32(g_ac3.sp + 0x10, return_address);
    flow_init();
    psx_vsync(0);
    psx_set_disp_mask(1);
    return frame_begin();
}

/* 80026044: the first phase. Switches to phase group 4 with a fresh heap. */
u32 boot_phase(void)
{
    return 0x60000004u;   /* PHASE_RESULT_RESET_HEAP | PHASE_RESULT_GOTO_GROUP | 4 */
}

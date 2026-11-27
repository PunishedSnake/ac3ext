/*
 * ports/lib/libapi.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libapi.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PAD_INIT_FLAG (0x800BCB34u)

#define K_SIO_REGS (0x800BCB38u)

#define K_INTR_REGS (0x800BCB3Cu)

#define K_PAD_HOOK (0x800CBFB8u)

#define K_PAD_HANDLER_FN (0x800AFAFCu)
#define K_PAD_VERIFIER_FN (0x800AFB64u)

#define K_SIO_CTRL (0xAu)

#define K_DEVICE_TABLE (0x150u)

#define K_DEVICE_SIZE (80u)

#define K_DEVICE_FIRST_FILE (0x34u)

#define K_PATCHED_FIRST_FILE (0x800CBF88u)

#define K_PATCHED_DEVICE (0x800CBF90u)

/* 800AF2F8 */
u32 api_remove96_entry(void)
{
    
    return 0;
}

/* 800AF794 */
u32 api_firstfile_patched(u32 path, u32 entry, u32 a2)
{
    
    GUEST_FRAME(f, 0x30);
    if (!mem_r32(path)) mem_w32(path, 1);
    const u32 bytes = mem_r32(K_DEVICE_TABLE + 4);
    const u32 table = mem_r32(K_DEVICE_TABLE);
    const u32 replacement = mem_r32(K_PATCHED_FIRST_FILE);
    const u32 end = table + (bytes / K_DEVICE_SIZE) * K_DEVICE_SIZE;
    for (u32 dev = table; dev < end; dev += K_DEVICE_SIZE) {
        const u32 name = mem_r32(dev);
        if (name && libc_strcmp(name, K_PATCHED_DEVICE) == 0) {
            mem_w32(dev + K_DEVICE_FIRST_FILE, replacement);
            break;
        }
    }
    return lib_call(mem_r32(K_PATCHED_FIRST_FILE), path, entry, a2, 0);
}

/* 800AF8A8 */
void api_set_init_pad_flag(u32 v)
{
    
    mem_w32(K_PAD_INIT_FLAG, v);
}

/* 800AF8B4 */
u32 api_read_init_pad_flag(void)
{
    
    return mem_r32(K_PAD_INIT_FLAG);
}

/* 800AFA4C */
u32 api_pad_hook_install(void)
{
    
    GUEST_FRAME(f, 0x18);
    psx_enter_critical_section();
    mem_w32(K_PAD_HOOK + 4, K_PAD_HANDLER_FN);
    mem_w32(K_PAD_HOOK + 8, K_PAD_VERIFIER_FN);
    mem_w32(K_PAD_HOOK, 0);
    mem_w32(K_PAD_HOOK + 12, 0);
    psx_exit_critical_section();
    return 1;
}

/* 800AFAC4 */
u32 api_pad_hook_remove(void)
{
    
    GUEST_FRAME(f, 0x18);
    psx_enter_critical_section();
    psx_exit_critical_section();
    return 1;
}

u32 api_pad_init(u32 fn)
{
    
    GUEST_FRAME(f, 0x28);
    psx_enter_critical_section();
    psx_exit_critical_section();
    api_pad_hook_install();
    mem_w32(K_PAD_INIT_FLAG, 1);
    return 1;
}

/* 800AF9E4 */
u32 api_start_pad(void)
{
    
    GUEST_FRAME(f, 0x18);
    return 1;
}

/* 800AFA14 */
u32 api_stop_pad(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 v = api_pad_hook_remove();
    mem_w32(K_PAD_INIT_FLAG, 0);
    return v;
}

/* 800AFAFC */
u32 api_pad_intr(void)
{
    
    GUEST_FRAME(f, 0x10);
    mem_w16(mem_r32(K_SIO_REGS) + K_SIO_CTRL, 0);
    const u32 count = FRAME_AT(f, 0);
    mem_w32(count, 10);
    do {
        mem_w32(count, mem_r32(count) - 1);
    } while (mem_r32(count) != 0xFFFFFFFFu);
    return 0;
}

/* 800AFB64 */
u32 api_pad_intr_pending(void)
{
    
    const u32 regs = mem_r32(K_INTR_REGS);
    if (!(mem_r32(regs + 4) & 1u)) return 0;
    return (mem_r32(regs) & 1u) ? 1u : 0u;
}

/* 800AFCF8 */
u32 api_stub_minus1(u32 p)
{
    
    (void)mem_r32(p);
    return 0xFFFFFFFFu;
}

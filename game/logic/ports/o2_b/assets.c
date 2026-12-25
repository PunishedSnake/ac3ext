/*
 * ports/o2_b/assets.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/assets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU_STATE (0x80112DC4u)

#define K_FRONTEND_LOADER (0x800BCE50u)

#define K_ULZ_MAGIC (0x1A7A6C55u)

#define K_TIM_WORKSPACE_BYTES (0x9000u)

#define K_SAVED_PALETTE (0xD0u)
#define K_WORKING_PALETTE (0xD4u)

#define K_PALETTE_RECT (0xD8u)

/* 800ED000 */
u32 o2_upload_tim_positioned(u32 tim, u32 imageX, u32 imageY, u32 paletteX, u32 paletteY)
{
    
    GUEST_FRAME(frame, 56);
    const u32 workspace = mem_alloc(K_TIM_WORKSPACE_BYTES);
    u32 source = tim;
    if (mem_r32(tim) == K_ULZ_MAGIC) {
        ulz_decode(tim, workspace);
        source = workspace;
    }
    mem_w32(FRAME_AT(frame, 16), ((u32)(((s16)(paletteY)))));
    load_tim_at(source, ((u32)(((s16)(imageX)))), ((u32)(((s16)(imageY)))), ((u32)(((s16)(paletteX)))), ((u32)(((s16)(paletteY)))));
    return heap_set(workspace);
}

/* 800ECD20 */
u32 o2_restore_frontend_heap(void)
{
    
    GUEST_FRAME(frame, 0x18);
    return heap_set(mem_r32(mem_r32(K_FRONTEND_LOADER) + 0x60));
}

/* 800ECE38 */
u32 o2_upload_pack_sized(u32 pack, u32 bytes)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 workspace = mem_alloc(bytes);
    u32 directory = pack;
    if (mem_r32(pack) == K_ULZ_MAGIC) {
        ulz_decode(pack, workspace);
        directory = workspace;
    }
    const u32 entries = ld_relocate_dir(directory);
    g_menu_pictures = true;
    ld_upload_tims(entries, mem_r32s(directory));
    g_menu_pictures = false;
    heap_set(workspace);
    return 1;
}

/* 800ECEC8 */
u32 o2_upload_packed_tims(u32 pack)
{
    
    GUEST_FRAME(frame, 0x28);
    const s32 count = mem_r32s(pack);
    const u32 workspace = mem_alloc(K_TIM_WORKSPACE_BYTES);
    const u32 entries = ld_relocate_dir(pack);
    for (s32 i = 0; i < count; ++i) {
        u32 tim = mem_r32(entries + 4 * ((u32)(i)));
        if (mem_r32(tim) == K_ULZ_MAGIC) {
            ulz_decode(tim, workspace);
            tim = workspace;
        }
        load_tim(tim);
    }
    heap_set(workspace);
    return 1;
}

/* 800ED0D4 */
u32 o2_upload_menu_palette(u32 pack)
{
    
    GUEST_FRAME(frame, 0x18);
    if (pack) o2_upload_pack_sized(pack, 0x10000);        /* (0: its pictures are there already) */
    u32 menu = mem_r32(K_MENU_STATE);
    psx_store_image(menu + K_PALETTE_RECT, mem_r32(menu + K_SAVED_PALETTE));
    for (u32 i = 0; i < 64; ++i) {
        menu = mem_r32(K_MENU_STATE);
        mem_w32(mem_r32(menu + K_WORKING_PALETTE) + 4 * i, 0xCE73CE73u);
    }
    menu = mem_r32(K_MENU_STATE);
    psx_load_image(menu + K_PALETTE_RECT, mem_r32(menu + K_WORKING_PALETTE));
    return 0;
}

/* 800EDC80 */
u32 o2_find_halfword(u32 values, s32 value, s32 count)
{
    
    const s16 needle = ((s16)(value));
    for (s32 i = 0; i < count; ++i)
        if (mem_r16s(values + 2 * ((u32)(i))) == needle)
            return ((u32)(i));
    return 0;
}

/*
 * ports/o134/resource_loading.c - translated from upstream AC3-decomp engine/sim/game/ports/o134/resource_loading.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_ULZ_MAGIC (0x1A7A6C55u)
#define K_TEXTURE_SCRATCH_SIZE (0x10000u)

#define K_FLOW (0x800DD910u)
#define K_REQUIRED_DISC (0x800DD8D4u)

/* 800D8AF0 */
u32 o1_resource_read(u32 directory, u32 filename, u32 capacity, u32 sizeOut)
{
    
    GUEST_FRAME(frame, 120);
    const u32 path = FRAME_AT(frame, 16);
    libc_strcpy(path, directory);
    const u32 length = libc_strlen(directory);
    libc_strcpy(path + length, filename);
    u32 buffer = mem_alloc(capacity);
    const u32 file = psx_file_open(path, 1);
    if (file == 0xFFFFFFFFu) {
        mem_w32(sizeOut, file); buffer = 0;
    } else {
        mem_w32(sizeOut, psx_file_read(file, buffer, capacity));
    }
    psx_file_close(file);
    return buffer;
}

/* 800D8BA8 */
u32 o1_texture_set_upload(u32 directory)
{
    
    GUEST_FRAME(frame, 32);
    const u32 scratch = mem_alloc(0x30000);
    if (mem_r32(directory) == K_ULZ_MAGIC) {
        ulz_decode(directory, scratch); directory = scratch;
    }
    const s32 count = mem_r32s(directory);
    ld_upload_tims(ld_relocate_dir(directory), count);
    heap_set(scratch);
    return 1;
}

/* 800D8C30 */
u32 o1_texture_directory_upload(u32 directory)
{
    
    GUEST_FRAME(frame, 40);
    const s32 count = mem_r32s(directory);
    const u32 scratch = mem_alloc(K_TEXTURE_SCRATCH_SIZE);
    const u32 entries = ld_relocate_dir(directory);
    for (s32 i = 0; i < count; ++i) {
        u32 texture = mem_r32(entries + 4 * ((u32)(i)));
        if (mem_r32(texture) == K_ULZ_MAGIC) {
            ulz_decode(texture, scratch); texture = scratch;
        }
        load_tim(texture);
    }
    return heap_set(scratch);
}

/* 800D8CEC */
u32 o1_texture_upload(u32 texture)
{
    
    GUEST_FRAME(frame, 32);
    const u32 scratch = mem_alloc(K_TEXTURE_SCRATCH_SIZE);
    if (mem_r32(texture) == K_ULZ_MAGIC) {
        ulz_decode(texture, scratch); texture = scratch;
    }
    load_tim(texture);
    return heap_set(scratch);
}

/* 800D8D64 */
u32 o1_texture_upload_at(u32 texture, u32 pixelX, u32 pixelY, u32 paletteX, u32 paletteY)
{
    
    GUEST_FRAME(frame, 56);
    const u32 scratch = mem_alloc(K_TEXTURE_SCRATCH_SIZE);
    if (mem_r32(texture) == K_ULZ_MAGIC) {
        ulz_decode(texture, scratch); texture = scratch;
    }
    const u32 y = ((u32)(((s16)(paletteY))));
    mem_w32(FRAME_AT(frame, 16), y);
    load_tim_at(texture, ((u32)(((s16)(pixelX)))), ((u32)(((s16)(pixelY)))), ((u32)(((s16)(paletteX)))), y);

    return heap_set(scratch);
}

/* 800D8E38 */
u32 o1_texture_palette_upload(u32 texture, u32 paletteOut, u32 greyOut)
{
    
    GUEST_FRAME(frame, 48);
    const u32 rectangle = FRAME_AT(frame, 16);
    mem_w16(rectangle, 432); mem_w16(rectangle + 2, 56);
    mem_w16(rectangle + 4, 16); mem_w16(rectangle + 6, 8);
    const u32 scratch = mem_alloc(K_TEXTURE_SCRATCH_SIZE);
    if (mem_r32(texture) == K_ULZ_MAGIC) {
        ulz_decode(texture, scratch); texture = scratch;
    }
    load_tim(texture);
    for (u32 word = 0; word < 8; ++word) {
        const u32 colour = mem_r32(texture + 20 + 4 * word);
        mem_w32(paletteOut + 4 * word, colour);
        mem_w32(greyOut + 4 * word, 0xCE73CE73u);
    }
    psx_load_image(rectangle, greyOut);
    return heap_set(scratch);
}

/* 800D8F3C */
u32 o1_draw_mode_packet(u32 description, u32 packet, u32 orderingTable)
{
    
    GUEST_FRAME(frame, 40);
    const u32 drawField = mem_r8(description), dither = mem_r8(description + 1);
    const u32 depth = mem_r8(description + 2), blend = mem_r8(description + 3);
    const u32 y = mem_r16(description + 6), x = mem_r16(description + 4);
    const u32 page = ((depth & 3) << 7) | ((blend & 3) << 5)
                   | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
    mem_w32(FRAME_AT(frame, 16), 0);
    set_draw_mode(packet, drawField, dither, page, 0);
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(orderingTable) & 0xFFFFFFu));
    mem_w32(orderingTable, (mem_r32(orderingTable) & 0xFF000000u) | (packet & 0xFFFFFFu));
    return packet + 12;
}

/* 800DA520 */
u32 o1_flow_disc_check(void)
{
    
    GUEST_FRAME(frame, 24);
    const u32 flow = mem_r32(K_FLOW);
    const u32 required = mem_r8(K_REQUIRED_DISC + mem_r32(flow + 8));
    const s32 disc = disc_number_for(required);
    if (disc == 0) { mem_w32(flow, 1); return 0; }
    if (required == 3 || disc == 3) { mem_w32(flow, 0); return 2; }
    if (disc == 4 || disc == -1) {
        if (required == 1) mem_w32(flow, mem_r32(flow + 4) ? 4 : 2);
        const u32 current = mem_r32(K_FLOW), index = mem_r32(current + 8);
        if (mem_r8(K_REQUIRED_DISC + index) == 2) mem_w32(current, mem_r32(current + 4) ? 5 : 3);
    } else if (disc == 1) {
        if (required == 1) { mem_w32(flow, 6); return 2; }
        mem_w32(flow, mem_r32(flow + 4) ? 5 : 3);
    } else if (disc == 2) {
        if (required == 2) { mem_w32(flow, 6); return 2; }
        mem_w32(flow, mem_r32(flow + 4) ? 4 : 2);
    } else {
        return 0;
    }
    kcd_open_drive();
    return 1;
}

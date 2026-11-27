/*
 * ports/o2_b/images.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/images.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_IMAGE (0x80112DFCu)

#define K_QUAD_CURSOR (332)
#define K_PALETTE_RECT (336)
#define K_IMAGE_RECT (344)

#define K_UV_RECTS (352)
#define K_SCREEN_RECTS (384)
#define K_QUAD_COUNT (416)

#define K_SCHEDULE (420)
#define K_SCHEDULE_ENTRY (424)
#define K_TILES (428)

#define K_COLUMNS (432)
#define K_ROWS (434)
#define K_TILE_WIDTH (436)
#define K_TILE_HEIGHT (438)

#define K_TICK (440)
#define K_UPLOAD_CURSOR (52672)
#define K_EXTRA_SCHEDULE (52676)
#define K_FRAME_COUNT (52680)

#define K_QUAD_BYTES (40)
#define K_UPLOAD_BYTES (52)

static void copy_rect(u32 dst, u32 src)
{
    const u32 xy = mem_r32(src), wh = mem_r32(src + 4);
    mem_w32(dst, xy); mem_w32(dst + 4, wh);
}

static void link_uploads(u32 ot, u32 first, u32 end)
{
    if (first == end) return;
    const u32 last = end - K_UPLOAD_BYTES;
    mem_w8(last, mem_r8(ot)); mem_w8(last + 1, mem_r8(ot + 1)); mem_w8(last + 2, mem_r8(ot + 2));
    mem_w8(ot, first); mem_w8(ot + 1, first >> 8); mem_w8(ot + 2, first >> 16);
}

/* 800EC340 */
void o2_image_quads_init(void)
{
    
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        for (s32 i = 0; i < mem_r32s(mem_r32(K_IMAGE) + K_QUAD_COUNT); ++i) {
            const u32 image = mem_r32(K_IMAGE);
            const u32 index = ((u32)(i));
            const u32 packet = image + 12 + buffer * 160 + index * K_QUAD_BYTES;
            const u32 rect = image + K_SCREEN_RECTS + 8 * index;
            const u32 uv = image + K_UV_RECTS + 8 * index;
            mem_w8(packet + 3, 9); mem_w8(packet + 7, 0x2C);
            for (u32 point = 0; point < 4; ++point) {
                mem_w16(packet + 8 + 8 * point, mem_r16(rect) + ((point & 1) ? mem_r16(rect + 4) : 0));
                mem_w16(packet + 10 + 8 * point, mem_r16(rect + 2) + ((point & 2) ? mem_r16(rect + 6) : 0));
                mem_w8(packet + 12 + 8 * point, mem_r8(uv) + ((point & 1) ? mem_r8(uv + 4) : 0));
                mem_w8(packet + 13 + 8 * point, mem_r8(uv + 2) + ((point & 2) ? mem_r8(uv + 6) : 0));
            }
            for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, 0x80);
            mem_w16(packet + 22, 0x9E);
            const u32 palette = mem_r32(K_IMAGE) + K_PALETTE_RECT;
            mem_w16(packet + 14, (mem_r16(palette + 2) << 6) | ((mem_r16(palette) >> 4) & 0x3F));
        }
    }
}

/* 800EC4EC */
void o2_image_layout(u32 imageRect, u32 uvRects, u32 paletteRect, u32 screenRects, s32 count)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 image = mem_r32(K_IMAGE);
    copy_rect(image + K_PALETTE_RECT, paletteRect);
    copy_rect(image + K_IMAGE_RECT, imageRect);
    mem_w32(image + K_QUAD_COUNT, ((u32)(count)));
    for (s32 i = 0; i < count; ++i) {
        const u32 offset = 8 * ((u32)(i));
        copy_rect(mem_r32(K_IMAGE) + K_UV_RECTS + offset, uvRects + offset);
        copy_rect(mem_r32(K_IMAGE) + K_SCREEN_RECTS + offset, screenRects + offset);
    }
    const u32 configured = mem_r32(K_IMAGE);
    mem_w32(configured, mem_r32(mem_r32(G_SCENE) + 4));
    mem_w32(configured + K_SCHEDULE_ENTRY, mem_r32(configured + K_SCHEDULE) + 4);
    psx_clear_image(imageRect, 0, 0, 0);
    psx_load_image(paletteRect, mem_r32(mem_r32(K_IMAGE) + K_TILES) + 4);
    const u32 ready = mem_r32(K_IMAGE);
    mem_w16(ready + K_COLUMNS, ((u32)(mem_r16s(imageRect + 4) / 8)));
    mem_w16(ready + K_ROWS, ((u32)(mem_r16s(imageRect + 6) / 8)));
    mem_w16(ready + K_TILE_WIDTH, 4); mem_w16(ready + K_TILE_HEIGHT, 4);
    mem_w32(ready + K_TICK, 0);
    mem_w16(ready + 8, 4); mem_w16(ready + 10, 0);
    o2_image_quads_init();
    const u32 state = mem_r32(K_IMAGE);
    mem_w32(state + K_EXTRA_SCHEDULE, 0); mem_w32(state + K_FRAME_COUNT, 0);
}

/* 800EC6B4 */
u32 o2_image_open(u32 imageRect, u32 uvRects, u32 paletteRect, u32 screenRects, u32 pack, s32 count)
{
    
    GUEST_FRAME(frame, 0x38);
    mem_w32(K_IMAGE, mem_alloc(0xCDCC));
    const u32 entries = ld_relocate_dir(pack);
    const u32 image = mem_r32(K_IMAGE);
    mem_w32(image + K_SCHEDULE, mem_r32(entries));
    mem_w32(image + K_TILES, mem_r32(entries + 8));
    for (s32 i = 0; i < mem_r32s(mem_r32(image + K_SCHEDULE)); ++i) {
        const u32 pointer = mem_r32(image + K_SCHEDULE) + 12 + 12 * ((u32)(i));
        mem_w32(pointer, mem_r32(pointer) + mem_r32(entries + 4));
    }
    const u32 tiles = mem_r32(mem_r32(K_IMAGE) + K_TILES);
    for (s32 i = 0; i < mem_r32s(tiles); ++i) {
        const u32 pointer = tiles + 516 + 4 * ((u32)(i));
        mem_w32(pointer, mem_r32(pointer) + mem_r32(entries + 12));
    }
    mem_w32(FRAME_AT(frame, 16), ((u32)(count)));
    o2_image_layout(imageRect, uvRects, paletteRect, screenRects, count);
    return mem_r32(mem_r32(mem_r32(K_IMAGE) + K_SCHEDULE));
}

/* 800EC824 */
u32 o2_image_buffers(void)
{
    
    const u32 image = mem_r32(K_IMAGE), scene = mem_r32(G_SCENE);
    mem_w32(image + K_QUAD_CURSOR, image + 12 + 160 * mem_r32(scene + 4));
    const u32 uploads = image + 448 + 26112 * mem_r32(scene + 4);
    mem_w32(image + K_UPLOAD_CURSOR, uploads);
    return uploads;
}

/* 800EC880 */
u32 o2_image_upload_due(u32 ot)
{
    
    GUEST_FRAME(frame, 24);
    const u32 image = mem_r32(K_IMAGE), schedule = mem_r32(image + K_SCHEDULE);
    if (!mem_r32(schedule) && mem_r32s(mem_r32(image + K_EXTRA_SCHEDULE)) >= 31) return 1;
    if (mem_r16s(image + 10) >= mem_r32s(schedule)) return 1;
    const s32 divisor = mem_r16s(image + 8), ticks = mem_r32s(image + K_TICK);
    if (!divisor) unported(0x800EC914u, "zero image-update divisor");
    if (ticks == ((s32)(0x80000000u)) && divisor == -1)
        unported(0x800EC92Cu, "overflowing image-update division");
    const s32 elapsed = ticks / divisor;
    mem_w32(image + K_SCHEDULE_ENTRY, schedule + 4 + 12 * ((u32)(mem_r16s(image + 10))));
    const u32 first = mem_r32(image + K_UPLOAD_CURSOR);
    u32 cursor = first;
    while (elapsed >= mem_r32s(mem_r32(image + K_SCHEDULE_ENTRY) + 4)) {
        const u32 update = mem_r32(image + K_SCHEDULE_ENTRY);
        const s32 count = mem_r32s(update);
        u32 list = mem_r32(update + 8);
        for (s32 i = 0; i < count; ++i, list += 4) {
            const s32 tile = mem_r16s(list + 2), columns = mem_r16s(image + K_COLUMNS);
            if (!columns) unported(0x800EC9C4u, "zero image tile columns");
            const u32 x = ((u32)(mem_r16s(image + K_IMAGE_RECT) + 4 * (tile % columns)));
            const u32 y = ((u32)(mem_r16s(image + K_IMAGE_RECT + 2) + 8 * (tile / columns)));
            mem_w16(cursor + 8, x); mem_w16(cursor + 10, y);
            mem_w16(cursor + K_UPLOAD_BYTES + 8, x); mem_w16(cursor + K_UPLOAD_BYTES + 10, y + 4);
            const u32 tileData = mem_r32(mem_r32(mem_r32(K_IMAGE) + K_TILES) + 516 + 4 * ((u32)(mem_r16s(list))));
            for (u32 half = 0; half < 2; ++half) {
                mem_w32(cursor, 0x0C000000u | (((cursor << 8) + 0x3400u) >> 8));
                mem_w32(cursor + 4, 0xA0000000u);
                mem_w32(cursor + 12, 0x00040004u);
                mem_w32(cursor + 48, 0x01000000u);
                for (u32 word = 0; word < 8; ++word)
                    mem_w32(cursor + 16 + 4 * word, mem_r32(tileData + half * 32 + 4 * word));
                cursor += K_UPLOAD_BYTES;
            }
        }
        mem_w16(image + 10, mem_r16(image + 10) + 1);
        mem_w32(image + K_SCHEDULE_ENTRY, mem_r32(image + K_SCHEDULE) + 4 + 12 * ((u32)(mem_r16s(image + 10))));
        mem_w32(image, 1 - mem_r32(image));
        if (mem_r16s(image + 10) >= mem_r32s(mem_r32(image + K_SCHEDULE))) {
            link_uploads(ot, first, cursor);
            if (cursor != first) mem_w32(image + K_UPLOAD_CURSOR, cursor);
            return 1;
        }
    }
    link_uploads(ot, first, cursor);
    if (cursor != first) mem_w32(image + K_UPLOAD_CURSOR, cursor);
    return 0;
}

/* 800ECBEC */
u32 o2_image_draw(u32 ot)
{
    
    const u32 image = mem_r32(K_IMAGE);
    u32 result = mem_r32(image + K_QUAD_COUNT);
    for (s32 i = 0; i < mem_r32s(image + K_QUAD_COUNT); ++i) {
        const u32 packet = mem_r32(image + K_QUAD_CURSOR);
        ot_link(ot, packet);
        result = mem_r32(image + K_QUAD_CURSOR) + K_QUAD_BYTES;
        mem_w32(image + K_QUAD_CURSOR, result);
    }
    return result;
}

/* 800ECC70 */
u32 o2_image_frame(u32 ot, u32 progress)
{
    
    GUEST_FRAME(frame, 32);
    const u32 image = mem_r32(K_IMAGE);
    mem_w32(image + K_QUAD_CURSOR, image + 12 + 160 * mem_r32(mem_r32(G_SCENE) + 4));
    o2_image_buffers();
    const u32 done = o2_image_upload_due(ot);
    o2_image_draw(ot);
    const u32 updated = mem_r32(K_IMAGE);
    mem_w32(updated + K_TICK, mem_r32(updated + K_TICK) + 1);
    mem_w32(progress, ((u32)(mem_r16s(updated + 10))));
    const u32 state = mem_r32(K_IMAGE);
    mem_w32(state + K_FRAME_COUNT, mem_r32(state + K_FRAME_COUNT) + 1);
    return done;
}

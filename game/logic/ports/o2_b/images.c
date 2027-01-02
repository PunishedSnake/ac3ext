/*
 * ports/o2_b/images.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/images.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/screen_draw.h"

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

/* 800EC4EC */
void o2_image_layout(u32 imageRect, u32 uvRects, u32 paletteRect, u32 screenRects, s32 count)
{
    
    GUEST_FRAME(frame, 0x20);
    const u32 image = mem_r32(K_IMAGE);
    copy_rect(image + K_PALETTE_RECT, paletteRect);
    copy_rect(image + K_IMAGE_RECT, imageRect);
    count = AC3_MAX(0, AC3_MIN(count, (K_SCREEN_RECTS - K_UV_RECTS) / 8));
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
    (void)image; (void)scene;
    return 0;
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
    const u32 run = gr_pos();
    while (elapsed >= mem_r32s(mem_r32(image + K_SCHEDULE_ENTRY) + 4)) {
        const u32 update = mem_r32(image + K_SCHEDULE_ENTRY);
        const s32 count = mem_r32s(update);
        u32 list = mem_r32(update + 8);
        for (s32 i = 0; i < count; ++i, list += 4) {
            const s32 tile = mem_r16s(list + 2), columns = mem_r16s(image + K_COLUMNS);
            if (!columns) unported(0x800EC9C4u, "zero image tile columns");
            const u32 x = ((u32)(mem_r16s(image + K_IMAGE_RECT) + 4 * (tile % columns)));
            const u32 y = ((u32)(mem_r16s(image + K_IMAGE_RECT + 2) + 8 * (tile / columns)));
            const u32 tileData = mem_r32(mem_r32(mem_r32(K_IMAGE) + K_TILES) + 516 + 4 * ((u32)(mem_r16s(list))));
            uint32_t *to = dr_upload(dr_pt(x, y), dr_pt(4, 8));
            for (u32 word = 0; to && word < 16; ++word) to[word] = mem_r32(tileData + 4 * word);
        }
        mem_w16(image + 10, mem_r16(image + 10) + 1);
        mem_w32(image + K_SCHEDULE_ENTRY, mem_r32(image + K_SCHEDULE) + 4 + 12 * ((u32)(mem_r16s(image + 10))));
        mem_w32(image, 1 - mem_r32(image));
        if (mem_r16s(image + 10) >= mem_r32s(mem_r32(image + K_SCHEDULE))) {
            dr_put(ot, run);
            return 1;
        }
    }
    dr_put(ot, run);
    return 0;
}

/* 800ECBEC */
u32 o2_image_draw(u32 ot)
{
    
    const u32 image = mem_r32(K_IMAGE), palette = image + K_PALETTE_RECT;
    for (s32 i = 0; i < mem_r32s(image + K_QUAD_COUNT); ++i) {
        const u32 at = image + K_SCREEN_RECTS + 8 * (u32)i, uv = image + K_UV_RECTS + 8 * (u32)i, run = gr_pos();
        GsPoly *q = dr_poly(0x2C808080u);
        dr_corners(q, mem_r16(at), mem_r16(at + 2), mem_r16(at) + mem_r16(at + 4), mem_r16(at + 2) + mem_r16(at + 6));
        dr_image(q, mem_r8(uv), mem_r8(uv + 2), mem_r8(uv) + mem_r8(uv + 4), mem_r8(uv + 2) + mem_r8(uv + 6),
                 dr_clut(mem_r16(palette), mem_r16(palette + 2)), 0x9E);
        dr_put(ot, run);
    }
    return 0;
}

/* 800ECC70 */
u32 o2_image_frame(u32 ot, u32 progress)
{
    
    GUEST_FRAME(frame, 32);
    const u32 image = mem_r32(K_IMAGE);
    const u32 done = o2_image_upload_due(ot);
    o2_image_draw(ot);
    const u32 updated = mem_r32(K_IMAGE);
    mem_w32(updated + K_TICK, mem_r32(updated + K_TICK) + 1);
    mem_w32(progress, ((u32)(mem_r16s(updated + 10))));
    const u32 state = mem_r32(K_IMAGE);
    mem_w32(state + K_FRAME_COUNT, mem_r32(state + K_FRAME_COUNT) + 1);
    return done;
}

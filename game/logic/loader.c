/*
 * loader.c - translated from upstream AC3-decomp engine/sim/game/loader.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_LOADER_TABLE (0x800B4674u)

#define K_DISPLAY (0x800BCE48u)

#define K_LOAD_MODE (0x800BCE30u)

#define K_LOAD_ID (0x800BCE34u)

#define K_CLEAR_RECT (0x800BCE38u)

#define K_LOADING (0x800BD0C8u)

#define K_REQ (0x800BCBBCu)

#define K_STRM (0x800BCBACu)

#define K_LOAD_DONE (0x8009B6ACu)

bool is_loader(u32 fn)
{ return fn == 0x8009B6B8u || fn == 0x8009B7CCu; }

u32 scene_loader_fn(void)
{
    const u32 sc = mem_r32(G_SCENE);
    if (mem_r32(sc + 52) == mem_r32(sc + 56)) return 0;
    return mem_r32(K_LOADER_TABLE + 4u * mem_r32(sc + 48));
}

void run_loader(u32 fn)
{
    const u32 sc = mem_r32(G_SCENE);
    if (fn == 0x8009B6B8u) g_ac3.phase_result = overlay_load_begin(mem_r32(sc + 52), mem_r32(sc + 60));
    else g_ac3.phase_result = overlay_load_poll();
}

/* 8002C5E0 */
u32 ld_record_size(u32 id)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 e = mem_r32(kcd_entry(id));
    if (id & 0x800u) return (e & 0x7FFFFu) << ((e >> 24) & 7u);
    return 4 * (e & 0x7FFFFu);
}

/* 8002C8B8 */
u32 ld_request_record(u32 id, u32 dest, u32 cb)
{
    
    GUEST_FRAME(thunk, 0x18);
    return ld_request(id, dest, cb);
}

/* 8002C7AC */
u32 ld_request(u32 id, u32 dest, u32 cb)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 q = mem_r32(K_REQ);
    const u32 n = mem_r32(q + 4);
    mem_w32(q + 0x17C, dest);
    mem_w32(q + 4, n + 1);
    const u32 e = q + 8 + 20 * (n & 0xFu);
    mem_w8(e, 2);
    mem_w16(e + 2, id);
    mem_w32(e + 4, dest);
    mem_w32(e + 16, cb);
    mem_w8(e + 1, 0);
    const u32 end = dest + ((u32)((((s32)(ld_record_size(id))) >> 2) << 2));
    mem_w32(mem_r32(K_REQ) + 0x180, end);
    return end;
}

/* 8002B5FC */
u32 stream_position(void)
{
    
    return mem_r32(mem_r32(K_STRM) + 0x18);
}

/* 8002CA2C */
s32 load_progress(u32 out)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 q = mem_r32(K_REQ);
    const u32 lo = mem_r32(q + 0x17C), hi = mem_r32(q + 0x180);
    const u32 at = stream_position();
    if (out) mem_w32(out, at);
    const u32 total = (hi - lo) >> 2, done = (at - lo) >> 2;
    s32 v = total ? ((s32)((done << 12) / total)) : 0;
    if (v < 0) v = 0;
    if (v >= 4097) v = 4096;
    return v;
}

/* 800363B0 */
u32 vram_copy_packet(u32 ot, u32 p, u32 sx, u32 sy, u32 dx, u32 dy, u32 w, u32 h)
{
    
    mem_w32(p, 0x05000000u);
    mem_w32(p + 4, 0x01000000u);
    mem_w32(p + 12, (sx & 0xFFFFu) | (sy << 16));
    mem_w32(p + 8, 0x80000000u);
    mem_w32(p + 16, (dx & 0xFFFFu) | (dy << 16));
    mem_w32(p + 20, (w & 0xFFFFu) | (h << 16));
    mem_w32(p, (mem_r32(p) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0x00FFFFFFu));
    return p + 24;
}

/* 8009B6B8 */
u32 overlay_load_begin(u32 id, u32 dest)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 d = mem_r32(K_DISPLAY);
    mem_w32(d + 20, 0);
    mem_w32(d, mem_r32(d) | 5u);
    const u32 mode = mem_r32(d + 4);
    if (mode == 0) {
        const u32 sc = mem_r32(G_SCENE);
        const u32 from = mem_r32(sc + 4) ? 256u : 0u, to = mem_r32(sc + 4) ? 0u : 256u;
        mem_w32(FRAME_AT(f, 0x10), 0);
        mem_w32(FRAME_AT(f, 0x14), to);
        mem_w32(FRAME_AT(f, 0x18), 0x140);
        mem_w32(FRAME_AT(f, 0x1C), 0xF0);
        const u32 p = vram_copy_packet(mem_r32(sc + 16), mem_r32(sc + 20), 0, from, 0, to, 0x140, 0xF0);
        mem_w32(mem_r32(G_SCENE) + 20, p);
        mem_w32(K_LOAD_MODE, 1);
    } else {
        mem_w32(K_LOAD_MODE, mode == 1 ? 2u : 0u);
    }
    mem_w32(K_LOAD_ID, id);
    mem_w32(K_LOADING, 1);
    ld_request_record(id, dest, K_LOAD_DONE);
    return 0x4000000u;
}

/* 8009B7CC */
u32 overlay_load_poll(void)
{
    
    GUEST_FRAME(f, 0x18);
    if (cd_current() == mem_r32(K_LOAD_ID)) {
        const s32 q = load_progress(0);
        const u32 mode = mem_r32(K_LOAD_MODE);
        if (mode == 1 || mode == 2) {
            const u32 rect = G_SCRATCH;
            mem_w16(rect + 4, 0x140);
            mem_w16(rect, 0);
            mem_w16(rect + 2, 0);
            mem_w16(rect + 6, mode == 1 ? 0xF0u : 0x1E0u);
            const u32 sc = mem_r32(G_SCENE);
            mem_w32(sc + 20, flash_tile(mem_r32(sc + 12), mem_r32(sc + 20), rect, -q));
        }
    }
    if (mem_r32(K_LOADING)) return 0;
    if (!mem_r32(mem_r32(K_DISPLAY) + 4)) {
        psx_vsync(0);
        psx_clear_image(K_CLEAR_RECT, 0, 0, 0);
    }
    const u32 d = mem_r32(K_DISPLAY);
    mem_w8(d + 16, 0);
    mem_w8(d + 17, 0);
    mem_w8(d + 18, 0);
    mem_w32(d, mem_r32(d) | 8u);
    return 0x2000000u;
}

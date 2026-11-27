/*
 * ports/o2_c/panel_video.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/panel_video.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_PANEL (0x80112E18u)
#define K_MENU (0x80112DC4u)
#define K_SECTOR (0x80112E14u)

#define K_PLAYER (0x800BD044u)
#define K_DISPLAY (0x800BCE48u)

#define K_VLC_BUFFER (0)
#define K_STRIP_BUFFER (1)
#define K_DISPLAY_PAGE (2)
#define K_STRIP_DONE (3)
#define K_FINISHED (4)

#define K_BITS24 (5)
#define K_PAGE_RECTS (0x38)
#define K_UPLOAD_RECT (0x48)
#define K_VLC_TABLE (0x50)

#define K_WIDTH (0x11050)
#define K_HEIGHT (0x11052)
#define K_FRAME_NUMBER (0x11054)
#define K_STRIP_WORDS (0x11056)

#define K_TIMEOUT (0x11068)
#define K_RING_STATE (0x118)

static u32 alignedBytes(u32 bytes)
{ return ((bytes + 3) >> 2) << 2; }

static void updateDisplay(void)
{
    const u32 display = mem_r32(K_DISPLAY);
    mem_w8(display + 0x28, 0);
    mem_w8(display + 0x29, mem_r8(mem_r32(K_PLAYER) + 0x38));
    mem_w16(display + 0x20, mem_r16(display + 8));
    mem_w16(display + 0x22, mem_r16(display + 12));
    mem_w8(display + 0x44, 1);
    for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 offset = ((const u32[]){0x45u, 0x46u, 0x47u})[_i1]; mem_w8(mem_r32(K_DISPLAY) + offset, 0); }
}

/* 800FC600 */
u32 o2_panel_video_setup(u32 descriptor)
{
    
    const u32 panel = mem_r32(K_PANEL);
    for (u32 field = 0; field < 3; ++field)
        mem_w32(panel + 0x11058 + 4 * field, mem_r32(descriptor + 4 + 4 * field));
    for (u32 buffer = 0; buffer < 2; ++buffer)
        mem_w32(panel + 8 + 4 * buffer, mem_r32(descriptor + 16 + 4 * buffer));
    for (u32 buffer = 0; buffer < 10; ++buffer)
        mem_w32(panel + 16 + 4 * buffer, mem_r32(descriptor + 24 + 4 * buffer));
    mem_w8(panel + K_BITS24, mem_r8(descriptor));
    mem_w16(panel + 0x38, mem_r16(descriptor + 64));
    mem_w16(panel + 0x3A, mem_r16(descriptor + 66));
    mem_w16(panel + 0x40, mem_r16(descriptor + 68));
    for (size_t _i2 = 0; _i2 < 4; ++_i2) { const u32 offset = ((const u32[]){0x3Cu, 0x3Eu, 0x44u, 0x46u})[_i2]; mem_w16(panel + offset, 0); }
    mem_w16(panel + 0x42, mem_r16(descriptor + 70));
    mem_w16(panel + K_UPLOAD_RECT, mem_r16(descriptor + 64));
    mem_w16(panel + K_UPLOAD_RECT + 2, mem_r16(descriptor + 66));
    mem_w16(panel + K_UPLOAD_RECT + 4, mem_r32(descriptor) ? 24 : 16);
    mem_w16(panel + K_UPLOAD_RECT + 6, 0);
    for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 offset = ((const u32[]){K_HEIGHT, K_WIDTH, K_STRIP_WORDS})[_i3]; mem_w16(panel + offset, 0); }
    for (u32 flag = 0; flag <= K_FINISHED; ++flag) mem_w8(panel + flag, 0);
    mem_w32(panel + 0x11064, 0);
    mem_w32(panel + K_TIMEOUT, 300);
    return panel + 0x10000;
}

/* 800FC764 */
u32 o2_panel_video_open(u32 stream, u32 bits24, u32 base, u32 ringBytes, u32 vlcBytes, u32 stripBytes, u32 x0, u32 y0, u32 x1, u32 y1)
{
    
    GUEST_FRAME(frame, 96);
    mem_w32(K_PANEL, base);
    const u32 descriptor = FRAME_AT(frame, 16);
    u32 cursor = base + 0x1106C;
    const u32 ringSize = alignedBytes(ringBytes), vlcSize = alignedBytes(vlcBytes);
    const u32 stripSize = alignedBytes(stripBytes);
    mem_w32(descriptor, bits24);
    mem_w32(descriptor + 4, stream);
    mem_w32(descriptor + 8, ringSize);
    mem_w32(descriptor + 12, cursor);
    cursor += ringSize;
    for (u32 buffer = 0; buffer < 2; ++buffer) {
        mem_w32(descriptor + 16 + 4 * buffer, cursor);
        cursor += vlcSize;
    }
    for (u32 buffer = 0; buffer < 10; ++buffer) {
        mem_w32(descriptor + 24 + 4 * buffer, cursor);
        cursor += stripSize;
    }
    mem_w16(descriptor + 64, x0); mem_w16(descriptor + 66, y0);
    mem_w16(descriptor + 68, x1); mem_w16(descriptor + 70, y1);
    o2_panel_video_setup(descriptor);
    o2_panel_decoder_init();
    cd_reset(0, 0);
    return cursor;
}

/* 800FCC7C */
u32 o2_panel_vlc_next(u32 panel)
{
    
    GUEST_FRAME(frame, 48);
    const u32 state = mem_r32(mem_r32(K_MENU) + K_RING_STATE);
    if (state == 1) {
        const u32 data = FRAME_AT(frame, 16);
        if (kcd_ring_get(data, K_SECTOR)) return 0;
        mem_w32(mem_r32(K_MENU) + K_RING_STATE, 0);
        const u32 sector = mem_r32(K_SECTOR);
        if (!mem_r16(sector + 6)) mem_w8(panel + K_FINISHED, 1);
        mem_w16(panel + K_FRAME_NUMBER, mem_r16(sector + 6));
        const s32 height = mem_r16s(sector + 10);
        if (mem_r16s(panel + K_HEIGHT) != height) {
            mem_w16(panel + K_HEIGHT, ((u32)(height)));
            const s32 words = wrap_mul(height, mem_r16s(panel + K_UPLOAD_RECT + 4)) >> 1;
            mem_w16(panel + K_STRIP_WORDS, ((u32)(words)));
            for (size_t _i4 = 0; _i4 < 3; ++_i4) { const u32 offset = ((const u32[]){0x4Eu, 0x46u, 0x3Eu})[_i4]; mem_w16(panel + offset, ((u32)(height))); }
        }
        s32 width = mem_r16s(mem_r32(K_SECTOR) + 8);
        if (mem_r16s(panel + K_WIDTH) != width) {
            mem_w16(panel + K_WIDTH, ((u32)(width)));
            if (mem_r8(panel + K_BITS24)) width = (3 * width) >> 1;
            mem_w16(panel + 0x44, ((u32)(width)));
            mem_w16(panel + 0x3C, ((u32)(width)));
        }
        mem_w8(panel + K_VLC_BUFFER, mem_r8(panel + K_VLC_BUFFER) ^ 1u);
        const s32 bufferSize = ((s32)(mem_r32(data)));
        dct_vlc_size(((u32)(bufferSize / 4)) + 1);
        if (dct_vlc2(mem_r32(data), mem_r32(panel + 8 + 4 * mem_r8(panel + K_VLC_BUFFER)), panel + K_VLC_TABLE) == 1)
            return 0;
    } else if (state == 0) {
        if (dct_vlc2(0, 0, panel + K_VLC_TABLE) == 1) return 0;
    } else {
        return 1;
    }
    mem_w32(mem_r32(K_MENU) + K_RING_STATE, 1);
    kcd_ring_free(mem_r32(K_SECTOR));
    return 1;
}

/* 800FC89C */
u32 o2_panel_first_frame(u32 poll)
{
    
    GUEST_FRAME(frame, 40);
    if (poll) {
        if (o2_panel_vlc_next(mem_r32(K_PANEL))) return 1;
        const u32 panel = mem_r32(K_PANEL);
        const u32 remaining = mem_r32(panel + K_TIMEOUT) - 1;
        mem_w32(panel + K_TIMEOUT, remaining);
        if (((s32)(remaining)) < 0) mem_w8(panel + K_FINISHED, 1);
        return 0;
    }
    mem_w32(FRAME_AT(frame, 16), 120);
    do {
        if (o2_panel_vlc_next(mem_r32(K_PANEL))) return 1;
        kcd_pump();
        psx_vsync(0);
        mem_w32(FRAME_AT(frame, 16), mem_r32(FRAME_AT(frame, 16)) - 1);
    } while (mem_r32s(FRAME_AT(frame, 16)) >= 0);
    mem_w8(mem_r32(K_PANEL) + K_FINISHED, 1);
    return 1;
}

/* 800FC970 */
u32 o2_panel_video_decode(u32 poll)
{
    
    GUEST_FRAME(frame, 32);
    if (mem_r8(mem_r32(K_PANEL) + K_FINISHED)) return 1;
    if (o2_panel_vlc_next(mem_r32(K_PANEL))) {
        mem_w8(mem_r32(K_PANEL) + K_STRIP_DONE, 0);
        u32 panel = mem_r32(K_PANEL);
        psx_dec_dct_in(mem_r32(panel + 8 + 4 * mem_r8(panel + K_VLC_BUFFER)), mem_r8(panel + K_BITS24) | 2u);
        panel = mem_r32(K_PANEL);
        psx_dec_dct_out(mem_r32(panel + 16 + 4 * mem_r8(panel + K_STRIP_BUFFER)),
                        ((u32)(mem_r16s(panel + K_STRIP_WORDS))));
        o2_panel_strip_wait(mem_r32(K_PANEL), poll);
        mem_w32(mem_r32(K_PANEL) + K_TIMEOUT, 300);
    } else {
        const u32 panel = mem_r32(K_PANEL);
        if (mem_r32s(panel + K_TIMEOUT) > 0) mem_w32(panel + K_TIMEOUT, mem_r32(panel + K_TIMEOUT) - 1);
        else mem_w8(panel + K_FINISHED, 1);
    }
    return 0;
}

/* 800FCB44 */
u32 o2_panel_strip_done(void)
{
    
    GUEST_FRAME(frame, 24);
    u32 panel = mem_r32(K_PANEL);
    psx_load_image(panel + K_UPLOAD_RECT, mem_r32(panel + 16 + 4 * mem_r8(panel + K_STRIP_BUFFER)));
    panel = mem_r32(K_PANEL);
    const u32 strip = mem_r8(panel + K_STRIP_BUFFER);
    mem_w8(panel + K_STRIP_BUFFER, strip < 9 ? strip + 1 : 0);
    panel = mem_r32(K_PANEL);
    const u32 x = mem_r16(panel + K_UPLOAD_RECT) + mem_r16(panel + K_UPLOAD_RECT + 4);
    mem_w16(panel + K_UPLOAD_RECT, x);
    const u32 pageRect = panel + K_PAGE_RECTS + 8 * mem_r8(panel + K_DISPLAY_PAGE);
    if (((s16)(x)) < mem_r16s(pageRect) + mem_r16s(pageRect + 4))
        return psx_dec_dct_out(mem_r32(panel + 16 + 4 * mem_r8(panel + K_STRIP_BUFFER)),
                               ((u32)(mem_r16s(panel + K_STRIP_WORDS))));
    mem_w8(panel + K_STRIP_DONE, 1);
    panel = mem_r32(K_PANEL);
    mem_w8(panel + K_DISPLAY_PAGE, mem_r8(panel + K_DISPLAY_PAGE) ^ 1u);
    panel = mem_r32(K_PANEL);
    const u32 nextRect = panel + K_PAGE_RECTS + 8 * mem_r8(panel + K_DISPLAY_PAGE);
    mem_w16(panel + K_UPLOAD_RECT, mem_r16(nextRect));
    const u32 y = mem_r16(nextRect + 2);
    mem_w16(panel + K_UPLOAD_RECT + 2, y);
    return y;
}

/* 800FCE40 */
u32 o2_panel_movie_begin(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 scene = mem_r32(G_SCENE);
    mem_w32(scene, mem_r32(scene) | 0x10000000u);
    mem_w32(mem_r32(K_DISPLAY) + 20, 0);
    mem_w32(K_PLAYER, mem_alloc(68));
    mem_w32(mem_r32(K_PLAYER) + 4, mem_alloc(1024));
    mem_w32(mem_r32(K_PLAYER) + 8, mem_alloc(1024));
    const u32 player = mem_r32(K_PLAYER);
    mem_w32(player, 0);
    mem_w16(player + 0x24, 832); mem_w16(player + 0x26, 256);
    mem_w16(player + 0x28, 832); mem_w16(player + 0x2A, 384);
    mem_w16(player + 0x2C, 192); mem_w16(player + 0x2E, 128);
    mem_w16(player + 0x30, 0); mem_w16(player + 0x32, 0);
    const u32 stream = mem_r32(mem_r32(K_MENU) + 0x12C);
    if (stream) mem_w32(player + 0x34, stream);
    mem_w32(player + 0x38, 0); mem_w32(player + 0x3C, 0); mem_w32(player + 0x40, 120);
    const u32 rect = FRAME_AT(frame, 16);
    mem_w16(rect, 832); mem_w16(rect + 2, 256);
    mem_w16(rect + 4, 192); mem_w16(rect + 6, 128);
    psx_clear_image(rect, 0, 0, 0);
    mem_w16(rect, 832); mem_w16(rect + 2, 384);
    psx_clear_image(rect, 0, 0, 0);
    mem_w32(mem_r32(K_MENU) + 0x114, 0x8000);
    mem_w32(mem_r32(K_MENU) + K_RING_STATE, 1);
    return 1;
}

/* 800FCF80 */
u32 o2_panel_movie_end(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 scene = mem_r32(G_SCENE);
    mem_w32(scene, mem_r32(scene) & ~0x10000000u);
    const u32 rect = FRAME_AT(frame, 16);
    mem_w16(rect, 832); mem_w16(rect + 2, 256);
    mem_w16(rect + 4, 192); mem_w16(rect + 6, 128);
    psx_clear_image(rect, 0, 0, 0);
    mem_w16(rect, 832); mem_w16(rect + 2, 384);
    psx_clear_image(rect, 0, 0, 0);
    const u32 panel = mem_r32(K_PANEL);
    mem_w32(mem_r32(K_MENU) + 0x128, 1);
    return heap_set(panel);
}

/* 800FD028 */
u32 o2_panel_movie_tick(u32 skipButtons)
{
    
    GUEST_FRAME(frame, 64);
    const u32 player = mem_r32(K_PLAYER);
    switch (mem_r32(player)) {
    case 0: {
        const u32 base = mem_peek(0);
        const u32 current = mem_r32(K_PLAYER);
        const u32 stripBytes = mem_r32(current + 0x38) ? 0x1800 : 0x1000;
        const u32 x0 = ((u32)(mem_r16s(current + 0x24) + mem_r16s(current + 0x30)));
        const u32 y0 = ((u32)(mem_r16s(current + 0x26) + mem_r16s(current + 0x32)));
        const u32 x1 = ((u32)(mem_r16s(current + 0x28) + mem_r16s(current + 0x30)));
        const u32 y1 = ((u32)(mem_r16s(current + 0x2A) + mem_r16s(current + 0x32)));
        mem_w32(FRAME_AT(frame, 16), 0xC404); mem_w32(FRAME_AT(frame, 20), stripBytes);
        mem_w32(FRAME_AT(frame, 24), x0); mem_w32(FRAME_AT(frame, 28), y0);
        mem_w32(FRAME_AT(frame, 32), x1); mem_w32(FRAME_AT(frame, 36), y1);
        o2_panel_video_open(mem_r32(current + 0x34), mem_r32(current + 0x38), base, 0x12300, 0xC404, stripBytes, x0, y0, x1, y1);
        o2_panel_video_request();
        mem_w32(mem_r32(K_PLAYER), 1);
        return 0;
    }
    case 1:
        if (!mem_r32(mem_r32(G_SCENE) + 4) && o2_panel_first_frame(1)) {
            mem_w32(mem_r32(K_PLAYER), 2);
            gmv_first_page();
            updateDisplay();
        }
        if (mem_r8(mem_r32(K_PANEL) + K_FINISHED) == 1) {
            gmv_close();
            mem_w32(mem_r32(K_PLAYER), 3);
        }
        return 0;
    case 2: {
        if (mem_r32(mem_r32(G_SCENE) + 0x12C) & skipButtons)
            mem_w8(mem_r32(K_PANEL) + K_FINISHED, 1);
        if (mem_r8(mem_r32(K_PANEL) + K_FINISHED) == 1) {
            gmv_close();
            mem_w32(mem_r32(K_PLAYER), 3);
        }
        const u32 panel = mem_r32(K_PANEL);
        if (!mem_r32(panel + 0x11064)) {
            if (o2_panel_video_decode(1)) mem_w32(mem_r32(K_PANEL) + 0x11064, 1);
        } else if (mem_r8(panel + K_STRIP_DONE) == 1) {
            o2_panel_strip_wait(panel, 0);
            gmv_close();
            const u32 page = gmv_first_page();
            const u32 current = mem_r32(K_PLAYER), rect = FRAME_AT(frame, 40);
            mem_w16(rect, mem_r16(current + 0x24 + 4 * page));
            mem_w16(rect + 2, mem_r16(current + 0x26 + 4 * page));
            mem_w16(rect + 6, mem_r16(current + 0x2E));
            const s32 width = mem_r16s(current + 0x2C);
            mem_w16(rect + 4, mem_r32(current + 0x38) ? ((u32)((3 * width) >> 1))
                                                               : mem_r16(current + 0x2C));
            psx_clear_image(rect, 0, 0, 0);
            mem_w32(mem_r32(K_PLAYER), 3);
            return 0;
        }
        gmv_first_page();
        updateDisplay();
        return 0;
    }
    case 3: mem_w32(mem_r32(K_PLAYER), 4); return 0;
    case 4: return 1;
    default: return 0;
    }
}

/* 800FD408 */
u32 o2_panel_movie_dispatch(u32 skipButtons)
{
    
    GUEST_FRAME(frame, 32);
    switch (mem_r32(mem_r32(K_MENU) + 0x114)) {
    case 0x4000: o2_panel_movie_begin(); return 0;
    case 0x10000: o2_panel_movie_end(); return 1;
    default:
        if (o2_panel_movie_tick(skipButtons)) mem_w32(mem_r32(K_MENU) + 0x114, 0x10000);
        return 0;
    }
}

/* 800FD48C */
u32 o2_panel_movie_quad(u32 packet, u32 ot, u32 bounds, u32 texture)
{
    
    const u32 kVertexStride = 8, kTagWords = 9, kTexturePage = 0x11D;
    mem_w8(packet + 3, kTagWords);
    mem_w8(packet + 7, 0x2C);
    for (u32 channel = 0; channel < 3; ++channel) mem_w8(packet + 4 + channel, 128);
    for (u32 vertex = 0; vertex < 4; ++vertex) {
        const u32 xy = packet + 8 + kVertexStride * vertex;
        mem_w16(xy, mem_r16(bounds) + ((vertex & 1u) ? mem_r16(bounds + 4) : 0u));
        mem_w16(xy + 2, mem_r16(bounds + 2) + ((vertex & 2u) ? mem_r16(bounds + 6) : 0u));
    }
    for (u32 vertex = 0; vertex < 4; ++vertex) {
        const u32 uv = packet + 12 + kVertexStride * vertex;
        mem_w8(uv, mem_r8(texture) + ((vertex & 1u) ? mem_r8(texture + 4) : 0u));
        const u32 page = mem_r8(mem_r32(K_PANEL) + K_DISPLAY_PAGE);
        const u32 v = mem_r8(texture + 2) + ((1u - page) << 7)
                      + ((vertex & 2u) ? mem_r8(texture + 6) : 0u);
        if (vertex == 3) mem_w16(packet + 0x16, kTexturePage);
        mem_w8(uv + 1, v);
    }
    mem_w32(packet, (mem_r32(packet) & 0xFF000000u) | (mem_r32(ot) & 0xFFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (packet & 0xFFFFFFu));
    return packet + 40;
}

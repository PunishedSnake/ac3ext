/*
 * ports/exe_b/hud_panels.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_b/hud_panels.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_WARN_BLOCKS (0x800BCFC4u)

#define K_WARN_PRIMS (0x800BCFC8u)

#define K_HOLD (0x800BCFD4u)

#define K_HUD_COLOR (0x800C6D68u)

#define K_PANEL (0x800C7170u)

#define K_MESSAGES (0x800BCFECu)

#define K_PROMPT (0x800BCFD8u)

#define K_MESSAGE_PRIMS (0x800BCFE8u)

/* 800414A4 */
u32 hud_warn_begin(void)
{
    
    const u32 blocks = mem_r32(K_WARN_BLOCKS);
    const u32 buffer = mem_r32(mem_r32(G_SCENE) + 4);
    mem_w32(blocks + 12, 0);
    mem_w32(blocks + 8, 0);
    const u32 block = mem_r32(blocks + 4 * buffer);
    mem_w32(K_WARN_PRIMS, block);
    return block;
}

/* 800414D8 */
void hud_warn_link(void)
{
    
    const u32 b = mem_r32(K_WARN_PRIMS);
    const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
    ot_link(ot, b);
    if (!mem_r8(K_HOLD)) return;
    for (size_t _i1 = 0; _i1 < 6; ++_i1) { const u32 off = ((const u32[]){20u, 40u, 72u, 88u, 56u, 96u})[_i1]; ot_link(ot, b + off); }
}

/* 80041794 */
void radio_hold_draw(s32 slide)
{
    
    const u32 b = mem_r32(K_WARN_PRIMS);
    mem_w8(b + 4, mem_r8(K_HUD_COLOR + 3));
    mem_w8(b + 5, mem_r8(K_HUD_COLOR + 4));
    mem_w16(b + 8, ((u32)(271 - slide)));
    mem_w16(b + 10, 14);
    mem_w8(b + 6, mem_r8(K_HUD_COLOR + 5));
    mem_w8(b + 12, slide ? 120u : 0xAAu);
    const u32 cap = mem_r32(K_WARN_PRIMS) + 20;
    mem_w8(cap + 4, mem_r8(K_HUD_COLOR + 3));
    mem_w8(cap + 5, mem_r8(K_HUD_COLOR + 4));
    mem_w16(cap + 8, ((u32)(320 - slide)));
    mem_w16(cap + 10, 14);
    mem_w8(cap + 6, mem_r8(K_HUD_COLOR + 5));
    const s32 width = slide >= 15 ? slide - 14 : 0;
    const u32 top = mem_r32(K_WARN_PRIMS) + 40;
    mem_w16(top + 8, ((u32)(334 - slide)));
    mem_w16(top + 10, 14);
    mem_w16(top + 12, ((u32)(width)));
    mem_w16(top + 14, 3);
    mem_w8(top + 4, mem_r8(K_HUD_COLOR));
    mem_w8(top + 5, mem_r8(K_HUD_COLOR + 1));
    mem_w8(top + 6, mem_r8(K_HUD_COLOR + 2));
    const u32 body = mem_r32(K_WARN_PRIMS) + 56;
    mem_w8(body + 4, 0);
    mem_w8(body + 5, 0);
    mem_w8(body + 6, 0);
    const u32 b2 = mem_r32(K_WARN_PRIMS);
    mem_w16(body + 8, ((u32)(329 - slide)));
    mem_w16(body + 10, 17);
    mem_w16(body + 12, ((u32)(width + 5)));
    mem_w16(body + 14, 34);
    mem_w16(b2 + 80, ((u32)(334 - slide)));
    mem_w16(b2 + 82, 51);
    mem_w16(b2 + 84, ((u32)(width)));
    mem_w16(b2 + 86, 3);
    mem_w8(b2 + 76, mem_r8(K_HUD_COLOR));
    mem_w8(b2 + 77, mem_r8(K_HUD_COLOR + 1));
    mem_w8(b2 + 78, mem_r8(K_HUD_COLOR + 2));
}

/* 80041ADC */
void subtitle_panel_draw(void)
{
    
    if (!mem_r8(K_PANEL + 2)) return;
    s32 inner_w = ((s32)(mem_r8(K_PANEL + 6))) - 11;
    s32 inner_h = ((s32)(mem_r8(K_PANEL + 7))) - 5;
    const s32 x = ((s32)(mem_r16(K_PANEL + 8))) + (43 - ((s32)(mem_r8(K_PANEL + 6)))) / 2;
    const s32 tx = x + 6;
    const s32 y = ((s32)(mem_r16(K_PANEL + 10))) + (41 - ((s32)(mem_r8(K_PANEL + 7)))) / 2;
    const s32 ty = y + 3;
    if (inner_w <= 0) inner_w = 1;
    if (inner_h <= 0) inner_h = 1;
    const u32 frame = mem_r32(K_WARN_PRIMS) + 528;
    mem_w8(frame + 4, mem_r8(K_HUD_COLOR + 3));
    mem_w8(frame + 5, mem_r8(K_HUD_COLOR + 4));
    mem_w16(frame + 8, ((u32)(x)));
    mem_w16(frame + 10, ((u32)(y)));
    mem_w8(frame + 6, mem_r8(K_HUD_COLOR + 5));
    mem_w16(frame + 18, ((u32)(y)));
    mem_w16(frame + 24, ((u32)(x)));
    mem_w16(frame + 16, ((u32)(x)) + mem_r8(K_PANEL + 6));
    mem_w16(frame + 26, ((u32)(y)) + mem_r8(K_PANEL + 7));
    mem_w16(frame + 32, ((u32)(x)) + mem_r8(K_PANEL + 6));
    const s32 tx1 = inner_w + x + 5;
    mem_w16(frame + 34, ((u32)(y)) + mem_r8(K_PANEL + 7));
    const u32 text = mem_r32(K_WARN_PRIMS) + 488;
    const s32 ty1 = inner_h + y + 2;
    const u32 line = mem_r8(K_PANEL + 3);
    mem_w16(text + 8, ((u32)(tx)));
    mem_w16(text + 10, ((u32)(ty)));
    mem_w16(text + 16, ((u32)(tx1)));
    mem_w16(text + 18, ((u32)(ty)));
    mem_w16(text + 24, ((u32)(tx)));
    mem_w16(text + 26, ((u32)(ty1)));
    mem_w16(text + 32, ((u32)(tx1)));
    mem_w16(text + 34, ((u32)(ty1)));
    mem_w16(text + 14, (line << 6) + 12822u);
    const u32 u = 32u * (mem_r8(K_PANEL + 3) & 7u);
    const u32 v = 36u * (mem_r8(K_PANEL + 3) >> 3);
    mem_w8(text + 12, u);
    mem_w8(text + 13, v + 0x80u);
    mem_w8(text + 20, u + 31u);
    mem_w8(text + 21, v + 0x80u);
    mem_w8(text + 28, u);
    mem_w8(text + 29, v - 93u);
    mem_w8(text + 36, u + 31u);
    mem_w8(text + 37, v - 93u);
    s16 body_w = ((s16)(inner_w - 2));
    if (body_w <= 0) body_w = 1;
    s16 body_h = ((s16)(inner_h - 3));
    if (body_h <= 0) body_h = 1;
    const s32 bx = x + 7;
    const u32 b = mem_r32(K_WARN_PRIMS);
    const u32 w = mem_r32(G_WORLD);
    const u32 body = b + 568;
    mem_w16(b + 576, ((u32)(bx)));
    mem_w16(body + 10, ((u32)(y + 4)));
    mem_w16(body + 12, ((u32)(body_w)));
    mem_w16(body + 14, ((u32)(body_h)));
    mem_w16(b + 592, ((u32)(bx)));
    const s32 scan1 = wrap_div(((s32)(4u * mem_r32(w + 12))), body_h).hi;
    mem_w16(b + 596, ((u32)(body_w)));
    mem_w16(b + 598, 1);
    mem_w16(b + 594, ((u32)(ty + scan1)));
    mem_w16(b + 608, ((u32)(bx)));
    const s32 scan2 = wrap_div(((s32)(5u * mem_r32(w + 12))), body_h).hi;
    mem_w16(b + 614, 1);
    mem_w16(b + 612, ((u32)(body_w)));
    mem_w16(b + 610, ((u32)(ty + scan2)));
    const u32 ot = mem_r32(w + 16);
    for (size_t _i2 = 0; _i2 < 7; ++_i2) { const u32 off = ((const u32[]){528u, 488u, 584u, 600u, 616u, 568u, 624u})[_i2]; ot_link(ot, b + off); }
}

/* 8004C824 */
u32 messages_begin(void)
{
    
    const u32 ms = mem_r32(K_MESSAGES);
    const u32 buffer = mem_r32(mem_r32(G_SCENE) + 4);
    mem_w32(ms + 268, 0);
    mem_w32(ms + 264, 0);
    const u32 block = mem_r32(ms + 4 * buffer);
    mem_w32(K_MESSAGE_PRIMS, block);
    return block;
}

/* 8004C86C */
void messages_link(void)
{
    
    const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
    const u32 block = mem_r32(K_MESSAGE_PRIMS);
    for (s32 i = 0; i < mem_r32s(mem_r32(K_MESSAGES) + 264); ++i) ot_link(ot, block + 640 + 40 * ((u32)(i)));
    for (s32 i = 0; i < mem_r32s(mem_r32(K_MESSAGES) + 268); ++i) ot_link(ot, block + 20 * ((u32)(i)));
    ot_link(ot, mem_r32(K_MESSAGE_PRIMS) + 1920);
}

/* 8004C858 */
u32 message_shown(void)
{
    
    return mem_r32(mem_r32(K_MESSAGES) + 284);
}

/* 800428F8 */
u32 prompt_blink(void)
{
    
    GUEST_FRAME(f, 24);
    return alert_blink(K_PROMPT);
}

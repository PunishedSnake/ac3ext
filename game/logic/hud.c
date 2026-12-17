/*
 * hud.c - translated from upstream AC3-decomp engine/sim/game/hud.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_BLIPS (0x800C67A0u)

#define K_MARKS (0x800C6A60u)

#define K_MISSILE_MARKS (0x800C68E0u)

#define K_ALERTS (0x800C6ECCu)

#define K_HUD_TIMER (0x800C6D60u)

#define K_HUD_BLINK (0x800C6D66u)

#define K_HUD_COLOR (0x800C6D68u)

#define K_LOCK_BLOCKED (0x800C6D70u)

#define K_LOCKED_ON (0x800C6D72u)

#define K_RADAR_RANGE (0x800C6D7Cu)

#define K_LOCK (0x800BCEC8u)

#define K_LOCK_BOX (0x800BCECCu)

#define K_HOLD (0x800BCFD4u)

#define K_HOLD_COUNTER (0x800BCFD0u)

#define K_WARN_HOLD (0x800BCFC0u)

#define K_PANEL (0x800C7170u)

#define K_WARNING (0x800C7180u)

#define K_MESSAGES (0x800BCFECu)

#define K_MESSAGE_PRIMS (0x800BCFE8u)

#define K_FACE (0x800BCE88u)

#define K_FACE_WORD (0x800BCE90u)

#define K_CD_RING (0x800BCBBCu)

#define K_PLAYER_WEAPONS (0x800BD098u)

#define K_GUIDANCE (0x800BD0A0u)

#define K_RADAR_CENTER (0x1F800100u)

#define K_SIN_TABLE (0x800104ACu)

static u32 world_of(void)
{ return mem_r32(G_WORLD); }

static u32 scene_of(void)
{ return mem_r32(G_SCENE); }

static bool paused(void)
{ return (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) != 0; }

static u32 flags_of(u32 k)
{ return G_SLOT_FLAGS + 4 * k; }

static u32 rel_of(u32 k)
{ return mem_r32(G_RELATION + 4 * k); }

/* 8003B758 */
s32 blip_size(s32 z)
{
    
    if (z >= 4097) return 2;
    const s32 d = 4096 - z;
    s32 v = (3 * ((d * d) >> 12)) >> 9;
    if (v < 2) return 2;
    return v < 25 ? v : 24;
}

/* 8003B34C */
void hud_blips(void)
{
    
    GUEST_FRAME(f, 0x68);
    const u32 mat = FRAME_AT(f, 0x10), v = FRAME_AT(f, 0x30), p = FRAME_AT(f, 0x38), flag = FRAME_AT(f, 0x3C);
    const u32 w = world_of();
    set_rot_matrix(w + 76);
    mem_w32(mat + 20, 0);
    mem_w32(mat + 24, 0);
    mem_w32(mat + 28, 0);
    set_trans_matrix(mat);
    for (u32 k = 2; k < 64; ++k) {
        const u32 e = slot(k);
        const u32 rel = rel_of(k);
        const u32 blip = mem_r32(K_BLIPS + 4 * k);
        if (!(mem_r32(e) & 0x4000u) || !rel || !blip) continue;
        mem_w32(rel + 32, 0);
        const u32 cam = mem_r32(world_of() + 40);
        const s32 dx = (mem_r32s(e + 8) - mem_r32s(cam + 4)) >> 12;
        if (((u32)(dx + 0x8000)) > 0xFFFFu) continue;
        mem_w16(v, ((u32)(dx)));
        const s32 dy = (mem_r32s(e + 12) - mem_r32s(cam + 8)) >> 12;
        if (((u32)(dy + 0x8000)) > 0xFFFFu) continue;
        mem_w16(v + 2, ((u32)(dy)));
        const s32 dz = (mem_r32s(e + 16) - mem_r32s(cam + 12)) >> 12;
        if (((u32)(dz + 0x8000)) > 0xFFFFu) continue;
        mem_w16(v + 4, ((u32)(dz)));
        mem_w32(rel + 32, mem_r32(rel + 32) | 0x10000u);
        const s32 z = rot_trans_pers(v, blip + 8, p, flag);
        mem_w16(blip + 6, ((u32)(blip_size(z))));
        if (mem_r32s(flag) >= 0) {
            const u32 fl = mem_r32(rel + 32) | 0x40000u;
            mem_w32(rel + 32, fl);
            u32 left = 0, across = 0x141u;
            if (gte_widescreen_on) {      /* the wider 3D view: 160 / (3/4) each side */
                left = (u32)(160 - 213);
                across = 2 * 213 + 1;
            }
            if (((u32)(mem_r16(blip + 8) - left)) % 0x10000u < across &&
                ((u32)(mem_r16s(blip + 10))) <= 0xF0u)
                mem_w32(rel + 32, fl | 0x20000u);
        }
    }
    for (u32 k = 2; k < 64; ++k) {
        const u32 rel = rel_of(k);
        const u32 fl = flags_of(k);
        if (!(mem_r32(slot(k)) & 0x4000u)) continue;
        if (!(mem_r32(rel + 32) & 0x20000u) || !(mem_r32(world_of() + 4) & 4u)) {
            mem_w32(rel + 36, 0);
            continue;
        }
        if (!paused()) mem_w32(rel + 36, mem_r32(rel + 36) + 1);
        const s32 due = mem_r16(scene_of() + 908) == 6 ? 0 : 90;
        const bool ground = k >= 32;
    u32 script(u32 air_off, u32 ground_off) {
            return ground ? mem_r32(mem_r32(G_GROUND_RECORDS) + 40 * (k - 32) + ground_off)
                          : mem_r32(mem_r32(G_SLOT_RECORDS) + 64 * k + air_off);
        }
        if (!(mem_r32(fl) & 0x1000000u) && mem_r32s(rel + 36) >= due) {
            mem_w32(fl, mem_r32(fl) | 0x1000000u);
            { const u32 s = script(56, 32); if (s) msn_vm_exec(s); }
        }
        if (mem_r32s(world_of() + 8) > 0 && !(mem_r32(fl) & 0x2000000u) && mem_r32s(rel + 36) >= due) {
            mem_w32(fl, mem_r32(fl) | 0x2000000u);
            { const u32 s = script(60, 36); if (s) msn_vm_exec(s); }
        }
    }
}

/* 800409D4 */
u32 lock_start(u32 k)
{
    
    if (mem_r8(K_LOCK)) return 0;
    mem_w8(K_LOCK, 1);
    mem_w32(K_LOCK_BOX, 0x007800A0u);
    mem_w8(K_LOCK + 1, k);
    mem_w16(K_LOCK + 2, 2);
    return 1;
}

/* 80040A18 */
u32 lock_clear(void)
{
    
    mem_w8(K_LOCK, 0);
    return 255;
}

/* 8003F2CC */
void hud_lock_targets(void)
{
    
    GUEST_FRAME(f, 40);
    mem_w8(K_LOCKED_ON, 0xFF);
    for (u32 k = 2; k < 64; ++k) {
        const u32 blip = mem_r32(K_BLIPS + 4 * k);
        const u32 rel = rel_of(k);
        if (!blip) continue;
        mem_w8(blip, 0);
        if (!rel) continue;
        const u32 fl = mem_r32(flags_of(k));
        if (!(mem_r32(slot(k)) & 0x4000u) || !(fl & 0x1000u) || !mem_r8(blip + 2) || !(mem_r32(rel + 32) & 0x20000u) ||
            !(mem_r32(rel) & 1u))
            continue;
        mem_w8(blip, 1);
        if (mem_r8(G_CURRENT_TARGET) == k) {
            mem_w8(blip, 2);
            if (!(mem_r8(slot(k)) & 0x40u) && (mem_r32(rel) & 8u) && (mem_r32(flags_of(k)) & 0x4000u) &&
                !(mem_r8(mem_r32(G_MISSION)) & 4u) && !mem_r8(K_LOCK_BLOCKED)) {
                if (mem_r8(blip + 1) && mem_r8(K_LOCK + 1) == k) {
                    if (mem_r8(K_LOCK) == 2) {
                        mem_w8(blip, 3);
                        mem_w8(K_LOCKED_ON, k);
                    } else if (!mem_r8(K_LOCK)) {
                        mem_w8(blip + 1, 0);
                    }
                } else {
                    mem_w8(blip + 1, lock_start(k));
                }
            }
        } else if (mem_r8(blip + 1) && mem_r8(K_LOCK + 1) == k) {
            mem_w8(blip + 1, lock_clear());
        }
    }
}

/* 80040A24 */
void lock_box_update(void)
{
    
    GUEST_FRAME(f, 32);
    const u32 k = mem_r8(K_LOCK + 1);
    const u32 blip = mem_r32(K_BLIPS + 4 * k);
    if (!blip || !mem_r8(K_LOCK)) return;
    if (!mem_r8(blip)) {
        lock_clear();
        return;
    }
    if (!(mem_r32(flags_of(k)) & 1u)) {
        mem_w8(K_LOCK, 0);
        return;
    }
    const u32 rel = rel_of(k);
    if (!rel) return;
    if (!(mem_r32(rel) & 8u)) {
        mem_w8(K_LOCK, 0);
        return;
    }
    if (mem_r8(K_LOCK) == 1 && !(mem_r32(world_of() + 12) & 7u)) voice_for_repeat(45);
    if (mem_r8(K_LOCK) == 2) {
        if (!(mem_r32(world_of() + 12) & 7u)) voice_for_repeat(50);
        if (mem_r8(K_LOCK) == 2) {
            mem_w32(K_LOCK_BOX, mem_r32(blip + 8));
            mem_w16(K_LOCK + 2, mem_r16(blip + 6));
            return;
        }
    }
    void arrived(s32 dy) {
        if (mem_r8(K_LOCK) != 2) {
            const s32 mission = mem_r16s(scene_of() + 908);
            if ((mission == 4 || mission == 8 || mission == 15 || mission == 30) && (mem_r32(slot(mem_r8(K_LOCK + 1))) & 0x100u))
                message_show(14);
        }
        const u32 t = mem_r8(K_LOCK + 1);
        if (mem_r32(flags_of(t)) & 0x800000u)
            radio_call(8, 0, mem_r8(mem_r32(mem_r32(G_SLOT_RECORDS) + (t << 6) + 16) + 3), 0);
        (void)dy;
        mem_w8(K_LOCK, 2);
    }
    const s32 dy = mem_r16s(blip + 10) - mem_r16s(K_LOCK_BOX + 2);
    const s32 dx = mem_r16s(blip + 8) - mem_r16s(K_LOCK_BOX);
    const s32 ds = mem_r16s(blip + 6) - mem_r16s(K_LOCK + 2);
    if (mem_r16s(blip + 8) == mem_r16s(K_LOCK_BOX) && !dy && !ds) {
        arrived(dy);
        return;
    }
    const s32 step = mem_r16s(K_LOCK + 2);
    u32 x;
    if (step >= dx) x = dx >= -step ? mem_r16(blip + 8) : mem_r16(K_LOCK_BOX) - mem_r16(K_LOCK + 2);
    else x = mem_r16(K_LOCK_BOX) + mem_r16(K_LOCK + 2);
    mem_w16(K_LOCK_BOX, x);
    u32 y;
    if (step >= dy) y = dy >= -step ? mem_r16(K_LOCK_BOX + 2) + ((u32)(dy)) : mem_r16(K_LOCK_BOX + 2) - mem_r16(K_LOCK + 2);
    else y = mem_r16(K_LOCK_BOX + 2) + mem_r16(K_LOCK + 2);
    mem_w16(K_LOCK_BOX + 2, y);
    u32 s;
    if (ds < 5) s = ds >= -4 ? mem_r16(K_LOCK + 2) + ((u32)(ds)) : mem_r16(K_LOCK + 2) - 4u;
    else s = mem_r16(K_LOCK + 2) + 4u;
    mem_w16(K_LOCK + 2, s);
    const s32 dy2 = mem_r16s(blip + 10) - mem_r16s(K_LOCK_BOX + 2);
    if (mem_r16s(blip + 8) == mem_r16s(K_LOCK_BOX) && !dy2 && mem_r16s(blip + 6) == ((s16)(s))) arrived(dy2);
}

/* 8003EF40 */
void hud_lock(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 a = mem_r8(scene_of() + 938);
    bool blocked = a - 5u < 2u || a == 9;
    if (!blocked && target_is_lockable()) {
        const u32 b = mem_r8(scene_of() + 939);
        blocked = b - 5u < 2u || b == 9;
    }
    mem_w8(K_LOCK_BLOCKED, blocked);
    hud_lock_targets();
    lock_box_update();
}

/* 80041698 */
void radio_hold_update(void)
{
    
    GUEST_FRAME(f, 24);
    if (paused()) return;
    const u32 st = mem_r8(K_HOLD);
    if (st == 1) {
        if (!mem_r16(K_HOLD + 2)) sound_play(62);
        mem_w16(K_HOLD + 2, mem_r16(K_HOLD + 2) + 16u);
        if (mem_r16s(K_HOLD + 2) >= 200) {
            mem_w8(K_HOLD, 2);
            mem_w16(K_HOLD + 2, 200);
            mem_w32(K_HOLD_COUNTER, 0);
        }
    } else if (st == 3) {
        if (mem_r16(K_HOLD + 2) == 200) sound_play(54);
        mem_w16(K_HOLD + 2, mem_r16(K_HOLD + 2) - 32u);
        if (mem_r16s(K_HOLD + 2) <= 0) {
            mem_w16(K_HOLD + 2, 0);
            mem_w8(K_HOLD, 0);
        }
    }
}

/* 800419C0 */
void hud_panel_update(void)
{
    
    if (paused()) return;
    const u32 st = mem_r8(K_PANEL + 2);
    if (st == 1) {
        switch (mem_r16(K_PANEL)) {
        case 0: mem_w8(K_PANEL + 6, 43); mem_w8(K_PANEL + 7, 6); break;
        case 1: mem_w8(K_PANEL + 6, 12); mem_w8(K_PANEL + 7, 41); break;
        case 2: mem_w8(K_PANEL + 6, 21); mem_w8(K_PANEL + 7, 20); break;
        case 3:
            mem_w8(K_PANEL + 6, 43);
            mem_w8(K_PANEL + 7, 41);
            mem_w8(K_PANEL + 2, 2);
            break;
        default: break;
        }
        mem_w16(K_PANEL, mem_r16(K_PANEL) + 1u);
        return;
    }
    if (st == 3) {
        mem_w8(K_PANEL + 6, 43);
        const u32 hgt = mem_r8(K_PANEL + 7) >> 2;
        mem_w8(K_PANEL + 7, hgt);
        if (!hgt) mem_w8(K_PANEL + 2, 0);
    }
}

/* 8003A2B8 */
void hud_update(void)
{
    
    GUEST_FRAME(f, 24);
    hud_blips();
    hud_lock();
    radio_hold_update();
    hud_panel_update();
    if (mem_r32(world_of()) & 1u) warning_reset();
    const u32 ms = mem_r32(G_MISSION);
    if (mem_r8(ms + 48) != 1 || radio_busy()) return;
    const u32 ms1 = mem_r32(G_MISSION);
    const u32 kind = mem_r8(ms1 + 49);
    if (kind == 1 || kind == 2) {
        const s32 end = mem_r16s(ms1 + 50), now = mem_r16s(ms1 + 26);
        const s32 level = kind == 1 ? wrap_div(1365 * (end - now), end).lo : wrap_div(now << 12, end).lo;
        const u32 w = world_of();
        const u32 p = fade_overlay(mem_r32(w + 16), mem_r32(w + 20), level);
        mem_w32(world_of() + 20, p);
    }
    const u32 ms2 = mem_r32(G_MISSION);
    const s32 end = mem_r16s(ms2 + 50);
    const s16 t = ((s16)(mem_r16(ms2 + 26) + 1u));
    mem_w16(ms2 + 26, ((u32)(t)));
    if (!(t < end)) mem_w8(ms2 + 48, 0);
}

/* 8003A12C */
void hud_colors(u32 hud)
{
    
    if (mem_r32(hud) & 7u) mem_w16(K_HUD_BLINK, 15);
    if (mem_r32(K_ALERTS) & 2u) {
        mem_w8(K_HUD_COLOR + 7, 1);
    } else if (mem_r16s(K_HUD_BLINK) <= 0) {
        mem_w8(K_HUD_COLOR + 7, 0);
    } else {
        mem_w8(K_HUD_COLOR + 7, 2);
        mem_w16(K_HUD_BLINK, mem_r16(K_HUD_BLINK) - 1u);
    }
    void alarm(u32 c3, u32 c0) {
        mem_w8(K_HUD_COLOR + 3, c3);
        mem_w8(K_HUD_COLOR + 4, 0);
        mem_w8(K_HUD_COLOR + 5, 0);
        mem_w8(K_HUD_COLOR, c0);
        mem_w8(K_HUD_COLOR + 1, 0);
        mem_w8(K_HUD_COLOR + 2, 0);
        mem_w8(K_HUD_COLOR + 9, 1);
    }
    const u32 mode = mem_r8(K_HUD_COLOR + 7);
    if (mode == 1) {
        alarm(0x83, 255);
        return;
    }
    if (mode == 2 && mem_r32s(K_HUD_TIMER) % 6 < 4) {
        alarm(67, 131);
        return;
    }
    mem_w8(K_HUD_COLOR + 4, 0x83);
    mem_w8(K_HUD_COLOR + 3, 0);
    mem_w8(K_HUD_COLOR + 5, 0);
    mem_w8(K_HUD_COLOR, 0);
    mem_w8(K_HUD_COLOR + 1, 0xFF);
    mem_w8(K_HUD_COLOR + 2, 0);
    mem_w8(K_HUD_COLOR + 9, 0);
}

/* 8003A68C */
void hud_name_tag(void)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 kName = 0x800C7150u, kRivalName = 0x800BCC1Cu, kPointLabel = 0x800BCC24u;
    const u32 color = (((u32)(mem_r8(K_HUD_COLOR + 5) >> 1)) << 16) |
                      (((u32)(mem_r8(K_HUD_COLOR + 4) >> 1)) << 8) | (mem_r8(K_HUD_COLOR + 3) >> 1);
    const u32 digit = FRAME_AT(f, 0x18);
    void line(u32 x, u32 y, u32 str) {
        mem_w32(FRAME_AT(f, 0x10), color);
        mem_w32(FRAME_AT(f, 0x14), str);
        const u32 w = world_of();
        const u32 p = text_line(mem_r32(w + 16), mem_r32(w + 20), x, y, color, str);
        mem_w32(world_of() + 20, p);
    }
    void two_digits(u32 y, u32 value_at) {
        mem_w8(digit, mem_r8(mem_r32(G_MISSION) + value_at) / 10u + 48u);
        line(296, y, digit);
        mem_w8(digit, mem_r8(mem_r32(G_MISSION) + value_at) % 10u + 48u);
        line(304, y, digit);
    }
    if (mem_r16s(scene_of() + 908) == 30) {
        const u32 w = world_of();
        if (!mem_r32(w + 8) && !mem_r32(w + 12)) {
            for (u32 i = 0; i < 16; ++i) {
                u32 c = mem_r8(scene_of() + i + 2376);
                if (c - 97u < 26u) c -= 32;
                mem_w8(kName + i, c);
            }
        }
        if (mem_r16s(scene_of() + 908) == 30 &&
            (!mem_r8(mem_r32(G_MISSION) + 61) || (mem_r32(world_of() + 4) & 2u))) {
            line(222, 80, kName);
            mem_w8(digit + 1, 0);
            two_digits(80, 46);
            line(222, 88, kRivalName);
            two_digits(88, 45);
        }
    }
    if (mem_r16s(scene_of() + 908) != 3) return;
    const u32 st = mem_r8(mem_r32(G_MISSION) + 61);
    if (st && st != 3 && !(mem_r32(world_of() + 4) & 2u)) return;
    mem_w8(digit + 1, 0);
    line(272, 80, kPointLabel);
    u32 x = 304;
    for (s32 v = mem_r32s(mem_r32(G_MISSION) + 4); v;) {
        const s32 q = v / 10;
        mem_w8(digit, ((u32)(v - 10 * q + 48)));
        line(x, 88, digit);
        x -= 8;
        v = q;
    }
}

/* Keep the tone, lifetime and blink phase on the authoritative HUD tick.
 * Presentation can read the resulting phase without replaying the tone. */
static void alert_advance(u32 a, u32 t)
{
    if (!paused()) {
        if (mem_r16s(a + 2) == mem_r16s(t + 14) && message_shown() == 255) sound_play(((u32)(mem_r16s(t + 12))));
        const s16 n = ((s16)(mem_r16(a + 2) + 1u));
        mem_w16(a + 2, ((u32)(n)));
        if (n >= mem_r16s(t + 2)) mem_w8(a, 0);
    }
}

/* 80041F88 */
u32 alert_blink(u32 a)
{
    
    GUEST_FRAME(f, 32);
    const u32 kKinds = 0x800B1254u, kGlyphs = 0x800B1424u;
    const u32 kWarnBlocks = 0x800BCFC4u, kWarnPrims = 0x800BCFC8u;
    const u32 ot = mem_r32(world_of() + 16);
    if (!mem_r8(a) || mem_r8(a + 1) == 255) return 0;
    const u32 t = kKinds + 16 * mem_r8(a + 1);
    alert_advance(a, t);
    const u32 caption = mem_r8(t) & 0xF0u, blink = mem_r8(t) & 0xFu;
    if (blink == 1) {
        if (!(mem_r16(a + 2) & 6u)) return mem_r8(a);
    } else if (blink == 2 && !(mem_r16(a + 2) & 2u)) {
        return mem_r8(a);
    }
    void sprite_done(u32 p) {
        ot_link(ot, p);
        const u32 blocks = mem_r32(kWarnBlocks);
        mem_w32(blocks + 8, mem_r32(blocks + 8) + 1);
    }
    void glyph(u32 p, u32 g_index, u32 dx) {
        pkt_rgb(p, 80, 80, 80);
        mem_w16(p + 14, 32667);
        mem_w16(p + 8, mem_r16(t + 4) + dx);
        const u32 g = kGlyphs + 4 * g_index;
        mem_w16(p + 10, mem_r16(t + 6) + 2u);
        mem_w8(p + 12, mem_r8(g));
        mem_w8(p + 13, mem_r8(g + 1));
        mem_w16(p + 16, mem_r8(g + 2));
        mem_w16(p + 18, mem_r8(g + 3));
        sprite_done(p);
    }
    void box_colour(u32 p) {
        switch (mem_r8(t + 1)) {
        case 0: pkt_rgb(p, 0x80, 0, 0); break;
        case 1: pkt_rgb(p, 0x80, 0x40, 0); break;
        case 2: pkt_rgb(p, 0, 0, 0x80); break;
        default: pkt_rgb(p, 0xFF, 0xFF, 0xFF); break;
        }
    }
    void mode(u32 q, u32 code) {
        mem_w32(q + 4, code);
        mem_w8(q + 3, 1);
        ot_link(ot, q);
        const u32 blocks = mem_r32(kWarnBlocks);
        mem_w32(blocks + 12, mem_r32(blocks + 12) + 1);
    }
    u32 p = mem_r32(kWarnPrims) + 20 * mem_r32(mem_r32(kWarnBlocks) + 8) + 104;
    glyph(p, mem_r8(t + 8), mem_r8(t + 9));
    if (mem_r8(t + 10) != 255) {
        p += 20;
        glyph(p, mem_r8(t + 10), mem_r8(t + 11));
    }
    if (caption) {
        p += 20;
        box_colour(p);
        mem_w16(p + 14, 32667);
        mem_w16(p + 8, mem_r16(t + 4) + 28u);
        mem_w16(p + 10, caption == 16 ? mem_r16(t + 6) - 10u : mem_r16(t + 6) + 10u);
        mem_w8(p + 12, 28);
        mem_w16(p + 16, 74);
        mem_w8(p + 13, 0);
        mem_w16(p + 18, 9);
        sprite_done(p);
    }
    const u32 q = mem_r32(kWarnPrims) + 8 * mem_r32(mem_r32(kWarnBlocks) + 12) + 424;
    mode(q, 0xE1000636u);
    const u32 box = p + 20;
    box_colour(box);
    mem_w16(box + 14, 32667);
    mem_w16(box + 8, mem_r16(t + 4));
    mem_w8(box + 12, 0);
    mem_w8(box + 13, 10);
    mem_w16(box + 16, 132);
    mem_w16(box + 18, 9);
    mem_w16(box + 10, mem_r16(t + 6));
    sprite_done(box);
    mode(q + 8, 0xE1000616u);
    return mem_r8(a);
}

/* 80042544 */
void warning_select(u32 hud)
{
    
    GUEST_FRAME(f, 40);
    const u32 p = slot(0);
    bool low = false;
    bool raise = true;
    u32 k = 0;
    const s32 mission = mem_r16s(scene_of() + 908);
    const u32 pr = mem_r32(0x800BCEB0u);
    if (mem_r32(K_ALERTS) & 2u) {
        k = 1;
    } else if (mem_r32(K_ALERTS) & 1u) {
        k = 2;
    } else if (mem_r32(hud) & 7u) {
        warning_raise(0);
        if (mem_r32(hud) & 2u) radio_call(1, 60, 0, 0);
        if (mem_r32(hud) & 4u) radio_call(2, 60, 0, 0);
        raise = false;
    } else if (ai_out_of_area(0) == 1 && mission != 32 && mission != 47 && mission != 53) {
        k = 3;
    } else if (mem_r32s(p + 12) < mem_r32s(pr + 8)) {
        k = 4;
    } else if (mem_r32(hud) & 0x18u) {
        k = 5;
    } else if (mem_r32s(hud + 48) < -mem_r32s(pr + 12) ||
               ((mission == 42 || mission == 58) && mem_r32s(pr + 12) < mem_r32s(p + 12))) {
        mem_w8(K_WARN_HOLD, mem_r8(K_WARN_HOLD) + 1u);
        low = true;
        raise = mem_r8(K_WARN_HOLD) >= 0x1Eu;
        k = 6;
    } else if (!mem_r32(hud + 28) && (mem_r32(scene_of() + 300) & 0x1000u)) {
        k = 7;
    } else if (mem_r32(mem_r32(G_MISSION)) & 8u) {
        k = 8;
    } else if (mem_r32s(scene_of() + 296) < 0) {
        if (mem_r32(scene_of() + 300) & 0x80000000u) sound_play(55);
        k = 9;
    } else if (!(mem_r32(mem_r32(G_MISSION)) & 0x10u)) {
        raise = false;
    } else if (mission == 3 && !mem_r32(world_of() + 8)) {
        k = 10;
    } else {
        raise = false;
    }
    if (raise) warning_raise(k);
    if (!low) mem_w8(K_WARN_HOLD, 0);
    const u32 ms = mem_r32(G_MISSION);
    if (mem_r32(hud + 28)) mem_w32(ms, mem_r32(ms) & ~0x20u);
    else mem_w32(ms, mem_r32(ms) | 0x20u);
    if (mem_r32s(K_WARNING) == -1) return;
    const u32 a = alert_blink(K_WARNING + 8);
    const u32 b = alert_blink(K_WARNING + 12);
    if (!paused()) mem_w32(K_WARNING + 4, mem_r32(K_WARNING + 4) - 1);
    if (!a && !b && !mem_r32(K_WARNING + 4)) mem_w32(K_WARNING, 0xFFFFFFFFu);
}

/* 800413FC */
void hud_warnings(u32 hud)
{
    
    GUEST_FRAME(f, 24);
    hud_warn_begin();
    const u32 sub = mem_r32(world_of() + 4);
    if ((sub & 4u) && !paused()) warning_select(hud);
    if (mem_r32(world_of() + 4) & 0x2C00u) prompt_blink();
    radio_hold_draw(mem_r16s(K_HOLD + 2));
    subtitle_panel_draw();
    hud_warn_link();
}

/* 8003D08C */
void radar_center(u32 hud)
{
    
    const u32 pos = mem_r32(hud + 4), ang = mem_r32(hud + 8);
    mem_w32(K_RADAR_CENTER, ((u32)(mem_r32s(pos) >> 12)));
    mem_w32(K_RADAR_CENTER + 4, ((u32)(mem_r32s(pos + 8) >> 12)));
    const u32 i = mem_r16(ang + 2) & 0x3FFFu;
    mem_w32(K_RADAR_CENTER + 8, ((u32)(mem_r16s(K_SIN_TABLE + 2 * i) >> 2)));
    mem_w32(K_RADAR_CENTER + 12, ((u32)(mem_r16s(K_SIN_TABLE + 0x2000 + 2 * i) >> 2)));
    mem_w32(0x800BCFB0u, K_RADAR_CENTER);
    mem_w32(K_RADAR_CENTER + 16, ((u32)(mem_r16s(ang + 2))));
}

/* 8003D138 */
void radar_mark_ranges(void)
{
    
    GUEST_FRAME(f, 32);
    const u32 c = mem_r32(0x800BCFB0u);
    for (u32 k = 2; k < 64; ++k) {
        const u32 e = slot(k);
        const u32 mk = K_MARKS + 12 * k;
        if (!(mem_r32(flags_of(k)) & 0x2000u) || (mem_r32(e) & 0x40u)) {
            mem_w32(mk + 8, 0xFFFFFFFFu);
            continue;
        }
        const s32 dx = (mem_r32s(e + 8) >> 12) - mem_r32s(c);
        const s32 dz = mem_r32s(c + 4) - (mem_r32s(e + 16) >> 12);
        const s32 ax = dx < 0 ? -dx : dx;
        const s32 az = dz < 0 ? -dz : dz;
        if (ax >= 0x4000 || az >= 0x4000)
            mem_w32(mk + 8, ((u32)(16 * square_root0((dx >> 4) * (dx >> 4) + (dz >> 4) * (dz >> 4)))));
        else
            mem_w32(mk + 8, ((u32)(square_root0(dx * dx + dz * dz))));
    }
}

/* 8003D280 */
void radar_zoom(void)
{
    
    s32 r = 0x40000, want;
    const u32 t = mem_r8(G_CURRENT_TARGET);
    void nearest(u32 last, bool shown_only) {
        for (u32 k = 2; k < last; ++k) {
            if (shown_only && !(mem_r32(flags_of(k)) & 0x100u)) continue;
            const s32 v = mem_r32s(K_MARKS + 12 * k + 8);
            if (v != -1 && v < r) r = v;
        }
    }
    if (mem_r32(scene_of() + 296) & 0x8000u) {
        if (t != 255 && (mem_r32(flags_of(t)) & 0x100u) && mem_r32s(K_MARKS + 12 * t + 8) != -1) r = mem_r32s(K_MARKS + 12 * t + 8);
        else nearest(64, true);
        want = r + (r >> 2);
    } else {
        bool close = false;
        if (t == 255) {
            nearest(32, false);
            close = r < 12288;
        } else if (mem_r32s(K_MARKS + 12 * t + 8) != -1) {
            r = mem_r32s(K_MARKS + 12 * t + 8);
            close = r < 12288;
        }
        want = close ? 0x4000 : r < 24576 ? 0x8000 : 0x10000;
        if (g_radar_zoom) want = 0x2000;   /* (Modern controls: Square pressed lightly, main_loop.c) */
    }
    const s32 cur = mem_r32s(K_RADAR_RANGE);
    s32 v = (cur + want) >> 1;
    if (v & 1) v = cur >= v ? v - 1 : v + 1;
    if (v < 0x2000) v = 0x2000;
    if (v > 0x40000) v = 0x40000;
    mem_w32(K_RADAR_RANGE, ((u32)(v)));
}

/* Both marker types share the same rotating 63x63 window. Reject in
 * world units before either division. The Q12 shift precedes scaling,
 * and division of negative values must truncate toward zero. */
typedef struct { s32 x, z, cs, sn, range; } RadarView;

static inline RadarView radar_view(u32 c, s32 range)
{
    return (RadarView){mem_r32s(c), mem_r32s(c + 4), mem_r32s(c + 12), mem_r32s(c + 8), range};
}

static inline int radar_project(const RadarView *v, s32 wx, s32 wz, s32 *x, s32 *y)
{
    const s32 dx = (wx >> 12) - v->x, dz = v->z - (wz >> 12);
    /* Match the low 32 bits of the original fixed-point products. */
    const s32 rx = (s32)((u32)dx * v->cs + (u32)dz * v->sn) >> 12;
    const s32 ry = (s32)((u32)dz * v->cs - (u32)dx * v->sn) >> 12;
    const s32 r = v->range;
    if (r <= 0 || rx <= -r || rx >= r || ry <= -r || ry >= r) return 0;
    *x = 32 * rx / r;
    *y = 32 * ry / r;
    return 1;
}

/* 8003DA08 */
void radar_marks(void)
{
    
    const s32 range = mem_r32s(K_RADAR_RANGE);
    const bool wide = range > 0x7FFF;
    const u32 p0 = slot(0);
    const RadarView view = radar_view(mem_r32(0x800BCFB0u), range);
    const u32 target = mem_r8(G_CURRENT_TARGET);
    for (u32 k = 2; k < 64; ++k) {
        const u32 mk = K_MARKS + 12 * k;
        const u32 b = mem_r8(mk) & 0xF0u;
        mem_w8(mk, b);
        if ((mem_r32(flags_of(k)) & 0x2001u) != 0x2001u || range < mem_r32s(mk + 8)) continue;
        const u32 e = slot(k);
        s32 x, y;
        if (!(mem_r32(e) & 0x4000u) || !radar_project(&view, mem_r32s(e + 8), mem_r32s(e + 16), &x, &y)) continue;
        mem_w8(mk + 6, ((u32)(x + 44)));
        mem_w8(mk + 7, ((u32)(y + 46)));
        mem_w8(mk, b | (wide ? 9u : 1u) | (target == k ? 4u : 0u));
        const s32 dh = (mem_r32s(p0 + 12) - mem_r32s(e + 12)) >> 12;
        mem_w8(mk + 5, dh < 4097 ? (dh < -4096 ? 0u : 1u) : 2u);
        mem_w8(mk + 4, ((mem_r16(e + 26) - mem_r16(p0 + 26) + 512u) & 0x3FFFu) >> 10);
        if (!(b & 0x10u)) continue;
        const u32 rel = rel_of(k);
        if (!rel) continue;
        u32 col = 0x83;
        if (!(mem_r32(rel) & 2u) && !(mem_r32(rel + 32) & 0x20000u)) {
            const s32 v = 131 - ((mem_r32s(rel + 4) - 0x8000) >> 6);
            if (v >= 132) col = 0x83;
            else col = ((u32)(v < 19 ? 19 : v)) & 0xFFu;
        }
        mem_w8(mk + 3, col);
    }
}

/* 8003DCF0 */
void radar_missile_marks(void)
{
    
    const s32 range = mem_r32s(K_RADAR_RANGE);
    const u32 c = mem_r32(0x800BCFB0u);
    const u32 weapons = mem_r32(G_WEAPONS), mask = mem_r32(weapons + 5448);
    /* Clear expired marks as well. Only active slots need projection. */
    for (u32 k = 0; k < 32; ++k) mem_w8(K_MISSILE_MARKS + 12 * k, 0);
    if (!mask || !range) return;
    const RadarView view = radar_view(c, range);
    for (u32 live = mask; live; live &= live - 1) {
        const u32 k = ac3_low_bit(live);
        const u32 mk = K_MISSILE_MARKS + 12 * k;
        const u32 wp = weapons + 200 + 164 * k;
        s32 x, y;
        if (!radar_project(&view, mem_r32s(wp + 28), mem_r32s(wp + 36), &x, &y)) continue;
        mem_w8(mk + 7, ((u32)(y + 46)));
        mem_w8(mk + 6, ((u32)(x + 44)));
        mem_w8(mk + 1, 2);
        mem_w8(mk + 2, 0);
        mem_w8(mk, 1u);
    }
}

/* 8003C5B0 */
void radar_update(u32 hud)
{
    
    GUEST_FRAME(f, 24);
    radar_begin();
    radar_center(hud);
    radar_mark_ranges();
    radar_zoom();
    radar_frame_draw();
    radar_ground_draw();
    radar_marks_place();
    radar_marks_draw();
    radar_link();
    const u32 sc = scene_of();
    if (!mem_r8(sc + 2394) && (mem_r32(sc + 296) & 0x8000u)) {
        map_draw();
        map_link();
    }
}

/* 80033814 */
void hud_cockpit(void)
{
    
    GUEST_FRAME(f, 0x68);
    const u32 hud = FRAME_AT(f, 0x10), spare = FRAME_AT(f, 0x50);
    mem_w32(spare, 0);
    mem_w32(spare + 4, 0);
    const u32 cam = mem_r32(K_PLAYER_WEAPONS);
    const s32 hp_max = mem_r32s(cam + 20);
    const s32 hp = hp_max ? (mem_r16s(slot(0) + 78) << 12) / hp_max : 0;
    const u32 view = mem_r32(world_of() + 40);
    mem_w32(hud + 24, ((u32)(hp >= 4097 ? 4096 : hp < 0 ? 0 : hp)));
    mem_w32(hud, mem_r32(cam + 36));
    const s32 a = mem_r32s(cam + 4), b = mem_r32s(cam + 32);
    mem_w32(hud + 36, ((u32)(a >= 7 ? 6 : a)));
    mem_w32(hud + 40, ((u32)(b >= 7 ? 6 : b)));
    mem_w32(hud + 28, mem_r32(cam + 28));
    mem_w32(hud + 32, mem_r32(cam + 8));
    mem_w32(hud + 52, view);
    mem_w32(hud + 16, view + 180);
    mem_w32(hud + 56, mem_r32(K_GUIDANCE));
    mem_w32(hud + 44, mem_r32(cam + 40));
    mem_w32(hud + 48, mem_r32(cam + 44));
    if (mem_r32(view) & 0x100u) {
        const u32 s = mem_r32(view) & 0x3Fu;
        const u32 e = slot(s);
        mem_w32(hud + 4, e + 8);
        mem_w32(hud + 8, e + 24);
        if (s < 2) {
            mem_w32(hud + 12, mem_r32(G_PLAYER) + 56);
            mem_w32(hud + 20, mem_r32(mem_r32(G_PLAYER) + 72));
        } else {
            mem_w32(hud + 12, spare);
            mem_w32(hud + 20, mem_r32(e + 40));
        }
    } else {
        mem_w32(hud + 4, view + 4);
        mem_w32(hud + 8, view + 20);
        mem_w32(hud + 12, spare);
        mem_w32(hud + 20, 0);
    }
    hud_draw(hud, 0);
}

/* 8004CA28 */
void messages_update(void)
{
    
    u32 active = 0;
    const u32 clut = mem_r16(mem_r32(K_MESSAGES) + 280) + 32600u;
    for (s32 i = 0; i < mem_r32s(mem_r32(K_MESSAGES) + 272); ++i) {
        const u32 ms = mem_r32(K_MESSAGES);
        const u32 e = ms + 8 + 8 * ((u32)(i));
        const u32 st = mem_r8(e);
        if (!st) continue;
        const u32 glyph = 0x800B1914u + 4 * mem_r8(e + 1);
        const bool run = !paused();
    void quad(u32 q, u32 x, u32 y, u32 w, u32 h) {
            mem_w16(q + 10, y);
            mem_w16(q + 18, y);
            mem_w16(q + 8, x);
            mem_w16(q + 16, x + w);
            mem_w16(q + 24, x);
            mem_w16(q + 26, y + h);
            mem_w16(q + 32, x + w);
            mem_w16(q + 34, y + h);
            mem_w8(q + 7, mem_r8(q + 7) | 2u);
            mem_w8(q + 12, mem_r8(glyph));
            mem_w8(q + 13, mem_r8(glyph + 1));
            mem_w8(q + 20, mem_r8(glyph) + mem_r8(glyph + 2));
            mem_w8(q + 21, mem_r8(glyph + 1));
            mem_w8(q + 28, mem_r8(glyph));
            mem_w8(q + 29, mem_r8(glyph + 1) + mem_r8(glyph + 3));
            mem_w8(q + 36, mem_r8(glyph) + mem_r8(glyph + 2));
            mem_w8(q + 37, mem_r8(glyph + 1) + mem_r8(glyph + 3));
            mem_w16(q + 14, clut);
            mem_w16(q + 22, 86);
        }
        if (st == 1) {
            const u32 p = mem_r32(K_MESSAGE_PRIMS) + 20 * mem_r32(ms + 268);
            pkt_rgb(p, 0x80, 0x80, 0x80);
            mem_w8(p + 7, mem_r8(p + 7) | 2u);
            mem_w16(p + 8, mem_r16(e + 4));
            mem_w16(p + 10, mem_r16(e + 6));
            mem_w8(p + 12, mem_r8(glyph));
            mem_w16(p + 14, clut);
            mem_w8(p + 13, mem_r8(glyph + 1));
            mem_w16(p + 16, mem_r8(glyph + 2));
            mem_w16(p + 18, mem_r8(glyph + 3));
            const u32 ms1 = mem_r32(K_MESSAGES);
            mem_w32(ms1 + 268, mem_r32(ms1 + 268) + 1);
            if (run) mem_w16(e + 2, mem_r16(e + 2) + 1u);
            if (!(mem_r16s(e + 2) < mem_r32s(mem_r32(K_MESSAGES) + 276))) {
                mem_w8(e, 3);
                mem_w16(e + 2, 0);
            }
        } else if (st == 2) {
            const u32 q = mem_r32(K_MESSAGE_PRIMS) + 40 * mem_r32(ms + 264) + 640;
            quad(q, mem_r16(e + 4), mem_r16(e + 6), mem_r8(glyph + 2), mem_r8(glyph + 3));
            const u32 level = 32u * mem_r16(e + 2);
            pkt_rgb(q, level, level, level);
            const u32 ms1 = mem_r32(K_MESSAGES);
            mem_w32(ms1 + 264, mem_r32(ms1 + 264) + 1);
            if (run) mem_w16(e + 2, mem_r16(e + 2) + 1u);
            if (!(mem_r16s(e + 2) < 8)) {
                mem_w8(e, 1);
                mem_w16(e + 2, 0);
            }
        } else if (st == 3) {
            const u32 sh = mem_r16(e + 2) & 31u;
            const s32 full_w = mem_r8(glyph + 2), full_h = mem_r8(glyph + 3);
            const s32 wv = full_w >> sh, hv = full_h >> sh;
            const s32 x = mem_r16s(e + 4) + ((full_w - wv) >> 1);
            const s32 y = mem_r16s(e + 6) + ((full_h - hv) >> 1);
            const u32 q = mem_r32(K_MESSAGE_PRIMS) + 40 * mem_r32(ms + 264) + 640;
            pkt_rgb(q, 0x80, 0x80, 0x80);
            quad(q, ((u32)(x)), ((u32)(y)), ((u32)(wv)), ((u32)(hv)));
            const u32 ms1 = mem_r32(K_MESSAGES);
            mem_w32(ms1 + 264, mem_r32(ms1 + 264) + 1);
            if (run) mem_w16(e + 2, mem_r16(e + 2) + 1u);
            if (!wv && !hv) {
                mem_w8(e, 0);
                mem_w16(e + 2, 0);
            }
        }
        if (mem_r8(e)) ++active;
    }
    if (!active) {
        const u32 ms = mem_r32(K_MESSAGES);
        mem_w32(ms + 272, 0);
        mem_w32(ms + 284, 255);
    }
}

/* 8004C998 */
void messages_frame(void)
{
    
    GUEST_FRAME(f, 24);
    if (mem_r32(world_of() + 4) & 0x2C0Eu) {
        messages_begin();
        messages_update();
        if (!paused()) messages_link();
    } else if (mem_r32(mem_r32(K_MESSAGES) + 284) != 255) {
        message_reset();
    }
}

/* 8002B5B0 */
u32 stream_face_record(void)
{
    
    const u32 i = mem_r8(mem_r32(0x800BCBACu) + 0x1D);
    const u32 base = mem_r32(0x800BCBB0u);
    if (i < 0x20u && (mem_r32(base) & (1u << i))) return base + 4 + 16 * i;
    return 0;
}

/* 8002C980 */
u32 stream_face_word(u32 out)
{
    
    GUEST_FRAME(f, 24);
    const u32 ring = mem_r32(K_CD_RING);
    if (mem_r32s(ring) >= mem_r32s(ring + 4)) return 0;
    if (mem_r32(ring + 0x148)) return 0;
    const u32 rec = stream_face_record();
    if (!rec || !mem_r16(rec)) return 0;
    mem_w32(out, mem_r32(rec + 4));
    return 1;
}

/* 8002CD24 */
void face_animate(void)
{
    
    s8 held = 0;
    const u32 p = mem_r32(K_FACE);
    for (u32 i = 0; i < 3; ++i) {
        const u32 cur = mem_r8(0x800BCE94u + i);
        if (cur == mem_r8(p + i + 7)) {
            const u32 kind = mem_r32(p);
            if (mem_r16s(p + 2 * i + 10) >= ((s32)(30 * mem_r8(0x800B03ACu + 20 * kind + 14)))) ++held;
            else if (!paused()) mem_w16(p + 2 * i + 10, mem_r16(p + 2 * i + 10) + 1u);
        } else {
            mem_w8(p + i + 7, cur);
            mem_w8(p + i + 4, mem_r8(0x800BCE94u + i));
            held = ((s8)(i == 0 ? 0x80 : 0));
            mem_w16(p + 2 * i + 10, 0);
        }
    }
    if (held == 3) {
        for (u32 i = 0; i < 3; ++i) mem_w8(p + i + 4, 0);
    } else if (held < 0) {
        for (u32 i = 1; i < 3; ++i) mem_w8(p + i + 4, 0);
    }
}

/* 8002D3F4 */
void face_update(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 word = FRAME_AT(f, 0x10);
    if (stream_face_word(word)) {
        const u32 v = mem_r32(word);
        if (v != 0xFFFFFFFFu && mem_r32(K_FACE_WORD) != v) {
            mem_w8(0x800BCE94u, v >> 25);
            mem_w8(0x800BCE95u, (v >> 18) & 0x7Fu);
            mem_w8(0x800BCE96u, (v >> 11) & 0x7Fu);
            mem_w8(0x800BCE8Eu, (v >> 5) & 0x3Fu);
            mem_w8(0x800BCE8Fu, (v >> 2) & 7u);
        }
        mem_w32(K_FACE_WORD, v);
    }
    face_animate();
}

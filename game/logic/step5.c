/*
 * step5.c - translated from upstream AC3-decomp engine/sim/game/step5.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/seat.h"
#include "logic/dogfight.h"

u32 slot(u32 i)
{ return mem_r32(mem_r32(G_SLOTS) + 4 * i); }

/* 8004BED4 */
void entity_links_update(void)
{
    
    for (u32 i = 0; i < mem_r8(G_LINK_COUNT); ++i) {
        const u32 flags_at = mem_r32(G_LINK_FLAGS) + 4 * i;
        const u32 flags = mem_r32(flags_at);
        if (!(flags & 1u)) continue;
        const u32 link = mem_r32(G_LINKS) + 20 * i;
        const u32 parent_slot = mem_r8(link + 2);
        const u32 parent = slot(parent_slot);
        const u32 child = slot(mem_r8(link + 3));
        switch (mem_r16(link)) {
        case 3:
            if (parent_slot == 0) {
                mem_w8(child + 4, 0);
                mem_w8(child + 5, mem_r8(child + 5) | 1u);
            }
            mem_w32(child + 8, mem_r32(parent + 8));
            mem_w32(child + 12, 0xFFFBE000u - mem_r32(parent + 12));
            mem_w32(child + 16, mem_r32(parent + 16));
            mem_w16(child + 24, 0u - mem_r16(parent + 24));
            mem_w16(child + 26, mem_r16(parent + 26));
            mem_w16(child + 28, 0x2000u - mem_r16(parent + 28));
            if (~mem_r32(parent) & 0x10000u) mem_w32(child, mem_r32(child) & 0xFFFEFFFFu);
            break;
        case 4:
            from_local(parent + 8, link + 4, child + 8);
            mem_w16(child + 24, mem_r16(parent + 24));
            mem_w16(child + 26, mem_r16(parent + 26));
            mem_w16(child + 28, mem_r16(parent + 28) + 0x1FFFu);
            for (u32 k = 0; k < 16; k += 4) mem_w32(child + 56 + k, mem_r32(parent + 56 + k));
            mem_w32(child + 84, mem_r32(child + 84) & 0x7FFFFFFFu);
            break;
        case 5: {
            const u32 d = ((u32)(mem_r16s(child + 26) - mem_r16s(parent + 26))) & 0x3FFFu;
            if (d - 0x1C01u < 0x7FFu) mem_w32(flags_at, flags ^ 0x10u);
            u32 yaw = ((u32)(mem_r16s(parent + 26) + 0x1000)) & 0x3FFFu;
            if (mem_r32(flags_at) & 0x10u) yaw = (yaw + 0x2000u) & 0x3FFFu;
    s32 t(u32 k) { return ((s32)(mem_r16s(G_SIN_COS + 2u * k))); }
            const u32 pitch = ((u32)(mem_r16s(parent + 24))) & 0x3FFFu;
            const s32 cp = t(pitch + 0x1000);
            mem_w32(child + 8, ((u32)(mem_r32s(parent + 8) + ((t(yaw) * cp) >> 9))));
            mem_w32(child + 12, ((u32)(mem_r32s(parent + 12) + (t(pitch) << 5))));
            mem_w32(child + 16, ((u32)(mem_r32s(parent + 16) + ((t(yaw + 0x1000) * cp) >> 9))));
            mem_w32(child + 24, mem_r32(parent + 24));
            mem_w32(child + 28, mem_r32(parent + 28));
            mem_w8(child + 5, (mem_r8(parent + 5) & 8u) ? (mem_r8(child + 5) | 8u) : (mem_r8(child + 5) & 0xF7u));
            if (mem_r32(mem_r32(G_PLAYER) + 16) & 0x4000u) {
                u32 target = 0xFFFFFFFFu;
                if (mem_r8(0x800C6D72u) != 0xFF) target = mem_r32(slot(mem_r8(0x800C6D6Eu)));
                spawn_weapon(mem_r32(parent), child + 8, parent + 56, ((s32)(target)), 0x102);
            }
            break;
        }
        case 6:
            from_local(parent + 8, link + 4, child + 8);
            mem_w32(child + 24, mem_r32(parent + 24));
            mem_w32(child + 28, mem_r32(parent + 28));
            mem_w16(child + 28, (mem_r16(mem_r32(G_WORLD) + 12) & 0x3Fu) << 8);
            break;
        default:
            from_local(parent + 8, link + 4, child + 8);
            mem_w32(child + 24, mem_r32(parent + 24));
            mem_w32(child + 28, mem_r32(parent + 28));
            break;
        }
    }
}

/* 80045278 */
void relations_to_player(void)
{
    
    const u32 player = slot(0);
    rot_matrix_yxz_t(player + 24, G_PLAYER_INV_ROT);
    const u32 tick = mem_r32(mem_r32(G_WORLD) + 12);
    for (u32 i = 2; i < 64; ++i) {
        const u32 e = slot(i);
        const u32 original = mem_r32(e);
        const u32 ef = original & ~0x2000u;
        if (original != ef) mem_w32(e, ef);
        if (!(ef & 0x4000u) || (mem_r32(G_SLOT_FLAGS + 4 * i) & 0x400000u)) continue;
        const u32 rel = mem_r32(G_RELATION + 4 * i);
        const s32 prev = mem_r32s(rel + 4);
        /* Retain the original stagger and clear stale flags on skipped ticks. */
        if (prev == 0x100000 ? i != (tick & 63u) : prev > 34000 && (i & 15u) != (tick & 15u)) {
            mem_w32(rel, 0);
            continue;
        }
        const s32 d = vec_distance(e + 8, player + 8);
        mem_w32(rel + 4, (u32)d);
        u32 flags = (i < 32 ? d <= 33999 : d < 12288) ? 0x80u : 0;
        if (d <= 0x7FFF) {
            mem_w32(e, ef | 0x2000u);
            to_frame(player + 8, G_PLAYER_INV_ROT, e + 8, rel + 8);
            const s16 a = (s16)off_axis_angle(rel + 8);
            mem_w16(rel + 24, (u16)a);
            flags |= 0x1000001u;
            if (a < 1536) {
                flags |= 2u;
                if (d < 12288) flags |= 0x40u;
                if (d < 8192) flags |= 4u;
                if (d < mem_r32s(G_FAR_DIST)) flags |= 0x20u;
            }
            const s32 reach = mem_r32s(G_NEAR_DIST);
            if (d < reach && (d < reach / 5 * 4 || i >= 32 || special_weapon(false) != 1 || d < cloud_reach(reach, e + 8))) {      /* (1: the missile) */
                flags |= 0x100u;
                if (a < mem_r32s(G_NEAR_ANGLE)) flags |= 8u;
                if (a < 1536) flags |= 0x10u;
            }
        }
        mem_w32(rel, flags);
    }
}

/* 8004C5B8 */
void relations_follow_links(void)
{
    
    for (u32 i = 0; i < mem_r8(G_LINK_COUNT); ++i) {
        if (!(mem_r32(mem_r32(G_LINK_FLAGS) + 4 * i) & 1u)) continue;
        const u32 link = mem_r32(G_LINKS) + 20 * i;
        const u32 child = mem_r8(link + 3), parent = mem_r8(link + 2);
        const u32 dst = mem_r32(G_RELATION + 4 * child);
        if (parent) {
            const u32 src = mem_r32(G_RELATION + 4 * parent);
            for (u32 k = 0; k < 40; k += 4) mem_w32(dst + k, mem_r32(src + k));
        } else {
            mem_w32(dst + 4, 1);
        }
        const u32 pf = mem_r32(slot(parent));
        if (pf & 0x4000u) {
            const u32 c = slot(child);
            if ((mem_r32(c) & 0x4000u) && (pf & 0x2000u)) mem_w32(c, mem_r32(c) | 0x2000u);
        }
    }
}

/* 800455B8 */
void ai_targets_update(void)
{
    
    for (u32 i = 2; i < 32; ++i) {
        const u32 e = slot(i);
        const u32 ai = mem_r32(G_AI_INFO) + 184 * i;
        const u32 sf = G_SLOT_FLAGS + 4 * i;
        if ((mem_r32(e) & 0xC000u) != 0xC000u) continue;
        if (mem_r32(sf) & 0x20u) {
            mem_w32(ai + 136, ((u32)(vec_distance(e + 8, ai + 104))));
            to_local(e + 8, ai + 104, ai + 140);
            mem_w16(ai + 156, ((u32)(off_axis_angle(ai + 140))));
            mem_w32(sf, mem_r32(sf) & ~0x20u);
        }
        if (mem_r8(ai + 96) == 0xFF) {
            mem_w32(ai + 160, mem_r32(ai + 136));
            for (u32 k = 0; k < 16; k += 4) mem_w32(ai + 164 + k, mem_r32(ai + 140 + k));
            mem_w16(ai + 182, 0);
            mem_w16(ai + 180, mem_r16(ai + 156));
        } else {
            const u32 target = slot(mem_r8(ai + 96)) + 8;
            mem_w32(ai + 160, ((u32)(vec_distance(e + 8, target))));
            to_local(e + 8, target, ai + 164);
            mem_w16(ai + 180, ((u32)(off_axis_angle(ai + 164))));
            if (mem_r32(ai + 160) < 0x2000u) mem_w16(ai + 182, mem_r16(ai + 182) + 16u);
        }
    }
}

/* 80045768 */
void relations_timers(void)
{
    
    for (u32 i = 2; i < 64; ++i) {
        const u32 rec = mem_r32(G_SLOT_RECORDS) + 64 * i;
        const u32 rel = mem_r32(G_RELATION + 4 * i);
        if ((mem_r16(slot(i)) & 0xC000u) != 0xC000u || !rel) continue;
        const u32 f = mem_r32(rel);
        if (f & 0x40u) {
            if (mem_r16(rel + 30) != 0x7FFF) mem_w16(rel + 30, mem_r16(rel + 30) + 1u);
        } else {
            mem_w16(rel + 30, 0);
        }
        if (mem_r32(rel) & 8u) {
            if (mem_r16(rel + 28) != 0x7FFF) mem_w16(rel + 28, mem_r16(rel + 28) + 1u);
        } else {
            mem_w16(rel + 28, 0);
        }
        if (i < 32) {
            if (mem_r32(rel) & 4u) {
                const u32 limit_at = mem_r32(rec + 24);
                const s16 n = ((s16)(mem_r16(rel + 26) + 1u));
                mem_w16(rel + 26, ((u32)(n)));
                if (n >= mem_r16s(limit_at + 12)) mem_w32(rel, mem_r32(rel) | 0x2000000u);
            } else {
                mem_w16(rel + 26, 0);
            }
        }
    }
}

/* 80045240 */
void relations_update(void)
{
    
    relations_to_player();
    relations_follow_links();
    ai_targets_update();
    relations_timers();
}

/* 80048658 */
void track_record(void)
{
    
    const u32 scene = mem_r32(G_SCENE);
    const u32 pos = slot(0) + 8;
    const s32 tick = mem_r32s(mem_r32(G_WORLD) + 12);
    if (tick == 120 * ((s32)(wrap_div(tick, 120).lo))) {
        const s32 n = mem_r16s(scene + 960);
        if (n < 450) {
    u32 cell(s32 v) {
                const s32 c = ((v >> 12) + 0x40000) >> 11;
                return c < 0 ? 0u : c >= 256 ? 0xFFu : ((u32)(c));
            }
            mem_w8(scene + 964 + 2 * ((u32)(n)), cell(mem_r32s(pos)));
            mem_w8(scene + 965 + 2 * ((u32)(mem_r16s(scene + 960))), cell(mem_r32s(pos + 8)));
            mem_w16(scene + 960, mem_r16(scene + 960) + 1u);
        }
    }
    mem_w16(scene + 954, mem_r16(scene + 954) + 1u);
}

/* 8004658C */
void sim_step5(void)
{
    
    entity_links_update();
    seat_relations();
    relations_update();
    seat_relations_done();
    const u32 world = mem_r32(G_WORLD);
    if (mem_r32(world + 4) & 4u) {
        if (mem_r16(mem_r32(G_SCENE) + 908) != 9 || mem_r32s(world + 8) <= 0) track_record();
    }
}

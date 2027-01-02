/*
 * mission_load.c - translated from upstream AC3-decomp engine/sim/game/mission_load.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/wing_planes.h"
#include "logic/menu_kit.h"
#include "logic/planes.h"
#include "logic/paint.h"
#include "logic/port.h"
#include "logic/own_mission.h"
#include "logic/skins.h"
#include "logic/tile_sets.h"
#include "logic/map_editor.h"

#define K_LOAD_SCREEN (0x800BCBE0u)

#define K_DISPLAY (0x800BCE48u)

#define K_MISSION_RECORDS (0x800B0B08u)

#define K_BRIEFING_RECORDS (0x800B0B84u)

#define K_MISSION_KINDS (0x800B0C64u)

#define K_DEMO_MISSIONS (0x800B0BD0u)

#define K_VOICE_TABLE (0x800C5A10u)

#define K_REVERB_MODE (0x800C65F4u)

#define K_TIM_CURSOR (0x800CBC58u)

#define K_FADE_SOURCE (0x800BCDCCu)

#define K_HEAP_TOP (0x801FB700u)

#define K_RECORDS_LOADED (0x800357B4u)

#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
/* (research: the mission over its own ground from TILES.BIN, which must look and be the same) */
static bool map_of_mission(void)
{
    const s32 set = tile_set_of_mission((u32)mem_r16s(mem_r32(G_SCENE) + SC_MISSION));
    if (set < 0 || map_begin(MAP_LEVEL_OF_SET) != MAP_FINE || map_add_set((u32)set) != MAP_FINE || !map_read_grid((u32)set, 0, map_grid())) return false;
    g_map.as_mission = true;
    return true;
}
#endif

/* 800358F8 */
u32 request_mission(void)
{
    
    GUEST_FRAME(f, 0x20);
    cd_reset(0, 0);
    reverb_off();
    /* Retry optional packs once per transition, never in the menu scan. */
    emblems_retry();
    unit_models_retry();
    planes_retry();
    if (mem_r8(mem_r32(G_SCENE) + 0x3A5)) demo_next_mission();
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    if (g_setting[SET_RESEARCH_TILES] > 1 && !builder_active()) {            /* (2: the sea, 3: the mission's map, 4: MAP001) */
        const s32 from = g_setting[SET_RESEARCH_TILES] - 2;
        const BuilderStart how = { .from = (u8)from, .set = (s16)tile_set_of_mission((u32)AC3_MAX(1, g_setting[SET_RESEARCH_MISSION] - 1)), .number = 1, .aircraft = 1 };
        builder_start(&how);
    }
#endif
    free_flight_before_mission();   /* Free Flight: its mission and aircraft (free_flight.h) */
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    /* (research: any mission from the scripted start of Mission 1; its
     * records are logged at its start, docs/MISSION_BUILDER.md) */
    if (g_setting[SET_RESEARCH_MISSION] && !builder_active() && free_flight_mission_ok(g_setting[SET_RESEARCH_MISSION] - 1))
        mem_w16(mem_r32(G_SCENE) + SC_MISSION, (u32)(g_setting[SET_RESEARCH_MISSION] - 1));
    if (g_setting[SET_RESEARCH_TILES] == 1) map_ask(map_of_mission);
#endif
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
    if (g_setting[SET_RESEARCH_AIRCRAFT]) { mem_w16(mem_r32(G_SCENE) + SC_AIRCRAFT, plane_board(g_setting[SET_RESEARCH_AIRCRAFT])); plane_arm(); }
#endif
    /* (what is flown in the simulator stays there; and a mission's second half may have an aircraft of its own) */
    const s32 aboard = mem_r16s(mem_r32(G_SCENE) + SC_AIRCRAFT);
    const bool simulated = (mem_r32(mem_r32(G_SCENE) + 0x96C) & 16u) || g_free_flight.active || g_setting[SET_RESEARCH_AIRCRAFT];
    if (plane_flown() && (!simulated || plane_flown()->like != aboard)) (void)plane_board(aboard);
    if (skin_worn() && skin_base(skin_worn()) != aboard) skin_wear(0);
    mem_w8(mem_r32(G_SCENE) + 0x957, 0);
    const u32 sc = mem_r32(G_SCENE);
    const s32 msn = mem_r16s(sc + SC_MISSION);
    wing_mission(msn);
#ifdef AC3_NATIVE_PS2
    extern void rt_log(const char *fmt, ...);
    rt_log("renderer mission id %d, aircraft %d\n", (int)msn, (int)aboard);
#endif
    mem_w16(sc + 0x958, 0);
    mem_w16(sc + 0x3AC, 0);
    const u32 x = mem_r32(G_EXIT);
    const s32 record = mem_r16s(K_MISSION_RECORDS + (((u32)(msn)) << 1));
    mem_w32(x + 0x60, (u32)record);
    const u32 at = mem_alloc(records_size(x + 0x60, 1));
    if (pantry_mission_put(record, at)) {                               /* (the hangar has read it: as request_records leaves it) */
        mem_w32(x + 0x60, at);
        mem_w32(mem_r32(K_LOAD_SCREEN) + 8, 0);
#ifdef AC3_NATIVE_PS2
        rt_log("mission: its record was read in the hangar\n");
#endif
    } else {
        mem_w32(mem_r32(K_LOAD_SCREEN) + 8, 1);
        request_records(mem_r32(G_EXIT) + 0x60, 1, at, K_RECORDS_LOADED);
    }
    pantry_clear();
    const u32 d = mem_r32(K_DISPLAY);
    const u32 flags = mem_r32(d);
    mem_w32(d + 4, 0);
    mem_w32(d + 0x14, 0);
    mem_w32(d, flags | 1u);
    const u32 l = mem_r32(K_LOAD_SCREEN);
    mem_w16(l, 0);
    mem_w8(l + 4, mem_r8(K_MISSION_KINDS + ((u32)(msn))));
    if (mem_r8(mem_r32(G_SCENE) + 0x3A5)) mem_w8(mem_r32(K_LOAD_SCREEN) + 4, 1);
    mem_w8(mem_r32(K_LOAD_SCREEN) + 6, 0);
    mem_w16(mem_r32(K_LOAD_SCREEN) + 2, 0);
    loading_frame();
    return 0x04000000u;
}

enum { MISSION_COLOURS = 312 };         /* bytes of a mission's sky, haze and light; +74h the number of fades, +78h their list */

/* 80035A38 */
u32 unpack_mission(void)
{
    ++g_map_generation;   /* guest allocations can be reused at the same address */
    
    GUEST_FRAME(f, 0x28);
    const u32 x = mem_r32(G_EXIT);
    const u32 d = ld_relocate_dir(mem_r32(x + 0x60));
    wing_planes_end();
    snd_load_bank(mem_r32(d + 0x40));
    for (u32 k = 0x3C; k >= 0x2C; k -= 4) ld_texture_set(mem_r32(d + k), mem_r32(d + k + 4));
    const s32 n = ((s32)(mem_r32(d + 0x2C) - d)) >> 2;
    const u32 top = K_HEAP_TOP - (((u32)(n)) << 2);
    const u32 delta = ((u32)(((s32)(top - d)) >> 2)) << 2;
    word_copy(top, d, ((u32)(n)));
    for (u32 i = 0; i < 11; ++i) mem_w32(top + 4 * i, mem_r32(top + 4 * i) + delta);
    u32 at = d + 0x44;
    mem_w32(d, at);
    for (u32 i = 0; i < 11; ++i) {
        at = ulz_decode(mem_r32(top + 4 * i), at);
        if (i == 0 && at < d + 0x44 + MISSION_COLOURS) {
            /* (the missions no path leads to are of an earlier make: their
             * colours end where the others' list of fades begins, and the
             * original took the map after them for one) */
            for (; at < d + 0x44 + MISSION_COLOURS; at += 4) mem_w32(at, 0);
            mem_w32(d + 0x44 + 0x74, 0);
        }
        mem_w32(d + 4 + 4 * i, at);
    }
    mem_w32(x + 0x18, mem_r32(d));
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc + 0x103C, mem_r32(mem_r32(d + 0xC)));
    mem_w32(sc + 0x1044, mem_r32(mem_r32(d + 0x14)));
    const u32 v = x + 0x18;
    mem_w32(v + 4, mem_r32(d + 4));
    mem_w32(v + 0x20, mem_r32(d + 0x20));
    mem_w32(v + 0x18, mem_r32(d + 0x18));
    mem_w32(v + 0x1C, mem_r32(d + 0x1C));
    mem_w32(v + 8, ld_relocate_dir(mem_r32(d + 8)) - 4);
    mem_w32(v + 0xC, ld_relocate_dir(mem_r32(d + 0xC)));
    mem_w32(v + 0x10, ld_relocate_dir(mem_r32(d + 0x10)));
    mem_w32(v + 0x14, ld_relocate_dir(mem_r32(d + 0x14)));
    mem_w32(v + 0x24, ld_relocate_dir(mem_r32(d + 0x24)));
    mem_w32(v + 0x28, ld_relocate_dir(mem_r32(d + 0x28)));
    void relocate_all(u32 list, u32 count, s32 from, u32 words) {
        for (s32 i = from; i < mem_r32s(mem_r32(d + count)) + from; ++i) {
            const u32 a = mem_r32(mem_r32(v + list) + 4u * ((u32)(i)));
            ld_relocate_words(a, a + 4, ((s32)(words)));
        }
    }
    relocate_all(8, 8, 1, 4);
    relocate_all(0xC, 0xC, 0, 6);
    relocate_all(0x10, 0x10, 0, 6);
    relocate_all(0x14, 0x14, 0, 4);
    for (s32 i = 0; i < mem_r32s(mem_r32(d + 0x10)); ++i) {
        const u32 o = 4u * ((u32)(i));
        mem_w32(mem_r32(v + 0xC) + o + 0x180, mem_r32(mem_r32(v + 0x10) + o));
    }
    const u32 b = mem_r32(v);
    palette_fades(b + 8, b + 0x78, mem_r32s(b + 0x74));
    heap_set(mem_r32(d + 0x2C));
    map_unpacked(v);                /* (a map of our own in its ground's place: tile_sets.c) */
    loading_frame();
    return 0x04000000u;
}

/* 80035F18 */
u32 request_briefing(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 x = mem_r32(G_EXIT);
    const s32 id = mem_r16s(K_BRIEFING_RECORDS + (((u32)(mem_r16s(mem_r32(G_SCENE) + SC_AIRCRAFT))) << 1));
    mem_w32(x + 0x60, ((u32)(id)));
    const u32 at = mem_alloc(records_size(x + 0x60, 1));
    if (pantry_aircraft_put(id, at)) {  /* (the hangar has read it) */
        mem_w32(x + 0x60, at);
        mem_w32(mem_r32(K_LOAD_SCREEN) + 8, 0);
    } else {
        mem_w32(mem_r32(K_LOAD_SCREEN) + 8, 1);
        request_records(mem_r32(G_EXIT) + 0x60, 1, at, K_RECORDS_LOADED);
    }
    loading_frame();
    return 0x04000000u;
}

/* 80035F98 */
u32 unpack_briefing(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 x = mem_r32(G_EXIT);
    const u32 d = ld_relocate_dir(mem_r32(x + 0x60));
    snd_load_bank(mem_r32(d + 0xC));
    ld_texture_set(mem_r32(d + 8), mem_r32(d + 0xC));
    plane_pictures(mem_r32(d + 0xC));                               /* (an aircraft of another game: planes.c) */
    const s32 n = ((s32)(mem_r32(d + 8) - d)) >> 2;
    const u32 top = K_HEAP_TOP - (((u32)(n)) << 2);
    const u32 delta = ((u32)(((s32)(top - d)) >> 2)) << 2;
    word_copy(top, d, ((u32)(n)));
    mem_w32(top, mem_r32(top) + delta);
    mem_w32(top + 4, mem_r32(top + 4) + delta);
    mem_w32(d, d + 0x10);
    u32 at = plane_models(d + 0x10);
    if (!at) at = ulz_decode(mem_r32(top), d + 0x10);
    if (skin_worn()) skin_models(d + 0x10, at - (d + 0x10));                         /* (in the paint of an ace: skins.c) */
    mem_w32(d + 4, at);
    at = skin_record(plane_flown() ? plane_definition(at) : ulz_decode(mem_r32(top + 4), at));
    mem_w32(d + 8, at);
    mem_w32(x + 8, ld_relocate_dir(mem_r32(d)));
    const u32 v = x + 8;
    for (s32 i = 0; i < mem_r32s(mem_r32(d)); ++i) {
        const u32 a = mem_r32(mem_r32(v) + 4u * ((u32)(i)));
        ld_relocate_words(a, a + 4, 6);
    }
    mem_w32(mem_r32(G_SCENE) + 0x1040, mem_r32(mem_r32(d)));
    mem_w32(v + 4, mem_r32(d + 4));
    heap_set(mem_r32(d + 8));
    mem_w32(mem_r32(G_EXIT) + 0x5C, mem_peek(0));
    loading_frame();
    const u32 dp = mem_r32(K_DISPLAY);
    const u32 flags = mem_r32(dp);
    mem_w32(dp + 4, 0);
    mem_w32(dp + 0x14, 0);
    mem_w32(dp, flags | 5u);
    return 0x04000000u;
}

/* 80036130 */
void demo_next_mission(void)
{
    
    const u32 sc = mem_r32(G_SCENE);
    mem_w8(sc + 0x3A6, mem_r8(sc + 0x3A6) + 1);
    mem_w8(sc + 0x3A6, mem_r8(sc + 0x3A6) % 37u);
    const u32 e = K_DEMO_MISSIONS + 4 * mem_r8(sc + 0x3A6);
    mem_w16(sc + SC_MISSION, mem_r8(e + 2));
    mem_w16(sc + SC_AIRCRAFT, plane_board(mem_r8(e + 3)));
}

/* 8002C63C */
u32 records_size(u32 list, s32 n)
{
    
    GUEST_FRAME(f, 0x28);
    u32 total = 0;
    for (s32 i = 0; i < n; ++i) total += ld_record_size(mem_r32(list + 4u * ((u32)(i))));
    return total;
}

/* 8002C82C */
u32 request_records(u32 list, s32 n, u32 at, u32 cb)
{
    
    GUEST_FRAME(f, 0x28);
    for (s32 i = 0; i < n - 1; ++i, list += 4) {
        const u32 id = mem_r32(list);
        mem_w32(list, at);
        at = ld_request(id, at, 0);
    }
    const u32 id = mem_r32(list);
    mem_w32(list, at);
    return ld_request(id, at, cb);
}

/* 80027338 */
u32 ld_relocate_dir(u32 dir)
{
    
    const u32 n = mem_r16(dir);
    for (u32 i = 0; i < n; ++i) {
        const u32 e = dir + 4 + 4 * i;
        const u32 w = mem_r32(e);
        if (!(w & 0x80000000u)) mem_w32(e, w + dir);
    }
    return dir + 4;
}

/* 80027380 */
u32 ld_relocate_words(u32 base, u32 p, s32 n)
{
    
    for (s32 i = 0; i < n; ++i, p += 4) {
        const u32 w = mem_r32(p);
        if (!(w & 0x80000000u)) mem_w32(p, w + base);
    }
    return base;
}

/* 800272F0 */
u32 ld_texture_set(u32 src, u32 dst)
{
    
    GUEST_FRAME(f, 0x20);
    const u32 end = ulz_decode(src, dst);
    ld_upload_tims(ld_relocate_dir(dst), mem_r32s(dst));
    return end;
}

/* 8002722C */
void ld_upload_tims(u32 list, s32 n)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 img = FRAME_AT(f, 0x10);
    for (s32 i = 0; i < n; ++i, list += 4) {
        open_tim(mem_r32(list));
        if (!read_tim(img)) unported(0x800ADFB8u, "ld_upload_tims' \"Can't read TIM\"");
        if (g_menu_pictures) menu_true_black(img);
        if (mem_r32(img + 0x10)) psx_load_image(mem_r32(img + 0xC), mem_r32(img + 0x10));
        if (mem_r32(img + 8)) psx_load_image(mem_r32(img + 4), mem_r32(img + 8));
        if (mem_r32(img + 0x10)) kit_letters_take(mem_r32(img + 0x10), mem_r32(img + 0xC), mem_r32(img));
    }
}

/* 800AAD48 */
u32 open_tim(u32 tim)
{
    
    mem_w32(K_TIM_CURSOR, tim);
    return 0;
}

/* 800AAD58 */
u32 read_tim(u32 img)
{
    
    GUEST_FRAME(f, 0x18);
    const s32 n = tim_parse(mem_r32(K_TIM_CURSOR), img);
    if (n == -1) return 0;
    mem_w32(K_TIM_CURSOR, mem_r32(K_TIM_CURSOR) + (((u32)(n)) << 2));
    return img;
}

/* 800AB0A4 */
s32 tim_parse(u32 tim, u32 img)
{
    
    GUEST_FRAME(f, 0x20);
    if (mem_r32(tim) != 0x10) return -1;
    mem_w32(img, mem_r32(tim + 4));
    u32 p = tim + 8;
    u32 clut = 0;
    if (mem_r32(img) & 8u) {
        const u32 bytes = mem_r32(p);
        mem_w32(img + 4, p + 4);
        mem_w32(img + 8, p + 0xC);
        clut = bytes >> 2;
        p += clut << 2;
    } else {
        mem_w32(img + 4, 0);
        mem_w32(img + 8, 0);
    }
    const u32 bytes = mem_r32(p);
    mem_w32(img + 0xC, p + 4);
    mem_w32(img + 0x10, p + 0xC);
    return ((s32)(clut + (bytes >> 2) + 2));
}

/* 800AFD08 */
u32 ulz_decode(u32 src, u32 dst)
{
    
    const u32 type = mem_r8(src + 7), bits = mem_r8(src + 11);
    u32 flags = src + 16;
    u32 lit = src + (mem_r32(src + 8) & 0xFFFFFFu);
    u32 ref = src + (mem_r32(src + 12) & 0xFFFFFFu);
    u32 out = dst;
    if (type == 0 || type == 1) {
        const u32 b = (type == 0 ? bits : bits - 1u) & 31u;
        const u32 mask = (1u << b) - 1u;
        for (;;) {
            u32 w = mem_r32(flags);
            flags += 4;
            if (!w) return out;
            for (;;) {
                const bool literal = (w & 0x80000000u) != 0;
                w <<= 1;
                if (!w) break;
                const u32 e = literal ? 0u : mem_r16(ref);
                if (type == 0) {
                    if (literal) {
                        mem_w8(out++, mem_r8(lit++));
                        continue;
                    }
                    ref += 2;
                    u32 from = out - ((e & mask) + 1u);
                    for (u32 k = (e >> b) + 3u; k; --k) mem_w8(out++, mem_r8(from++));
                } else {
                    if (literal) {
                        mem_w16(out, mem_r16(lit));
                        lit += 2;
                        out += 2;
                        continue;
                    }
                    ref += 2;
                    u32 from = out - (((e & mask) << 1) + 2u);
                    for (u32 k = (e >> b) + 2u; k; --k, out += 2, from += 2) mem_w16(out, mem_r16(from));
                }
            }
        }
    }
    if (type != 2) {
        unported(0x800AFD08u, "an ULZ of type 3");
        return out;
    }
    const u32 b = bits & 31u;
    const u32 mask = (1u << b) - 1u;
    s32 left = ((s32)(mem_r32(src + 4) & 0xFFFFFFu));
    s32 nbits = 0x20, have = -1;
    u32 w = mem_r32(flags), word = 0;
    flags += 4;
    if (left <= 0) return out;
    for (;;) {
        if (--nbits < 0) {
            nbits = 0x1F;
            w = mem_r32(flags);
            flags += 4;
        }
        const bool literal = ((s32)(w)) < 0;
        w <<= 1;
        if (literal) {
            --left;
            if (have > 0) {
                --have;
            } else {
                word = mem_r32(lit);
                lit += 4;
                have = 3;
            }
            mem_w8(out++, word & 0xFFu);
            word >>= 8;
        } else {
            const u32 e = mem_r16(ref);
            ref += 2;
            u32 from = out - ((e & mask) + 1u);
            const s32 len = ((s32)(e >> b)) + 3;
            left -= len;
            for (s32 k = len; k > 0; --k) mem_w8(out++, mem_r8(from++));
        }
        if (left <= 0) return out;
    }
}

/* 8002D96C
 * Sound RAM: the common effects (ids 0 to 83) are loaded when the game
 * starts and lie up to SND_COMMON_END; an aircraft's two (84, 85) and a
 * mission's (from 88) come after them. The bank of mission 0, which no path
 * leads to, is from before that was settled: it lies on the autopilot's and
 * the radio's jingle and blanks the cockpit's voice (70 to 83), and those stay
 * so in every mission after it, as nobody loads the common ones again. It
 * goes where the other missions' banks go, without what it blanks. */
enum { SND_COMMON_END = 0x49690, SND_MISSION = 0x50090, SND_MISSION_SIZE = 0x80000 - SND_MISSION, ID_AIRCRAFT = 84, ID_MISSION = 88, ID_MISSION_END = 120 };
void snd_load_bank(u32 b)
{
    const u32 first = mem_r8(b), count = mem_r8(b + 1), at = mem_r32(b + 4), size = mem_r32(b + 8);
    const bool astray = first && at < SND_COMMON_END && size <= SND_MISSION_SIZE;
    const u32 moved = astray ? SND_MISSION - at : 0;
    for (u32 i = 0; i < count; ++i) {
        const u32 to = K_VOICE_TABLE + 20 * (first + i), from = b + 0xC + 20 * i;
        if (astray && first + i < ID_AIRCRAFT) continue;
        for (u32 k = 0; k < 20; k += 4) mem_w32(to + k, mem_r32(from + k));
        mem_w32(to + 16, mem_r32(to + 16) + moved);
    }
    /* (it has none of a mission's own effects: the last mission's lay where it lies now) */
    if (astray) for (u32 id = ID_MISSION; id < ID_MISSION_END; ++id) mem_w32(K_VOICE_TABLE + 20 * id + 4, 0);
    snd_spu_upload(at + moved, b + (((u32)(mem_r16s(b + 2))) << 2), size);
}

/* 8002D910 */
void snd_spu_upload(u32 addr, u32 src, u32 size)
{
    
    GUEST_FRAME(f, 0x20);
    psx_spu_set_transfer_mode(1);
    psx_spu_set_transfer_start_addr(addr);
    psx_spu_write(src, size);
    psx_spu_is_transfer_completed(1);
}

/* 8002DAF4 */
void reverb_off(void)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 attr = FRAME_AT(f, 0x10);
    mem_w32(attr, 6);
    mem_w16(attr + 8, 0);
    mem_w16(attr + 0xA, 0);
    psx_spu_set_reverb_depth(attr);
    psx_spu_set_reverb(0);
    psx_spu_set_reverb_voice(0, 0xFFFFFF);
    psx_spu_clear_reverb_work_area(mem_r32(K_REVERB_MODE));
}

#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
/* The haze's odd bands lie under the two pictures, 64 x 16 colours each: ground
 * whose palettes something has painted over since is not there at all, from
 * the cut of the view to the far land. Asked for in a flight's first ticks. */
static u32 s_fade_sum[8];
static u32 sum_of(u32 at)
{
    u32 sum = 1;
    for (u32 k = 0; k < 0x800; k += 4) sum = sum * 31 + mem_r32(at + k);
    return sum;
}
void palette_fades_check(void)
{
    extern void rt_log(const char *fmt, ...);
    GUEST_FRAME(f, 0x830);
    const u32 rect = FRAME_AT(f, 0x818), buf = FRAME_AT(f, 0x18);
    u32 lost = 0;
    for (u32 k = 0; k < 8; ++k) {
        for (u32 part = 0; part < 4; ++part) {          /* (as they went in: four of 16 x 16, one after the other) */
            mem_w16(rect, 64 * (k & 3u) + 16 * part);
            mem_w16(rect + 2, k < 4 ? 0xF0 : 0x1F0);
            mem_w16(rect + 4, 16);
            mem_w16(rect + 6, 16);
            psx_store_image(rect, buf + 0x200 * part);
        }
        if (sum_of(buf) != s_fade_sum[k]) lost |= 1u << k;
    }
    rt_log(lost ? "FATAL: haze palettes painted over since the mission was unpacked (bands %02x)\n" : "haze palettes in place\n", (unsigned)lost);
}
#endif

/* 8005EBB8 */
void palette_fades(u32 color, u32 list, s32 n)
{
    
    GUEST_FRAME(f, 0x1050);
    mem_w32(FRAME_AT(f, 0x1050), color);
    mem_w32(FRAME_AT(f, 0x1058), ((u32)(n)));
    const u32 rect = FRAME_AT(f, 0x1018), buf = FRAME_AT(f, 0x18), out = FRAME_AT(f, 0x818), r = FRAME_AT(f, 0x1020);
    mem_w32(rect, mem_r32(K_FADE_SOURCE));
    mem_w32(rect + 4, mem_r32(K_FADE_SOURCE + 4));
    psx_store_image(rect, buf);
    s32 ex = 0x140, ey = 0x180, ox = 0, oy = 0xF0;
    for (u32 i = 0; i < 16; ++i) {
        const s32 t = rsin(((s32)(i << 6)));
        mem_w32(FRAME_AT(f, 0x10), ((u32)(t)));
        palette_fade(out, buf, 0x400, mem_r32(FRAME_AT(f, 0x1050)), ((u32)(t)));
        if (i & 1u) {
            mem_w16(r, ((u32)(ox)));
            ox += 64;
            mem_w16(r + 2, ((u32)(oy)));
            mem_w16(r + 4, 16);
            mem_w16(r + 6, 16);
            if (ox >= 256) {
                ox = 0;
                oy = 0x1F0;
            }
#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
            s_fade_sum[i >> 1] = sum_of(out);
#endif
            psx_load_image(r, out);
            for (u32 k = 1; k < 4; ++k) {
                mem_w16(r, mem_r16(r) + 16);
                psx_load_image(r, out + 0x200 * k);
            }
        } else {
            mem_w16(r, ((u32)(ex)));
            ex += 16;
            mem_w16(r + 6, 64);
            mem_w16(r + 2, ((u32)(ey)));
            mem_w16(r + 4, 16);
            if (ex >= 384) {
                ex = 0x140;
                ey += 64;
            }
            psx_load_image(r, out);
        }
    }
    for (s32 j = 0; j < mem_r32s(FRAME_AT(f, 0x1058)); ++j, list += 12)
        mem_w16(list + 6, mem_r16(buf + (((u32)(mem_r16s(list))) << 1)));
}

/* 8005EB20 */
void palette_fade(u32 out, u32 in, s32 n, u32 color, u32 t)
{
    
    geom_far((s32)mem_r8(color) << 4, (s32)mem_r8(color + 1) << 4, (s32)mem_r8(color + 2) << 4);
    for (s32 i = 0; i < n; ++i, in += 2, out += 2) {
        const u32 c = mem_r16(in);
        u32 o = 0;
        if (c) {
            o = hazed15(c, (s16)t);
            if (c & 0x8000u) o |= 0x8000u;
        }
        mem_w16(out, o);
    }
}

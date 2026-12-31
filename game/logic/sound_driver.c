/*
 * sound_driver.c - translated from upstream AC3-decomp engine/sim/game/sound_driver.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "logic/map_editor.h"
#include "logic/tls.h"

#define K_COMMON_ATTR (0x800C5800u)

#define K_DELAYED (0x800C6550u)

#define K_QUEUE (0x800C6570u)

#define K_QUEUE_INDEX (0x800BCE98u)

#define K_VOICE_TABLE (0x800C5A10u)

/* 8002D80C */
void snd_master_volume(u32 v)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_COMMON_ATTR, 3);
    mem_w16(K_COMMON_ATTR + 4, v);
    mem_w16(K_COMMON_ATTR + 6, v);
    psx_spu_set_common_attr(K_COMMON_ATTR);
}

/* 8002D844 */
void snd_cd_volume(u32 v)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_COMMON_ATTR, 0xC0);
    mem_w16(K_COMMON_ATTR + 18, v << 6);
    mem_w16(K_COMMON_ATTR + 16, v << 6);
    psx_spu_set_common_attr(K_COMMON_ATTR);
}

/* The Mission Builder lies over a paused flight. A pause takes the master
 * volume away, and the editor's own sounds with it; so there it stays, and
 * whatever is not a menu's sound (editor_state.h) plays on unheard. */
static bool s_quiet;
static bool menu_sound(u32 id) { return id == 46 || (id >= 59 && id <= 61); }

void snd_voice_volumes(u32 v, u32 attr, bool faded)
{
    if (s_quiet && !menu_sound(mem_r8(v))) { mem_w32(attr + 8, 0); return; }
    const u32 sc = mem_r32(G_SCENE);
    const s32 vol = ((s32)(mem_r8(sc + 920)));
    const s32 l = mem_r16s(v + 4), r = mem_r16s(v + 6);
    const s32 level = ((s32)(mem_r8(v + 17)));
    if (mem_r8(sc + 922) & 1u) {
        const s32 a = l < 0 ? -l : l, b = r < 0 ? -r : r;
        s32 x = ((a + b) * vol) >> 9;
        if (faded) x = (x * level) >> 7;
        mem_w16(attr + 8, ((u32)(x)));
        mem_w16(attr + 10, ((u32)(x)));
        return;
    }
    s32 xl = (l * vol) >> 8, xr = (r * vol) >> 8;
    if (faded && level != 128) {
        xl = (xl * level) >> 7;
        xr = (xr * level) >> 7;
    }
    mem_w16(attr + 8, ((u32)(xl)));
    mem_w16(attr + 10, ((u32)(xr)));
}

/* 8002DF98 */
void snd_voice_update(u32 i)
{
    
    GUEST_FRAME(f, 0x58);
    const u32 attr = FRAME_AT(f, 0x10);
    const u32 v = G_VOICES + 20 * i;
    mem_w32(attr, 1u << i);
    mem_w32(attr + 4, 0x23);
    snd_voice_volumes(v, attr, true);
    mem_w16(attr + 22, mem_r16(v + 12));
    psx_spu_set_voice_attr(attr);
}

/* 8002E0D0 */
void snd_voice_start(u32 i)
{
    
    GUEST_FRAME(f, 0x58);
    const u32 attr = FRAME_AT(f, 0x10);
    const u32 v = G_VOICES + 20 * i;
    const u32 s = K_VOICE_TABLE + 20u * mem_r8(v);
    mem_w32(attr, 1u << i);
    mem_w32(attr + 4, 0x600E3);
    snd_voice_volumes(v, attr, false);
    mem_w16(attr + 22, mem_r16(v + 12));
    mem_w16(attr + 24, mem_r16(s + 10));
    mem_w32(attr + 28, mem_r32(s + 16));
    mem_w16(attr + 58, mem_r16(s + 12));
    mem_w16(attr + 60, mem_r16(s + 14));
    psx_spu_set_voice_attr(attr);
}

/* 8002F178 */
void snd_delayed_clear(u32 k)
{
    
    const u32 p = K_DELAYED + 4 * k;
    mem_w8(p, 255);
    mem_w16(p + 2, 0xFFFF);
}

/* 8002F1E0 */
void snd_delayed_update(void)
{
    
    GUEST_FRAME(f, 0x20);
    for (u32 k = 0; k < 8; ++k) {
        const u32 p = K_DELAYED + 4 * k;
        if (mem_r16s(p + 2) < 0) continue;
        const u32 n = (mem_r16(p + 2) - 1u) & 0xFFFFu;
        mem_w16(p + 2, n);
        if (n) continue;
        sound_play(mem_r8(p));
        snd_delayed_clear(k);
    }
}

/* 8002F2CC */
void snd_queue_update(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 idx = mem_r8(K_QUEUE_INDEX) & 31u;
    const u32 p = K_QUEUE + 4 * idx;
    const u32 voice = mem_r8(p + 1);
    if (voice != 255) {
        if (voice < 24 && mem_r8(G_VOICES + 20 * voice + 3)) return;
        mem_w8(p + 1, 255);
        mem_w8(p, 255);
        mem_w16(p + 2, 0xFFFF);
        mem_w8(K_QUEUE_INDEX, (mem_r8(K_QUEUE_INDEX) + 1u) & 0x1Fu);
        return;
    }
    const s32 wait = mem_r16s(p + 2);
    if (wait == -1) {
        mem_w8(K_QUEUE_INDEX + 1, idx);
        return;
    }
    if (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) return;
    if (!wait) mem_w8(p + 1, sound_play(mem_r8(p)) & 0xFFu);
    mem_w16(p + 2, mem_r16(p + 2) - 1u);
}

/* 8002E1F4 */
void sound_driver(void)
{
    
    GUEST_FRAME(f, 0x38);
    const u32 cd = cd_current() & 0x7FFu;
    const u32 sc = mem_r32(G_SCENE);
    if (s_quiet != builder_quiet()) {
        s_quiet = !s_quiet;
        for (u32 i = 0; i < 24; ++i) mem_w8(G_VOICES + 20 * i + 1, mem_r8(G_VOICES + 20 * i + 1) | 0x10u);
    }
    snd_cd_volume(s_quiet ? 0 : cd == 0x1E6 || cd - 0x23u < 0x24u ? mem_r8(sc + 921) : mem_r8(sc + 920));
    snd_master_volume(!s_quiet && (mem_r32(mem_r32(G_SCENE)) & 0x20000000u) ? 0 : 0x3FFF);
    if (!(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) snd_delayed_update();
    snd_queue_update();
    if (tls_charges() || tls_burns() || tls_aboard()) tls_sound(tls_burns() && !s_quiet ? 1.0f : 0.0f);
    u32 on = 0;
    for (u32 i = 0; i < 24; ++i) {
        const u32 v = G_VOICES + 20 * i;
        if (mem_r8(v + 1) & 1u) {
            on |= 1u << i;
            mem_w8(v + 1, mem_r8(v + 1) & 0xFEu);
            snd_voice_start(i);
            if (mem_r8(v + 1) & 0x10u) mem_w8(v + 1, mem_r8(v + 1) & 0xEFu);
        }
        const s32 frames = mem_r16s(v + 18);
        if (frames <= 0) {
            mem_w8(v + 17, mem_r8(v + 16));
        } else {
            const s32 d = (((s32)(mem_r8(v + 16))) - ((s32)(mem_r8(v + 17)))) / frames;
            mem_w8(v + 17, (mem_r8(v + 17) + ((u32)(d))) & 0xFFu);
            if (mem_r16s(v + 18) > 0) mem_w16(v + 18, mem_r16(v + 18) - 1u);
        }
        if (mem_r8(v + 17) != 128) mem_w8(v + 1, mem_r8(v + 1) | 0x10u);
        if (mem_r8(v + 1) & 0x10u) {
            snd_voice_update(i);
            mem_w8(v + 1, mem_r8(v + 1) & 0xEFu);
        }
    }
    psx_spu_set_key(1, on);
    const u32 status = FRAME_AT(f, 0x10);
    psx_spu_get_all_keys_status(status);
    for (u32 i = 0; i < 24; ++i) {
        const u32 v = G_VOICES + 20 * i;
        const u32 st = mem_r8(status + i);
        if (st == 1) {
            mem_w8(v + 2, 8);
        } else if (st == 2) {
        } else if (st == 0) {
            if (mem_r8(v + 3)) mem_w8(v + 1, 4);
        } else {
            const u32 n = mem_r8(v + 2);
            if (!n) {
                voice_release(i);
            } else {
                mem_w8(v + 2, n - 1);
                if (!((n - 1) & 0xFFu)) voice_release(i);
            }
        }
    }
    for (u32 i = 0; i < 24; ++i)
        if (mem_r8(G_VOICES + 20 * i + 1) & 4u) voice_clear(i);
    u32 off = 0;
    for (u32 i = 0; i < 24; ++i)
        if (mem_r8(G_VOICES + 20 * i + 1) & 2u) off |= 1u << i;
    psx_spu_set_key(0, off);
}

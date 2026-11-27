/*
 * smooth.c - translated from upstream AC3-decomp engine/sim/game/smooth.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISP_BUFFERS (0x800BCE58u)

#define K_DIRECTOR (0x800BD0A8u)

#define K_TRAILS (0x800BD0B0u)

#define K_LIVE_WEAPONS (5448)
#define K_WEAPON_BYTES (164)
#define K_WEAPON_FIRST (200)

#define K_SEGMENTS (5584)
#define K_SEGMENT_BYTES (60)
#define K_SEGMENT_MASKS (13264)

#define K_TRAIL_POOL_B (74020)
#define K_TRAIL_SAMPLES (264)

#define K_TRAIL_BYTES_A (2312)
#define K_TRAIL_BYTES_B (1288)

#define K_FX (0x800BCF90u)

#define K_SPRAY (0x600)
#define K_MESHES (0x1098)
#define K_LIGHTS (0x33C0)

#define K_MOTES (32 * (3 + 10 + 1))

static u32 mote(u32 fx, u32 i, bool* live, u32* kind_at)
{
    const u32 group = i >> 5, bit = i & 31u;
    (*kind_at) = 24;
    if (group < 3) {
        (*live) = (mem_r32(fx + K_SPRAY + 4 * group) >> bit) & 1u;
        return fx + K_SPRAY + 12 + 896 * group + 28 * bit;
    }
    if (group < 13) {
        (*live) = (mem_r32(fx + K_MESHES + 4 * (group - 3)) >> bit) & 1u;
        return fx + K_MESHES + 40 + 896 * (group - 3) + 28 * bit;
    }
    (*kind_at) = 20;
    (*live) = (mem_r32(fx + K_LIGHTS) >> bit) & 1u;
    return fx + K_LIGHTS + 4 + 24 * bit;
}

static s32 turn(s32 d)
{ return ((d + 0x2000) & 0x3FFF) - 0x2000; }

typedef struct DryHw final {
    /* AC3_TODO: member function public: explicit DryHw(Hw& real) : real_(real) */
    /* AC3_TODO: member function u32 vsync(s32 mode) override */
    /* AC3_TODO: member function u32 get_rcnt(u32 spec) override */
    /* AC3_TODO: member function u32 reset_callback() override */
    /* AC3_TODO: member function u32 set_rcnt(u32, u32, u32) override */
    /* AC3_TODO: member function u32 start_rcnt(u32) override */
    /* AC3_TODO: member function u32 cd_init() override */
    /* AC3_TODO: member function u32 cd_both_discs() override */
    /* AC3_TODO: member function void cd_pack_follow(u32) override */
    /* AC3_TODO: member function void spu_init() override */
    /* AC3_TODO: member function u32 spu_set_reverb_mode_param(u32) override */
    /* AC3_TODO: member function u32 pad_start_com() override */
    /* AC3_TODO: member function u32 pad_enable_com(u32) override */
    /* AC3_TODO: member function void init_card(u32) override */
    /* AC3_TODO: member function u32 start_card() override */
    /* AC3_TODO: member function u32 dma_callback(u32, u32) override */
    /* AC3_TODO: member function void spu_set_reverb_attr(u32) override */
    /* AC3_TODO: member function void spu_start() override */
    /* AC3_TODO: member function void spu_quit() override */
    /* AC3_TODO: member function u32 spu_write0(u32) override */
    /* AC3_TODO: member function u32 stop_card() override */
    /* AC3_TODO: member function void deliver_event_hw(u32, u32) override */
    /* AC3_TODO: member function u32 vsync_callback(u32) override */
    /* AC3_TODO: member function u32 set_intr_mask(u32) override */
    /* AC3_TODO: member function void put_disp_env(u32) override */
    /* AC3_TODO: member function void put_draw_env(u32 env) override */
    /* AC3_TODO: member function void draw_otag(u32 ot) override */
    /* AC3_TODO: member function void clear_image(u32 rect, u32 r, u32 g, u32 b) override */
    /* AC3_TODO: member function void load_image(u32 rect, u32 src) override */
    /* AC3_TODO: member function void store_image(u32 rect, u32 dst) override */
    /* AC3_TODO: member function void move_image(u32 rect, u32 x, u32 y) override */
    /* AC3_TODO: member function void draw_prim(u32 prim) override */
    /* AC3_TODO: member function void reset_graph(u32) override */
    /* AC3_TODO: member function void set_disp_mask(u32) override */
    /* AC3_TODO: member function u32 pad_get_state(u32 port) override */
    /* AC3_TODO: member function u32 pad_info_mode(u32 port, u32 term, u32 offs) override */
    /* AC3_TODO: member function u32 pad_info_act(u32 port, u32 act, u32 term) override */
    /* AC3_TODO: member function u32 pad_chk_vsync() override */
    /* AC3_TODO: member function void spu_set_key(s32, u32) override */
    /* AC3_TODO: member function void spu_set_voice_attr(u32) override */
    /* AC3_TODO: member function void spu_set_common_attr(u32) override */
    /* AC3_TODO: member function void spu_get_all_keys_status(u32 out) override */
    /* AC3_TODO: member function u32 spu_set_transfer_mode(u32) override */
    /* AC3_TODO: member function u32 spu_set_transfer_start_addr(u32) override */
    /* AC3_TODO: member function u32 spu_write(u32, u32) override */
    /* AC3_TODO: member function u32 spu_is_transfer_completed(u32) override */
    /* AC3_TODO: member function u32 spu_set_reverb(s32) override */
    /* AC3_TODO: member function void spu_set_reverb_depth(u32) override */
    /* AC3_TODO: member function u32 spu_set_reverb_voice(s32, u32) override */
    /* AC3_TODO: member function u32 spu_clear_reverb_work_area(u32) override */
    /* AC3_TODO: member function u32 spu_read_decoded_data(u32, s32) override */
    /* AC3_TODO: member function u32 open_event(u32, u32, u32, u32) override */
    /* AC3_TODO: member function u32 close_event(u32) override */
    /* AC3_TODO: member function u32 enable_event(u32) override */
    /* AC3_TODO: member function u32 disable_event(u32) override */
    /* AC3_TODO: member function u32 test_event(u32) override */
    /* AC3_TODO: member function u32 enter_critical_section() override */
    /* AC3_TODO: member function u32 exit_critical_section() override */
    /* AC3_TODO: member function u32 card_info(u32) override */
    /* AC3_TODO: member function u32 card_load(u32) override */
    /* AC3_TODO: member function u32 card_clear(u32) override */
    /* AC3_TODO: member function u32 card_read(u32, u32, u32) override */
    /* AC3_TODO: member function u32 card_write(u32, u32, u32) override */
    /* AC3_TODO: member function u32 card_chan() override */
    /* AC3_TODO: member function u32 file_open(u32, u32) override */
    /* AC3_TODO: member function u32 file_close(u32) override */
    /* AC3_TODO: member function u32 file_lseek(u32, u32, u32) override */
    /* AC3_TODO: member function u32 file_read(u32, u32, u32) override */
    /* AC3_TODO: member function u32 file_write(u32, u32, u32) override */
    /* AC3_TODO: member function u32 first_file(u32, u32) override */
    /* AC3_TODO: member function u32 next_file(u32) override */
    /* AC3_TODO: member function u32 cd_control(u32, u32, u32) override */
    /* AC3_TODO: member function u32 cd_control_b(u32, u32, u32) override */
    /* AC3_TODO: member function u32 cd_control_f(u32, u32) override */
    /* AC3_TODO: member function u32 cd_sync(u32, u32) override */
    /* AC3_TODO: member function u32 cd_get_sector(u32, u32) override */
    /* AC3_TODO: member function u32 cd_ready_callback(u32) override */
    /* AC3_TODO: member function u32 cd_sync_callback(u32) override */
    /* AC3_TODO: member function u32 cd_data_callback(u32) override */
    /* AC3_TODO: member function u32 cd_search_file(u32, u32) override */
    /* AC3_TODO: member function s32 cd_pos_to_int(u32 loc) override */
    /* AC3_TODO: member function u32 cd_int_to_pos(s32 lba, u32 loc) override */
    /* AC3_TODO: member function u32 cd_read(u32, u32, u32) override */
    /* AC3_TODO: member function u32 cd_read_sync(u32, u32) override */
    /* AC3_TODO: member function u32 cd_reset(u32) override */
    /* AC3_TODO: member function u32 cd_mix(u32) override */
    /* AC3_TODO: member function u32 dec_dct_out_sync(u32) override */
    /* AC3_TODO: member function u32 dec_dct_reset(u32) override */
    /* AC3_TODO: member function u32 dec_dct_in(u32, u32) override */
    /* AC3_TODO: member function u32 dec_dct_out(u32, u32) override */
    /* AC3_TODO: member function u32 dec_dct_in_callback(u32) override */
    /* AC3_TODO: member function u32 dec_dct_out_callback(u32) override */
} DryHw final;

typedef struct Game {
    bool valid;
    u32 frame;
    u32 world;
    bool paused;
    u32 flags, mode, subject, target, director, shot, shots;
    s32 pos[3];
    s16 ang[3], off[3], look[3];
    s32 rel[3];
    s16 bars[4];
    struct Body { bool live;
    Body bodies[64], weapons[32];
    struct Segment { bool live, b[3];
    Segment segments[128];
    struct Trail { bool live;
    Trail trails[2][32];
    struct Mote { bool live, life;
    Mote motes[32 * 14];
} Game;

typedef struct Game {
    SmoothPose before, now;
    s32 moved[3];
    bool moved_known;
    bool cut;
    std::vector<u8> ram, scratch, keep_ram, keep_scratch;
    Gte gte;
    u32 sp, reg_s0, reg_ra, reg_s4, part_target, fn;
    bool have;
    bool warned;
} Game;

/* AC3_TODO: unparsed block */

void smooth_reset(void)
{
    if (!g_smooth) return;
    g_smooth->have = false;
    g_smooth->now.valid = g_smooth->before.valid = false;
    g_smooth->moved_known = false;
}

void smooth_read(SmoothPose* p)
{
    const u32 scene = mem_r32(G_SCENE), world = mem_r32(G_WORLD), v = mem_r32(world + 40);
    (*p).valid = true;
    (*p).frame = mem_r32(scene + 36);
    (*p).world = world;
    (*p).paused = (mem_r32(scene) & 0x20000000u) != 0;
    (*p).flags = mem_r32(v) & 0x13Fu;
    (*p).mode = mem_r32(v + 80);
    (*p).subject = mem_r32(v + 52);
    (*p).target = mem_r32(v + 192);
    (*p).director = mem_r32(K_DIRECTOR);
    (*p).shot = mem_r32(v + 236);
    (*p).shots = mem_r32(v + 240);
    for (u32 k = 0; k < 3; ++k) {
        (*p).pos[k] = mem_r32s(v + 4 + 4 * k);
        (*p).ang[k] = mem_r16s(v + 20 + 2 * k);
        (*p).off[k] = mem_r16s(v + 44 + 2 * k);
        (*p).look[k] = mem_r16s(v + 180 + 2 * k);
        (*p).rel[k] = mem_r32s(v + 56 + 4 * k);
    }
    for (u32 k = 0; k < 4; ++k) (*p).bars[k] = mem_r16s(world + 652 + 2 * k);
    for (u32 i = 0; i < 64; ++i) {
        g_SmoothPose::Body& b = (*p).bodies[i];
        const u32 e = slot(i);
        b.live = e >= 0x80000000u && e < 0x80200000u && (mem_r32(e) & 0x4000u);
        if (!b.live) continue;
        b.kind = mem_r8(e + 4) | (mem_r16(e + 72) << 8);
        for (u32 k = 0; k < 3; ++k) {
            b.pos[k] = mem_r32s(e + 8 + 4 * k);
            b.ang[k] = mem_r16s(e + 24 + 2 * k);
        }
    }
    const u32 weapons = mem_r32(G_WEAPONS);
    const bool armed = weapons >= 0x80000000u && weapons < 0x80200000u;
    const u32 live = armed ? mem_r32(weapons + K_LIVE_WEAPONS) : 0;
    for (u32 i = 0; i < 32; ++i) {
        g_SmoothPose::Body& b = (*p).weapons[i];
        b.live = (live >> i) & 1u;
        if (!b.live) continue;
        const u32 w = weapons + K_WEAPON_FIRST + K_WEAPON_BYTES * i;
        b.kind = mem_r8(w + 52);
        for (u32 k = 0; k < 3; ++k) {
            b.pos[k] = mem_r32s(w + 28 + 4 * k);
            b.ang[k] = mem_r16s(w + 44 + 2 * k);
        }
    }
    for (u32 i = 0; i < 128; ++i) {
        g_SmoothPose::Segment& s = (*p).segments[i];
        s.live = armed && ((mem_r32(weapons + K_SEGMENT_MASKS + 4 * (i >> 5)) >> (i & 31u)) & 1u);
        if (!s.live) continue;
        const u32 at = weapons + K_SEGMENTS + K_SEGMENT_BYTES * i;
        s.flags = mem_r32(at);
        for (u32 k = 0; k < 3; ++k) {
            s.a[k] = mem_r32s(at + 8 + 4 * k);
            s.b[k] = mem_r32s(at + 24 + 4 * k);
        }
    }
    const u32 pool = mem_r32(K_TRAILS);
    const bool trails = pool >= 0x80000000u && pool < 0x80200000u;
    for (u32 set = 0; set < 2; ++set) {
        const u32 base = pool + (set ? K_TRAIL_POOL_B : 0u);
        const u32 mask = trails ? mem_r32(base) : 0;
        for (u32 i = 0; i < 32; ++i) {
            g_SmoothPose::Trail& t = (*p).trails[set][i];
            const u32 ring = base + 4 + i * (set ? K_TRAIL_BYTES_B : K_TRAIL_BYTES_A);
            t.live = ((mask >> i) & 1u) && mem_r32s(ring) > mem_r32s(ring + 4);
            if (!t.live) continue;
            t.end = mem_r32s(ring);
            const u32 sample = ring + K_TRAIL_SAMPLES + (set ? 32u : 64u) * (((u32)(t.end - 1)) & 31u);
            for (u32 q = 0; q < (set ? 2u : 4u); ++q)
                for (u32 k = 0; k < 3; ++k) t.p[q][k] = mem_r32s(sample + 16 * q + 4 * k);
        }
    }
    const u32 fx = mem_r32(K_FX);
    const bool effects = fx >= 0x80000000u && fx < 0x801F0000u;
    for (u32 i = 0; i < K_MOTES; ++i) {
        g_SmoothPose::Mote& o = (*p).motes[i];
        o.live = false;
        if (!effects) continue;
        u32 kind_at = 0;
        const u32 at = mote(fx, i, &(o.live), &(kind_at));
        if (!o.live) continue;
        o.age = mem_r16s(at);
        o.life = mem_r16s(at + 2);
        o.kind = ((u16)(mem_r16(at + kind_at)));
        for (u32 k = 0; k < 3; ++k) o.pos[k] = mem_r32s(at + 4 + 4 * k);
    }
}

void smooth_capture(u32 fn)
{
    if (!false) {
        if (g_smooth) smooth_reset();
        return;
    }
    if (!g_smooth) g_smooth = new g_SmoothState;
    g_SmoothState& s = *g_smooth;
    const g_SmoothPose last = s.before;
    s.before = s.now;
    smooth_read(&(s.now));
    const g_SmoothPose& a = s.before;
    const g_SmoothPose& b = s.now;
    s.have = a.valid && b.frame == a.frame + 1 && b.world == a.world && !b.paused;
    s.cut = !s.have || a.flags != b.flags || a.mode != b.mode || a.subject != b.subject || a.target != b.target ||
            a.director != b.director || a.shot != b.shot || a.shots != b.shots;
    s32 moved[3];
    for (u32 k = 0; k < 3; ++k) moved[k] = ((s32)(((u32)(b.pos[k])) - ((u32)(a.pos[k]))));
    if (!s.cut) {
        const s32 kFar = 768 << 12, kJolt = 96 << 12;
        for (u32 k = 0; k < 3; ++k) {
            if (AC3_ABS(moved[k]) > kFar) s.cut = true;
            if (s.moved_known && AC3_ABS(moved[k] - s.moved[k]) > kJolt + AC3_ABS(s.moved[k])) s.cut = true;
        }
    }
    s.moved_known = s.have && !s.cut && last.valid;
    if (s.have)
        for (u32 k = 0; k < 3; ++k) s.moved[k] = moved[k];
    if (s.have && !s.cut) {
        s.ram.resize(Memory::kRamSize);
        s.scratch.resize(Memory::kScratchSize);
        memcpy(s.ram.data(), g_mem_ram, Memory::kRamSize);
        memcpy(s.scratch.data(), g_mem_scratch, Memory::kScratchSize);
        s.gte = g_gte;
        s.sp = g_ac3.sp;
        s.reg_s0 = g_ac3.saved_s0;
        s.reg_ra = g_ac3.saved_ra;
        s.reg_s4 = g_ac3.saved_s4;
        s.part_target = g_ac3.phase_fn;
        s.fn = fn;
    }
}

bool smooth_ready(void)
{
    return false && g_smooth && g_smooth->have && !g_smooth->cut &&
           mem_r32(mem_r32(G_SCENE) + 36) == g_smooth->now.frame + 1;
}

static s32 mix(s32 a, s32 b, double t)
{
    const s32 d = ((s32)(((u32)(b)) - ((u32)(a))));
    return ((s32)(((u32)(a)) + ((u32)(((s32)(lround(d * t)))))));
}

static bool near_enough(const s32 a[3], const s32 b[3], s32 limit)
{
    for (u32 k = 0; k < 3; ++k)
        if (AC3_ABS(((s32)(((u32)(b[k])) - ((u32)(a[k]))))) > limit) return false;
    return true;
}

static void mix_angles(const s16 a_in[3], const s16 b[3], double t, s16 out[3])
{
    s32 a[3] = {a_in[0], a_in[1], a_in[2]};
    if (AC3_ABS(turn(b[1] - a[1])) > 0x1000 && AC3_ABS(turn(b[2] - a[2])) > 0x1000) {
        a[0] = (a[0] >= 0 ? 0x2000 : -0x2000) - a[0];
        a[1] += 0x2000;
        a[2] += 0x2000;
    }
    s32 r[3];
    r[0] = a[0] + ((s32)(lround((b[0] - a[0]) * t)));
    for (u32 k = 1; k < 3; ++k) r[k] = a[k] + ((s32)(lround(turn(b[k] - a[k]) * t)));
    if (r[0] > 0x1000) {
        r[0] = 0x2000 - r[0];
        r[1] += 0x2000;
        r[2] += 0x2000;
    } else if (r[0] < -0x1000) {
        r[0] = -0x2000 - r[0];
        r[1] += 0x2000;
        r[2] += 0x2000;
    }
    out[0] = ((s16)(r[0]));
    for (u32 k = 1; k < 3; ++k) out[k] = ((s16)(turn(r[k])));
}

void smooth_blend(double t)
{
    const g_SmoothPose& a = g_smooth->before;
    const g_SmoothPose& b = g_smooth->now;
    const u32 world = mem_r32(G_WORLD), v = mem_r32(world + 40);
    const s32 kBodyFar = 1024 << 12;
    s16 ang[3];
    mix_angles(a.ang, b.ang, t, ang);
    for (u32 k = 0; k < 3; ++k) {
        mem_w32(v + 4 + 4 * k, ((u32)(mix(a.pos[k], b.pos[k], t))));
        mem_w16(v + 20 + 2 * k, ((u16)(ang[k])));
        mem_w16(v + 44 + 2 * k, ((u16)(mix(a.off[k], b.off[k], t))));
        mem_w16(v + 180 + 2 * k, ((u16)(mix(a.look[k], b.look[k], t))));
        mem_w32(v + 56 + 4 * k, ((u32)(mix(a.rel[k], b.rel[k], t))));
    }
    for (u32 k = 0; k < 4; ++k) mem_w16(world + 652 + 2 * k, ((u16)(mix(a.bars[k], b.bars[k], t))));
    for (u32 i = 0; i < 64; ++i) {
        const g_SmoothPose::Body& p = a.bodies[i];
        const g_SmoothPose::Body& q = b.bodies[i];
        if (!p.live || !q.live || p.kind != q.kind || !near_enough(p.pos, q.pos, kBodyFar)) continue;
        const u32 e = slot(i);
        mix_angles(p.ang, q.ang, t, ang);
        for (u32 k = 0; k < 3; ++k) {
            mem_w32(e + 8 + 4 * k, ((u32)(mix(p.pos[k], q.pos[k], t))));
            mem_w16(e + 24 + 2 * k, ((u16)(ang[k])));
        }
    }
    const u32 weapons = mem_r32(G_WEAPONS);
    for (u32 i = 0; i < 32; ++i) {
        const g_SmoothPose::Body& p = a.weapons[i];
        const g_SmoothPose::Body& q = b.weapons[i];
        if (!p.live || !q.live || p.kind != q.kind || !near_enough(p.pos, q.pos, kBodyFar)) continue;
        const u32 w = weapons + K_WEAPON_FIRST + K_WEAPON_BYTES * i;
        mix_angles(p.ang, q.ang, t, ang);
        for (u32 k = 0; k < 3; ++k) {
            mem_w32(w + 28 + 4 * k, ((u32)(mix(p.pos[k], q.pos[k], t))));
            mem_w16(w + 44 + 2 * k, ((u16)(ang[k])));
        }
    }
    for (u32 i = 0; i < 128; ++i) {
        const g_SmoothPose::Segment& p = a.segments[i];
        const g_SmoothPose::Segment& q = b.segments[i];
        if (!p.live || !q.live || p.flags != q.flags || !near_enough(p.a, q.a, kBodyFar) ||
            !near_enough(p.b, q.b, kBodyFar))
            continue;
        const u32 at = weapons + K_SEGMENTS + K_SEGMENT_BYTES * i;
        for (u32 k = 0; k < 3; ++k) {
            mem_w32(at + 8 + 4 * k, ((u32)(mix(p.a[k], q.a[k], t))));
            mem_w32(at + 24 + 4 * k, ((u32)(mix(p.b[k], q.b[k], t))));
        }
    }
    const u32 pool = mem_r32(K_TRAILS);
    for (u32 set = 0; set < 2; ++set) {
        const u32 base = pool + (set ? K_TRAIL_POOL_B : 0u);
        for (u32 i = 0; i < 32; ++i) {
            const g_SmoothPose::Trail& p = a.trails[set][i];
            const g_SmoothPose::Trail& q = b.trails[set][i];
            if (!p.live || !q.live || (q.end != p.end && q.end != p.end + 1)) continue;
            const u32 points = set ? 2u : 4u;
            bool near_by = true;
            for (u32 n = 0; n < points; ++n) near_by = near_by && near_enough(p.p[n], q.p[n], kBodyFar);
            if (!near_by) continue;
            const u32 ring = base + 4 + i * (set ? K_TRAIL_BYTES_B : K_TRAIL_BYTES_A);
            const u32 sample = ring + K_TRAIL_SAMPLES + (set ? 32u : 64u) * (((u32)(q.end - 1)) & 31u);
            for (u32 n = 0; n < points; ++n)
                for (u32 k = 0; k < 3; ++k) mem_w32(sample + 16 * n + 4 * k, ((u32)(mix(p.p[n][k], q.p[n][k], t))));
        }
    }
    const u32 fx = mem_r32(K_FX);
    for (u32 i = 0; i < K_MOTES; ++i) {
        const g_SmoothPose::Mote& p = a.motes[i];
        const g_SmoothPose::Mote& q = b.motes[i];
        if (!p.live || !q.live || p.kind != q.kind || p.life != q.life || q.age < p.age || q.age > p.age + 2 ||
            !near_enough(p.pos, q.pos, kBodyFar))
            continue;
        bool live = false;
        u32 kind_at = 0;
        const u32 at = mote(fx, i, &(live), &(kind_at));
        for (u32 k = 0; k < 3; ++k) mem_w32(at + 4 + 4 * k, ((u32)(mix(p.pos[k], q.pos[k], t))));
    }
}

bool smooth_draw(float t)
{
    if (!smooth_ready() || !PSX_HW_PRESENT) return false;
    g_SmoothState& s = *g_smooth;
    s.keep_ram.resize(Memory::kRamSize);
    s.keep_scratch.resize(Memory::kScratchSize);
    memcpy(s.keep_ram.data(), g_mem_ram, Memory::kRamSize);
    memcpy(s.keep_scratch.data(), g_mem_scratch, Memory::kScratchSize);
    const Gte keep_gte = g_gte;
    const u32 keep_sp = g_ac3.sp, keep_s0 = g_ac3.saved_s0, keep_ra = g_ac3.saved_ra, keep_s4 = g_ac3.saved_s4, keep_target = g_ac3.phase_fn;
    const u32 keep_result = g_ac3.phase_result, keep_unported = g_unported_hits;
    const bool keep_coverage = false;
    Hw* const keep_hw = PSX_HW_PRESENT;
    ScriptObserver* const keep_observer = NULL;
    SoundSink keep_sound =  AC3_TODO(std::move) (g_sound);
    const s32 keep_squeeze = g_gte_x_squeeze;

    memcpy(g_mem_ram, s.ram.data(), Memory::kRamSize);
    memcpy(g_mem_scratch, s.scratch.data(), Memory::kScratchSize);
    g_gte = s.gte;
    g_gte_precise = keep_gte.precise;
    g_ac3.sp = s.sp;
    g_ac3.saved_s0 = s.reg_s0;
    g_ac3.saved_ra = s.reg_ra;
    g_ac3.saved_s4 = s.reg_s4;
    g_ac3.phase_fn = s.part_target;
    false = false;
    NULL = NULL;
    g_sound = SoundSink{};
    DryHw dry(*keep_hw);
    PSX_HW_PRESENT = &dry;
    g_frame_fraction = AC3_CLAMP(t, 0.0f, 1.0f);

    const u32 scene = mem_r32(G_SCENE);
    const u32 drawn = mem_r32(scene + 4) & 1u, shown = drawn ^ 1u;
    mem_w32(scene + 4, shown);
    smooth_blend(g_frame_fraction);
    const u32 world = mem_r32(G_WORLD);
    view_matrices(mem_r32(world + 40), world + 44, world + 76);
    draw_passes();
    phase_leave(s.fn);
    const u32 sc = mem_r32(G_SCENE);
    mem_w32(sc + 20, overlay_packets(mem_r32(sc + 12), mem_r32(sc + 20)));
    const u32 buffers = mem_r32(K_DISP_BUFFERS);
    const u32 env = mem_r32(buffers + 4116u * shown);
    build_dr_env(env);
    mem_w32(env + 28, mem_r32(env + 28) | 0x00FFFFFFu);
    psx_put_draw_env(env);
    if (!(mem_r32(sc) & 4u)) psx_draw_otag(buffers + 4116u * drawn + 16);

    g_frame_fraction = 1.0f;
    PSX_HW_PRESENT = keep_hw;
    g_sound =  AC3_TODO(std::move) (keep_sound);
    NULL = keep_observer;
    false = keep_coverage;
    memcpy(g_mem_ram, s.keep_ram.data(), Memory::kRamSize);
    memcpy(g_mem_scratch, s.keep_scratch.data(), Memory::kScratchSize);
    g_gte = keep_gte;
    g_gte_x_squeeze = keep_squeeze;
    g_ac3.sp = keep_sp;
    g_ac3.saved_s0 = keep_s0;
    g_ac3.saved_ra = keep_ra;
    g_ac3.saved_s4 = keep_s4;
    g_ac3.phase_fn = keep_target;
    g_ac3.phase_result = keep_result;
    if (g_unported_hits != keep_unported && !s.warned) {
        s.warned = true;
        AC3_LOG_WARN("an in-between frame reached code not reimplemented yet");
    }
    g_unported_hits = keep_unported;
    return true;
}

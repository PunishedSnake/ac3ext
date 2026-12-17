/* Capture-only experiment. Never write blended values into the simulation
 * or start a second device field. Test builds exercise the 1/2 sample. */
#include "logic/port.h"
#include "logic/pose_pair.h"

#ifdef AC3_TEST_SCRIPT
/* step7.c appends or replaces the newest trail sample. Only the head
 * moves between poses. History and lifetime stay with the simulation. */
typedef struct {
    u32 ring, head;
    s32 xyz[4][3];
} TrailHead;

static void read_head(TrailHead *dst, u32 pool, unsigned slot, int aircraft)
{
    dst->ring = 0;
    if (!pool) return;
    const u32 id = mem_r8(pool + (aircraft ? 115240 : 73988) + slot);
    const u32 bank = pool + (aircraft ? 74020 : 0);
    if (id >= 32 || !(mem_r32(bank) & (1u << id))) return;
    const u32 ring = bank + 4 + id * (aircraft ? 1288 : 2312);
    const u32 head = mem_r32(ring);
    const u32 count = head - mem_r32(ring + 4);
    if (!count || count > 32) return;
    dst->ring = ring;
    dst->head = head;
    const u32 p = ring + 264 + ((head - 1) & 31) * (aircraft ? 32 : 64);
    for (unsigned j = 0; j < (aircraft ? 2u : 4u); ++j)
        for (unsigned k = 0; k < 3; ++k)
            dst->xyz[j][k] = mem_r32s(p + j * 16 + k * 4);
}

static unsigned blend_head(TrailHead *m, const TrailHead *a, const TrailHead *b,
                           u32 owner, unsigned points)
{
    m->ring = 0;
    if (!owner || !a->ring || a->ring != b->ring || b->head - a->head > 1) return 0;
    for (unsigned j = 0; j < points; ++j)
        for (unsigned k = 0; k < 3; ++k) {
            const s64 x = a->xyz[j][k], y = b->xyz[j][k];
            if (y - x > (768 << 12) || x - y > (768 << 12)) return 0;
            m->xyz[j][k] = (s32)((x + y) / 2);
        }
    m->head = b->head;
    m->ring = b->ring;
    return 1;
}

struct SmoothPose {
    TrailHead trails[64];
    u32 hidden, projection;
    u32 world, generation, tick, mode, subject, target;
    RenderPose camera, bodies[64], weapons[32];
};

static SmoothPose history[2], midpoint;
static unsigned newest, captured;
extern u32 psx_field_count(void);
static u32 first_field, remaining;
u32 g_shadow_mid, g_shadow_real, g_shadow_dropped;

/* Consume each scheduled sample at most once. Never schedule a late
 * midpoint after its endpoint. The callback has no device side effects. */
static const SmoothPose *shadow_next(u32 field)
{
    if (!remaining) return NULL;
    if (field == first_field) {
        if (remaining != 2) return NULL;
        remaining = 1;
        return &midpoint;
    }
    if (remaining == 2) ++g_shadow_dropped;
    remaining = 0;
    return &history[newest];
}

void smooth_shadow_field(u32 field)
{
    const SmoothPose *sample = shadow_next(field);
    if (sample == &midpoint) ++g_shadow_mid;
    else if (sample) ++g_shadow_real;
}
u32 g_pose_pairs, g_pose_cuts, g_pose_objects, g_pose_trails;

static void read_pose(RenderPose *p, u32 id, u32 pos, u32 rot)
{
    p->identity = id;
    p->model = 0;
    if (!id) return;
    for (int i = 0; i < 3; ++i) {
        p->xyz[i] = mem_r32s(pos + 4*i);
        p->rot[i] = mem_r16s(rot + 2*i);
    }
}

void smooth_read(SmoothPose *p)
{
    const u32 w = mem_r32(G_WORLD), v = mem_r32(w + 40);
    p->world = w;
    p->generation = g_map_generation;
    p->tick = mem_r32(w + 12);
    p->mode = mem_r32(v + 80);
    p->subject = mem_r32(v + 52);
    p->target = mem_r32(v + 200);
    p->hidden = mem_r32(v + 196);
    p->projection = mem_r16(v + 36);
    const u32 pool = mem_r32(G_TRAILS);
    read_pose(&p->camera, v, v + 4, v + 20);
    const u32 slots = mem_r32(G_SLOTS);
    for (unsigned i = 0; i < 64; ++i) {
        const u32 e = slots ? mem_r32(slots + 4*i) : 0;
        read_pose(&p->bodies[i], e && (mem_r16(e) & 0x4000) ? e : 0, e + 8, e + 24);
        if (p->bodies[i].identity) p->bodies[i].model = mem_r32(e + 4);
        if (i < 32) read_head(&p->trails[i + 32], p->bodies[i].identity ? pool : 0, i, 1);
    }
    const u32 weapons = mem_r32(G_WEAPONS), mask = weapons ? mem_r32(weapons + 5448) : 0;
    for (unsigned i = 0; i < 32; ++i) {
        const u32 e = weapons + 200 + 164*i;
        read_pose(&p->weapons[i], mask & (1u << i) ? e : 0, e + 28, e + 44);
        if (p->weapons[i].identity) p->weapons[i].model = mem_r8(e + 52);
        read_head(&p->trails[i], p->weapons[i].identity ? pool : 0, i, 0);
    }
}

void smooth_reset(void) { captured = remaining = 0; }
bool smooth_ready(void) { return captured == 2; }

void smooth_blend(double t)
{
    if (!smooth_ready() || t != 0.5) return;
    const SmoothPose *a = &history[newest ^ 1], *b = &history[newest];
    /* Copy metadata only. Invalid records keep zero identity/ring. */
    midpoint.world = b->world;
    midpoint.generation = b->generation;
    midpoint.tick = b->tick;
    midpoint.mode = b->mode;
    midpoint.subject = b->subject;
    midpoint.target = b->target;
    midpoint.hidden = b->hidden;
    unsigned count = 0, trails = 0;
    midpoint.projection = (a->projection + b->projection) / 2;
    for (int i = 0; i < 64; ++i) {
        RenderPose *m = &midpoint.bodies[i];
        m->identity = 0;
        count += pose_midpoint(m, &a->bodies[i], &b->bodies[i]);
    }
    for (int i = 0; i < 32; ++i) {
        RenderPose *m = &midpoint.weapons[i];
        m->identity = 0;
        count += pose_midpoint(m, &a->weapons[i], &b->weapons[i]);
        trails += blend_head(&midpoint.trails[i], &a->trails[i], &b->trails[i], m->identity, 4);
        trails += blend_head(&midpoint.trails[32+i], &a->trails[32+i], &b->trails[32+i],
                             midpoint.bodies[i].identity, 2);
    }
    g_pose_objects += count;
    g_pose_trails += trails;
}

void smooth_capture(u32 fn)
{
    if (fn != 0x80033EF0u || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {
        smooth_reset();
        return;
    }
    const u32 world = mem_r32(G_WORLD);
    if (!world || !mem_r32(world + 40)) { smooth_reset(); return; }
    const SmoothPose *a = &history[newest];
    newest ^= 1;
    SmoothPose *b = &history[newest];
    smooth_read(b);
    const u32 field = psx_field_count();
    const int on_time = field - first_field == 2 && !remaining;
    g_shadow_dropped += remaining;
    first_field = field;
    remaining = 1;
    if (!captured || !on_time || a->world != b->world || a->generation != b->generation ||
        a->tick + 1 != b->tick || a->mode != b->mode || a->subject != b->subject ||
        a->target != b->target || a->hidden != b->hidden ||
        !pose_midpoint(&midpoint.camera, &a->camera, &b->camera)) {
        captured = 1;
        ++g_pose_cuts;
        return;
    }
    remaining = 2;
    captured = 2;
    ++g_pose_pairs;
    smooth_blend(0.5);
}
#else
void smooth_capture(u32 fn) { (void)fn; }
void smooth_reset(void) {}
bool smooth_ready(void) { return false; }
void smooth_blend(double t) { (void)t; }
void smooth_read(SmoothPose *pose) { (void)pose; }
#endif

bool smooth_draw(float t) { (void)t; return false; }

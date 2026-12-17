/* Capture-only experiment. Never write blended values into the simulation
 * or start a second device field. Test builds exercise the 1/2 sample. */
#include "logic/port.h"
#include "logic/pose_pair.h"

#ifdef AC3_TEST_SCRIPT
struct SmoothPose {
    u32 world, generation, tick, mode, subject, target;
    RenderPose camera, bodies[64], weapons[32];
};

static SmoothPose history[2], midpoint;
static unsigned newest, captured;
u32 g_pose_pairs, g_pose_cuts, g_pose_objects;

static void read_pose(RenderPose *p, u32 id, u32 pos, u32 rot)
{
    p->identity = id;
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
    read_pose(&p->camera, v, v + 4, v + 20);
    const u32 slots = mem_r32(G_SLOTS);
    for (unsigned i = 0; i < 64; ++i) {
        const u32 e = slots ? mem_r32(slots + 4*i) : 0;
        read_pose(&p->bodies[i], e && (mem_r16(e) & 0x4000) ? e : 0, e + 8, e + 24);
    }
    const u32 weapons = mem_r32(G_WEAPONS), mask = weapons ? mem_r32(weapons + 5448) : 0;
    for (unsigned i = 0; i < 32; ++i) {
        const u32 e = weapons + 200 + 164*i;
        read_pose(&p->weapons[i], mask & (1u << i) ? e : 0, e + 28, e + 44);
    }
}

void smooth_reset(void) { captured = 0; }
bool smooth_ready(void) { return captured == 2; }

void smooth_blend(double t)
{
    if (!smooth_ready() || t != 0.5) return;
    const SmoothPose *a = &history[newest ^ 1], *b = &history[newest];
    unsigned count = 0;
    for (int i = 0; i < 64; ++i) {
        RenderPose *m = &midpoint.bodies[i];
        m->identity = 0;
        count += pose_midpoint(m, &a->bodies[i], &b->bodies[i]);
    }
    for (int i = 0; i < 32; ++i) {
        RenderPose *m = &midpoint.weapons[i];
        m->identity = 0;
        count += pose_midpoint(m, &a->weapons[i], &b->weapons[i]);
    }
    g_pose_objects += count;
}

void smooth_capture(u32 fn)
{
    if (fn != 0x80033EF0u || (mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) {
        smooth_reset();
        return;
    }
    const SmoothPose *a = &history[newest];
    newest ^= 1;
    SmoothPose *b = &history[newest];
    smooth_read(b);
    if (!captured || a->world != b->world || a->generation != b->generation ||
        a->tick + 1 != b->tick || a->mode != b->mode || a->subject != b->subject ||
        a->target != b->target || !pose_midpoint(&midpoint.camera, &a->camera, &b->camera)) {
        captured = 1;
        ++g_pose_cuts;
        return;
    }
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

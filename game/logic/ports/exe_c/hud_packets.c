/*
 * ports/exe_c/hud_packets.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/hud_packets.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"
#include "ac3/gs_rec.h"

#define K_COUNTS (0x800BD074u)
#define K_PACKETS (0x800BD078u)

#define K_SECONDARY_COLOR (0x800C6D68u)

#define K_VIEW_SCREEN (0x800C6D74u)
#define K_VIEW_DEPTH (0x800C6D78u)

/* Keep the double-buffered templates where the attitude and scale writers
 * patch them. Snapshot one ordered run after the last patch. The four
 * brackets have a separate insertion point and their internal links stay
 * intact. No template pointer survives into the display list. */
int g_hud_records = 1;
u32 g_hud_runs, g_hud_fallback, g_hud_bad;
extern int g_native_links, g_fx_records;

typedef struct { u16 offset; u8 stride, capacity; } HudGroup;
static const HudGroup groups[] = {
    {8,24,16}, {392,28,4}, {504,40,12}, {984,16,64},
    {2008,20,8}, {2168,40,1}, {2208,20,8}, {2368,20,1}
};

static int hud_shape(u32 p, u32 bytes)
{
    const u32 n = mem_r8(p + 3), op = mem_r8(p + 7);
    if (4 * (n + 1) != bytes) return 0;
    if (op == 0x5E) {
        if (n != 9 || mem_r32(p + 36) != 0x55555555u) return 0;
        for (u32 j = 3; j < 9; ++j)
            if ((mem_r32(p + 4*j) & 0xF000F000u) == 0x50005000u) return 0;
        return 1;
    }
    if (op == 0x42 || op == 0x52) return n == (op == 0x42 ? 3 : 4);
    if (op == 0xE1) return n == 1;
    if (op == 0x66) return n == 4;
    return (op == 0x26 && n == 7) || (op == 0x2A && n == 5) ||
           (op == 0x32 && n == 6) || (op == 0x2E && n == 9);
}

static void hud_emit(u32 p)
{
    const u32 op = mem_r8(p + 7);
    if (op >= 0x40 && op < 0x60) {
        const u32 step = op == 0x42 ? 4 : 8;
        for (u32 j = 0; j < (op == 0x5E ? 3u : 1u); ++j) {
            const u32 a = p + j * step;
            GsRec *r = gr_add();
            r->kind = GR_LINE;
            r->src = p & 0xFFFFFF;
            r->line.op = op & ~8u;
            r->line.rgb[0] = mem_r32(a + 4) & 0xFFFFFF;
            r->line.rgb[1] = step == 4 ? r->line.rgb[0] : mem_r32(a + 12) & 0xFFFFFF;
            r->line.xy[0] = mem_r32(a + 8);
            r->line.xy[1] = mem_r32(a + 8 + step);
        }
    } else {
        GsRec *r = gr_add();
        const uint32_t *words = (const uint32_t *)(g_mem_ram + (p & 0x1FFFFF) + 4);
        gs_rec_from_words(r, words);
        r->src = p & 0xFFFFFF;
#ifdef AC3_TEST_SCRIPT
        uint32_t w[16];
        const int n = r->kind == GR_POLY ? gs_poly_words(&r->poly, w) :
                      r->kind == GR_RECT ? gs_rect_words(&r->rect, w) : (w[0] = gs_state_word(r->state), 1);
        GsRec check = {0};
        if (n != mem_r8(p+3) || !gs_rec_from_words(&check, w) || !gs_rec_same(r, &check)) ++g_hud_bad;
#endif
    }
}

static int hud_run(u32 ot, u32 buffer, u32 counts, int brackets)
{
    const int ordered = g_ordered_queue && !g_native_links;
    if (!ordered && (!g_hud_records || !g_native_links || !g_fx_records)) return 0;
    if (ordered && (!mem_in_ram(ot,4) || ((ot&0x1fffff)-(buffer&0x1fffff))<0x9d4)) goto fallback;
    if ((buffer & 3) || !mem_in_ram(buffer, 0x9D4)) goto fallback;
    uint32_t order[GS_ORDER_MAX];
    u32 n = 0;
    if (brackets) {
        for (u32 i = 0; i < 4; ++i) {
            const u32 p = buffer + 2388 + 32*i;
            if ((!ordered && !hud_shape(p, 32)) || (i < 3 && (mem_r32(p) & 0xFFFFFF) != ((p+32) & 0xFFFFFF))) goto fallback;
            order[n++] = p;
        }
    } else {
        if (!ordered && !hud_shape(buffer, 8)) goto fallback;
        order[n++] = buffer;
        /* AddPrim prepends. Reverse both the groups and their members. */
        for (int i = AC3_COUNT(groups) - 1; i >= 0; --i) {
            const HudGroup g = groups[i];
            u32 count = mem_r32(counts + 8 + 4*i);
            if ((!i && count >= 16) || (i == 7 && count != 1)) continue;
            if (count > g.capacity) goto fallback;
            while (count) {
                const u32 p = buffer + g.offset + --count * g.stride;
                if (!ordered && !hud_shape(p, g.stride)) goto fallback;
                order[n++] = p;
            }
        }
    }
    if (ordered) {
        /* Publish once, after all counts are validated. Mirror the exact
         * prepends for replay and for edits that splice into a run. */
        if (!brackets)
            for (u32 i=1; i<n; ++i)
                mem_w32(order[i-1], (mem_r32(order[i-1]) & 0xff000000u) | (order[i] & 0xffffffu));
        ot_link_chain(ot,order[0],order[n-1]);
        display_ordered_run(order,n);
        ++g_hud_runs;
        return 1;
    }
    /* Reserve the node before writing any records so fallback is atomic. */
    const int32_t link = display_link_staged(ot, order[0], order[n-1]);
    if (link < 0) goto fallback;
    const u32 start = gr_pos();
    for (u32 i = 0; i < n; ++i) {
        hud_emit(order[i]);
        if (!brackets || i + 1 == n) mem_w32(order[i], mem_r32(order[i]) | 0xFFFFFFu);
    }
    display_staged_done(link, start);
    ++g_hud_runs;
    return 1;
fallback:
    ++g_hud_fallback;
    return 0;
}

/* 80063FCC */
u32 hud_packets_link(void)
{
    GUEST_FRAME(frame, 0x18);
    const u32 ot = mem_r32(mem_r32(G_WORLD) + 16);
    const u32 counts = mem_r32(K_COUNTS), buffer = mem_r32(K_PACKETS);
    if (!hud_run(ot, buffer, counts, 0)) {
        for (u32 i = 0; i < AC3_COUNT(groups); ++i) {
            const u32 count = mem_r32(counts + 8 + 4*i);
            if ((!i && count >= 16) || (i == 7 && count != 1)) continue;
            for (s32 j = 0; j < (s32)count; ++j)
                ot_link(ot, buffer + groups[i].offset + (u32)j * groups[i].stride);
        }
        ot_link(ot, buffer);
    }
    return mem_r32(ot);
}

/* 8006447C */
void hud_view_marker(u32 hud)
{
    
    GUEST_FRAME(frame, 0x78);
    const u32 matrix = FRAME_AT(frame, 0x10), controlMatrix = FRAME_AT(frame, 0x30);
    const u32 angles = FRAME_AT(frame, 0x50), forward = FRAME_AT(frame, 0x58), screen = FRAME_AT(frame, 0x60);
    const u32 fog = FRAME_AT(frame, 0x68), flag = FRAME_AT(frame, 0x6C);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    set_trans_matrix(matrix);
    mem_w16(forward, 0); mem_w16(forward + 2, 0); mem_w16(forward + 4, 256);
    rot_matrix_yxz_t(mem_r32(hud + 16), matrix);
    set_rot_matrix(matrix);
    const s32 depth = rot_trans_pers(forward, screen, fog, flag);
    mem_w32(K_VIEW_SCREEN, mem_r32(screen)); mem_w32(K_VIEW_DEPTH, ((u32)(depth)));
    mem_w16(angles, 0u - mem_r16(mem_r32(hud + 12)));
    mem_w16(angles + 4, 0);
    mem_w16(angles + 2, 0u - mem_r16(mem_r32(hud + 12) + 2));
    if (!mem_r16(angles) && !mem_r16(angles + 2)) return;
    rot_matrix_yxz_t(angles, controlMatrix);
    mul_matrix2(controlMatrix, matrix);
    set_rot_matrix(matrix);
    if (rot_trans_pers(forward, screen, fog, flag) <= 0) return;
    u32 packet = mem_r32(K_PACKETS) + 984 + 16 * mem_r32(mem_r32(K_COUNTS) + 20);
    for (u32 line = 0; line < 2; ++line) {
        for (u32 component = 0; component < 3; ++component) mem_w8(packet + 4 + component, mem_r8(K_SECONDARY_COLOR + component));
        if (!line) {
            mem_w16(packet + 8, mem_r16(screen) - 2u);
            const u32 counts = mem_r32(K_COUNTS);
            mem_w16(packet + 12, mem_r16(screen) + 2u);
            mem_w16(packet + 14, mem_r16(screen + 2)); mem_w16(packet + 10, mem_r16(screen + 2));
            mem_w32(counts + 20, mem_r32(counts + 20) + 1);
        } else {
            mem_w16(packet + 12, mem_r16(screen)); mem_w16(packet + 8, mem_r16(screen));
            const u32 counts = mem_r32(K_COUNTS);
            mem_w16(packet + 10, mem_r16(screen + 2) - 3u); mem_w16(packet + 14, mem_r16(screen + 2));
            mem_w32(counts + 20, mem_r32(counts + 20) + 1);
        }
        packet += 16;
    }
}

/* 800660F8 */
u32 hud_view_brackets(u32 hud)
{
    
    GUEST_FRAME(frame, 0x20);
    if (mem_r32s(K_VIEW_DEPTH) <= 0) return mem_r32(K_VIEW_DEPTH);
    const u32 angle = mem_r32(hud + 32) & 0x3FFFu;
    const s32 numerator = wrap_mul(((s32)(gte_cfc2(26))), mem_r16s(G_SIN_COS + 2 * angle));
    const s32 denominator = mem_r16s(G_SIN_COS + 2 * (angle + 0x1000));
    if (!denominator) unported(0x80066170u, "view bracket tangent division by zero");
    if (denominator == -1 && numerator == ((s32)(0x80000000u)))
        unported(0x80066188u, "view bracket tangent division overflow");
    const s32 spread = wrap_mul(((s32)(wrap_div(numerator, denominator).lo)), 3) >> 2;
    const u32 buffer = mem_r32(K_PACKETS), brackets = buffer + 2388;
    const s32 top = wrap_sub(mem_r16s(K_VIEW_SCREEN + 2), spread), left = wrap_sub(mem_r16s(K_VIEW_SCREEN), spread);
    mem_w16(brackets + 10, ((u32)(top))); mem_w16(brackets + 18, ((u32)(top)));
    mem_w16(brackets + 8, ((u32)(wrap_add(left, 19)))); mem_w16(brackets + 16, ((u32)(left)));
    mem_w16(brackets + 24, ((u32)(left))); mem_w16(brackets + 26, ((u32)(wrap_add(top, 20))));
    const s32 right = wrap_add(mem_r16s(K_VIEW_SCREEN), spread);
    mem_w16(brackets + 42, ((u32)(top))); mem_w16(brackets + 50, ((u32)(top)));
    mem_w16(brackets + 58, ((u32)(wrap_add(top, 20))));
    mem_w16(brackets + 40, ((u32)(wrap_sub(right, 19)))); mem_w16(brackets + 48, ((u32)(right))); mem_w16(brackets + 56, ((u32)(right)));
    const s32 bottomLeft = wrap_sub(mem_r16s(K_VIEW_SCREEN), spread), bottom = wrap_add(mem_r16s(K_VIEW_SCREEN + 2), spread);
    mem_w16(brackets + 72, ((u32)(wrap_add(bottomLeft, 19)))); mem_w16(brackets + 74, ((u32)(bottom)));
    mem_w16(brackets + 80, ((u32)(bottomLeft))); mem_w16(brackets + 82, ((u32)(bottom)));
    mem_w16(brackets + 88, ((u32)(bottomLeft))); mem_w16(brackets + 90, ((u32)(wrap_sub(bottom, 20))));
    const s32 bottomRight = wrap_add(mem_r16s(K_VIEW_SCREEN), spread);
    mem_w16(brackets + 106, ((u32)(bottom))); mem_w16(brackets + 114, ((u32)(bottom)));
    mem_w16(brackets + 104, ((u32)(wrap_sub(bottomRight, 19)))); mem_w16(brackets + 112, ((u32)(bottomRight)));
    mem_w16(brackets + 120, ((u32)(bottomRight))); mem_w16(brackets + 122, ((u32)(wrap_sub(bottom, 20))));
    const u32 world = mem_r32(G_WORLD);
    const u32 ot = mem_r32(world + 16);
    const u32 result = (mem_r32(ot) & 0xFF000000u) | (brackets & 0xFFFFFFu);
    if (!hud_run(ot, buffer, 0, 1)) ot_link_chain(ot, brackets, buffer + 2484);   /* (the brackets' chain after the world's top entry) */
    return result;
}

/* 80065D8C */
u32 hud_target_arrow(void)
{
    
    GUEST_FRAME(frame, 0x30);
    const u32 target = mem_r8(G_CURRENT_TARGET);
    if (target == 255) return 0;
    const u32 relation = mem_r32(0x800C6ED0u + 4 * target);
    if (!relation || !(mem_r32(relation) & 1)) return 0;
    const bool hasScreenPosition = (mem_r32(relation + 32) & 0x20000u) != 0;
    if (mem_r16s(relation + 24) < 1024 && !hasScreenPosition) return 0;
    if (hasScreenPosition) {
        const u32 mark = mem_r32(0x800C67A0u + 4 * target);
        if (!mark) return 0;
        const s32 x = mem_r16s(mark + 8) - 160, y = mem_r16s(mark + 10) - 120;
        if (square_root0(wrap_add(wrap_mul(x, x), wrap_mul(y, y))) < 64) return 0;
    }
    const u32 local = FRAME_AT(frame, 0x18), points = FRAME_AT(frame, 0x10);
    to_local(mem_r32(mem_r32(G_WORLD) + 40) + 4, slot(target) + 8, local);
    const s32 bearing = ratan2(mem_r32s(local), mem_r32s(local + 4));
    const s32 x = mem_r32s(local), y = mem_r32s(local + 4);
    const s32 radius = square_root0(wrap_add(wrap_mul(x, x), wrap_mul(y, y)));
    const u32 elevation = ((u32)(ratan2(radius, mem_r32s(local + 8))));
    const s32 height = mem_r16s(G_SIN_COS + (elevation & 0x7FFEu)) >> 9;
    mem_w16(points, 0); mem_w16(points + 2, ((u32)(height)));
    if (height < 6) mem_w16(points + 2, 6);
    const s32 halfWidth = AC3_MAX(3, 11 - (height >> 1));
    mem_w16(points + 4, ((u32)(halfWidth)));
    mem_w16(points + 8, ((u32)(-halfWidth)));
    const u32 angle = ((u32)(bearing)) & 0x3FFFu;
    const s32 sine = mem_r16s(G_SIN_COS + 2 * angle);
    const s32 cosine = mem_r16s(G_SIN_COS + 2 * (angle + 0x1000));
    mem_w16(points + 6, 0); mem_w16(points + 10, 0);
    const s32 originX = (wrap_mul(sine, 3) >> 10) + 160;
    const s32 originY = (wrap_mul(cosine, 3) >> 10) + 120;
    for (u32 i = 0; i < 3; ++i) {
        const u32 point = points + 4 * i;
        const s32 px = mem_r16s(point), py = mem_r16s(point + 2);
        const s32 rotatedX = wrap_add(wrap_mul(cosine, px), wrap_mul(sine, py)) >> 14;
        const s32 rotatedY = wrap_add(wrap_mul(-sine, px), wrap_mul(cosine, py)) >> 14;
        mem_w16(point, ((u32)(wrap_add(rotatedX, originX))));
        mem_w16(point + 2, ((u32)(wrap_add(rotatedY, originY))));
    }
    const u8 dim[3] = {((u8)(mem_r8(K_SECONDARY_COLOR) >> 2)),
        ((u8)(mem_r8(K_SECONDARY_COLOR + 1) >> 2)), ((u8)(mem_r8(K_SECONDARY_COLOR + 2) >> 2))};
    const u32 packet = mem_r32(K_PACKETS) + 2168 + 40 * mem_r32(mem_r32(K_COUNTS) + 28);
    for (u32 component = 0; component < 3; ++component) mem_w8(packet + 4 + component, dim[component]);
    mem_w8(packet + 12, mem_r8(K_SECONDARY_COLOR)); mem_w8(packet + 13, mem_r8(K_SECONDARY_COLOR + 1));
    const u8 blue = mem_r8(K_SECONDARY_COLOR + 2);
    for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 offset = ((const u32[]){20u, 28u})[_i2]; for (u32 component = 0; component < 3; ++component) mem_w8(packet + offset + component, dim[component]); }
    mem_w8(packet + 14, blue);
    const u32 baseRight = mem_r32(points + 4);
    mem_w32(packet + 8, baseRight); mem_w32(packet + 16, mem_r32(points));
    const u32 baseLeft = mem_r32(points + 8);
    mem_w32(packet + 32, baseRight); mem_w32(packet + 24, baseLeft);
    const u32 counts = mem_r32(K_COUNTS);
    mem_w32(counts + 28, mem_r32(counts + 28) + 1);
    return 0;
}

/* 800662B4 */
u32 gun_ring_update(void)
{
    
    GUEST_FRAME(frame, 0x80);
    const u32 ring = 0x800C79C8u, headAddress = 0x800BD070u, tailAddress = 0x800BD071u;
    const u32 player = slot(0), matrix = FRAME_AT(frame, 0x10), forward = FRAME_AT(frame, 0x30), rotated = FRAME_AT(frame, 0x40);
    rot_matrix_yxz(player + 24, matrix);
    set_rot_matrix(matrix);
    mem_w32(forward, 0); mem_w32(forward + 4, 0); mem_w32(forward + 8, 22544384);
    apply_rot_matrix_lv(forward, rotated);
    if (!(mem_r32(mem_r32(G_SCENE)) & 0x20000000u)) mem_w8(headAddress, mem_r8(headAddress) + 1u);
    if (mem_r8(headAddress) >= 32) mem_w8(headAddress, 0);
    const u32 head = mem_r8(headAddress), position = ring + 16 * head;
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w32(position + 4 * axis, mem_r32(player + 8 + 4 * axis) + mem_r32(rotated + 4 * axis) + 32u * mem_r32(player + 56 + 4 * axis));
    const u32 relation = mem_r32(0x800C6ED0u + 4 * mem_r8(G_CURRENT_TARGET));
    if (!relation) return 1;
    const s32 numerator = ((s32)(mem_r32(relation + 4) << 5)), denominator = mem_r32s(G_FAR_DIST);
    if (!denominator) unported(0x800663FCu, "gun ring range division by zero");
    if (denominator == -1 && numerator == ((s32)(0x80000000u)))
        unported(0x80066414u, "gun ring range division overflow");
    const s32 delay = AC3_MIN(31, ((s32)(wrap_div(numerator, denominator).lo)));
    const u32 halfDelay = ((u32)(delay >> 1));
    const u32 textureOffset = (halfDelay & 3) + ((halfDelay & 12) << 4);
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40);
    mem_w8(tailAddress, (head - ((u32)(delay))) & 31);
    rot_matrix_yxz_t(view + 20, matrix);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    const u32 delayedPosition = ring + 16 * mem_r8(tailAddress), point = FRAME_AT(frame, 0x50), screen = FRAME_AT(frame, 0x58);
    for (u32 axis = 0; axis < 3; ++axis)
        mem_w16(point + 2 * axis, ((u32)(wrap_sub(mem_r32s(delayedPosition + 4 * axis), mem_r32s(view + 4 + 4 * axis)) >> 12)));
    set_rot_matrix(matrix); set_trans_matrix(matrix);
    rot_trans_pers(point, screen, FRAME_AT(frame, 0x60), FRAME_AT(frame, 0x64));
    if (mem_r32s(FRAME_AT(frame, 0x64)) < 0 || !(mem_r32(relation) & 0x20)) return 0;
    const u32 packet = mem_r32(K_PACKETS) + 2368;
    mem_w8(packet + 4, mem_r8(K_SECONDARY_COLOR + 3)); mem_w8(packet + 5, mem_r8(K_SECONDARY_COLOR + 4));
    const u8 blue = mem_r8(K_SECONDARY_COLOR + 5);
    mem_w16(packet + 14, textureOffset + 0x7E18); mem_w8(packet + 6, blue);
    mem_w16(packet + 8, mem_r16(screen) - 10u);
    const u32 counts = mem_r32(K_COUNTS);
    mem_w16(packet + 10, mem_r16(screen + 2) - 10u);
    const u32 count = mem_r32(counts + 36) + 1;
    mem_w32(counts + 36, count);
    return count;
}

/* 80066A74 */
u32 hud_ballistic_ticks(s32 height, s32 velocity)
{
    
    s32 travelled = 0;
    u32 ticks = 0;
    while (travelled < height) {
        velocity = wrap_add(velocity, 669);
        travelled = wrap_add(travelled, velocity);
        ++ticks;
    }
    return ticks;
}

/* 80066590 */
u32 hud_impact_cue(u32 hud)
{
    
    GUEST_FRAME(frame, 0x70);
    const u32 player = slot(0), target = mem_r8(G_CURRENT_TARGET), scene = mem_r32(G_SCENE);
    s32 height = mem_r32s(hud + 44);
    if (target != 255 && (mem_r16s(scene + 908) == 13 || !(mem_r32(G_SLOT_FLAGS + 4 * target) & 0x400u))) {
        const s32 targetHeight = mem_r32s(slot(target) + 12);
        if (targetHeight >= mem_r32s(player + 12)) height = targetHeight;
    }
    const s32 playerHeight = mem_r32s(player + 12), verticalVelocity = mem_r32s(player + 60);
    const u32 ticks = hud_ballistic_ticks(playerHeight < height ? wrap_sub(height, playerHeight) : 0, wrap_add(verticalVelocity, verticalVelocity >> 1));
    const bool straightVelocity = mem_r8(scene + 938) == 9 || (target_is_lockable() && mem_r8(mem_r32(G_SCENE) + 939) == 9);
    const s32 vx = mem_r32s(player + 56), vz = mem_r32s(player + 64);
    const s32 dx = wrap_mul(straightVelocity ? vx : wrap_add(vx, vx >> 1), ((s32)(ticks)));
    mem_w32(FRAME_AT(frame, 0x40), ((u32)(dx)));
    const s32 dz = wrap_mul(straightVelocity ? vz : wrap_add(vz, vz >> 1), ((s32)(ticks)));
    mem_w32(FRAME_AT(frame, 0x48), ((u32)(dz)));
    const u32 view = mem_r32(mem_r32(G_WORLD) + 40), point = FRAME_AT(frame, 0x10), screen = FRAME_AT(frame, 0x18), matrix = FRAME_AT(frame, 0x20);
    mem_w16(point, ((u32)(wrap_sub(wrap_add(mem_r32s(player + 8), dx), mem_r32s(view + 4)) >> 12)));
    mem_w16(point + 2, ((u32)(wrap_sub(height, mem_r32s(view + 8)) >> 12)));
    mem_w16(point + 4, ((u32)(wrap_sub(wrap_add(mem_r32s(player + 16), dz), mem_r32s(view + 12)) >> 12)));
    rot_matrix_yxz_t(view + 20, matrix);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    set_rot_matrix(matrix); set_trans_matrix(matrix);
    rot_trans_pers(point, screen, FRAME_AT(frame, 0x50), FRAME_AT(frame, 0x54));
    u32 packet = mem_r32(K_PACKETS) + 984 + 16 * mem_r32(mem_r32(K_COUNTS) + 20), result = 0;
    /* the marker: an X and a diamond, as line offsets x0, y0, x1, y1 */
    static const s32 lines[6][4] = { {-10, -10, 10, 10}, {-10, 10, 10, -10},
        {0, -6, 6, 0}, {6, 0, 0, 6}, {0, 6, -6, 0}, {-6, 0, 0, -6} };
    for (size_t _i3 = 0; _i3 < AC3_COUNT(lines); ++_i3) { const s32 *line = lines[_i3]; 
        for (u32 component = 0; component < 3; ++component) mem_w8(packet + 4 + component, mem_r8(K_SECONDARY_COLOR + component));
        mem_w16(packet + 8, mem_r16(screen) + ((u32)(line[0])));
        mem_w16(packet + 10, mem_r16(screen + 2) + ((u32)(line[1])));
        const u32 endX = mem_r16(screen) + ((u32)(line[2]));
        mem_w16(packet + 12, endX);
        const u32 counts = mem_r32(K_COUNTS);
        mem_w16(packet + 14, mem_r16(screen + 2) + ((u32)(line[3])));
        result = mem_r32(counts + 20) + 1; mem_w32(counts + 20, result);
        packet += 16;
     }
    return result;
}

/* 80063E4C */
u32 hud_markers(u32 hud)
{
    
    GUEST_FRAME(frame, 0x20);
    hud_buffers_begin();
    if (mem_r32(mem_r32(hud + 52) + 80) & 0x401u) {
        hud_attitude_if_tilted(hud); hud_horizontal_marks();
        const u32 projectionDistance = read_geom_screen();
        hud_view_marker(hud); hud_pitch_ladder(hud);
        set_geom_screen(120); hud_compass(hud); set_geom_screen(((s32)(projectionDistance)));
        hud_view_brackets(hud);
    }
    if (mem_r32(mem_r32(G_WORLD) + 4) & 4u) {
        const u32 target = mem_r8(G_CURRENT_TARGET);
        hud_target_arrow();
        if (target != 255 && !(mem_r32(slot(target)) & 0x40u)) gun_ring_update();
        if (mem_r8(0x800C6D70u) == 1) hud_impact_cue(hud);
    }
    return hud_packets_link();
}

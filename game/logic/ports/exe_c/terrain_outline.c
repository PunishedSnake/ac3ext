/*
 * ports/exe_c/terrain_outline.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/terrain_outline.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_LOWER_PLANE (-3000)

#define K_GROUND_HITS (0xF00u)
#define K_LOWER_HITS (0xF000u)

#define K_TILE_ORIGIN_X (0x800BD068u)
#define K_TILE_ORIGIN_Z (0x800BD06Cu)

#define K_WIDEST_FAR (29500)

/* Four corner indices into an array (C has no array assignment). */
static void set4(u32 out[4], u32 a, u32 b, u32 c, u32 d)
{
    out[0] = a; out[1] = b; out[2] = c; out[3] = d;
}



static s32 s_outline_squeeze = 0x10000;
static u32 outline_build(u32 viewport, u32 position, u32 angles, u32 outline);

/* 8005F90C. Widescreen: the outline is built from unsqueezed projections. */
u32 terrain_outline_build(u32 viewport, u32 position, u32 angles, u32 outline)
{
    s_outline_squeeze = g_gte_x_squeeze;
    g_gte_x_squeeze = 0x10000;
    const u32 r = outline_build(viewport, position, angles, outline);
    g_gte_x_squeeze = s_outline_squeeze;
    return r;
}

static u32 outline_build(u32 viewport, u32 position, u32 angles, u32 outline)
{
    
    GUEST_FRAME(frame, 0x3D0);
    const u32 points = FRAME_AT(frame, 0x10), compact = FRAME_AT(frame, 0x190);
    const u32 selected = FRAME_AT(frame, 0x1D0), corners = FRAME_AT(frame, 0x1F0), horizon = FRAME_AT(frame, 0x210);
    const u32 rotation = FRAME_AT(frame, 0x230), inverse = FRAME_AT(frame, 0x250), projectionMatrix = FRAME_AT(frame, 0x270);
    const u32 camera = FRAME_AT(frame, 0x290), screens = FRAME_AT(frame, 0x2A0);
    const u32 order = FRAME_AT(frame, 0x2C0), spare = FRAME_AT(frame, 0x2D0), others = FRAME_AT(frame, 0x2E0);
    const u32 groundCompact = FRAME_AT(frame, 0x2E8), resultPoints = FRAME_AT(frame, 0x318);
    const u32 flag = FRAME_AT(frame, 0x388), fog = FRAME_AT(frame, 0x38C);
    u32 point(u32 index) { return points + 16u * index; }
    void select(u32 slot, u32 index) { mem_w32(selected + 4u * slot, index); }
    u32 indexAt(u32 list, u32 index) { return mem_r32(list + 4u * index); }
    void copyWords(u32 source, u32 dest, u32 count) {
        for (u32 i = 0; i < count; ++i) mem_w32(dest + 4 * i, mem_r32(source + 4 * i));
    }
    mem_w32(FRAME_AT(frame, 0x3D0), viewport); mem_w32(FRAME_AT(frame, 0x3D8), angles); mem_w32(FRAME_AT(frame, 0x3DC), outline);
    mem_w32(outline + 24, 0);
    const s32 projection = ((s32)(read_geom_screen()));
    mem_w32(FRAME_AT(frame, 0x394), ((u32)(projection)));
    s32 halfWidth = mem_r16s(viewport + 4) >> 1;
    s32 halfHeight = mem_r16s(viewport + 6) >> 1;
    if (g_terrain_widen != 1.0f) {
        halfWidth = ((s32)(((float)(halfWidth)) * g_terrain_widen));
        halfHeight = ((s32)(((float)(halfHeight)) * g_terrain_widen));
    }
    s32 far = 32767;
    /* Widescreen: the outline is built from unsqueezed projections against a
     * screen 4/3 as wide; past a width the far distance is pulled in so the
     * frustum's far corners stay inside the terrain the game keeps loaded. */
    const s32 squeeze = s_outline_squeeze;
    if ((squeeze != 0x10000 || g_terrain_widen > 1.0f) && squeeze > 0 && projection > 0) {
        halfWidth = (s32)((s64)halfWidth * 65536 / squeeze);
        const s32 wide = AC3_MAX(halfWidth, halfHeight) * 32767 / projection;
        if (wide > 29500) far = (s32)(32767LL * 29500 / wide);
    }
    g_terrain_far = far;
    u32 extent(s32 half, u32 zeroAddress, u32 overflowAddress) {
        const s32 product = half * far;
        if (!projection) unported(zeroAddress, "terrain frustum division by zero");
        if (projection == -1 && ((u32)(product)) == 0x80000000u)
            unported(overflowAddress, "terrain frustum division overflow");
        return wrap_div(product, projection).lo;
    }
    const u32 width = extent(halfWidth, 0x8005F990u, 0x8005F9A8u);
    for (u32 axis = 0; axis < 3; ++axis) {
        const u32 value = ((u32)(mem_r32s(position + 4 * axis) >> 12));
        mem_w32(camera + 4 * axis, value); mem_w32(outline + 4 * axis, value);
    }
    mem_w32(FRAME_AT(frame, 0x390), camera);
    mem_w16(outline + 16, mem_r16(angles)); mem_w16(outline + 18, mem_r16(angles + 2));
    mem_w32(FRAME_AT(frame, 0x3A0), 0xC0);
    const u32 height = extent(halfHeight, 0x8005FA44u, 0x8005FA5Cu);
    mem_w32(FRAME_AT(frame, 0x3A4), 0x80); mem_w16(outline + 20, mem_r16(angles + 4));
    const s32 cameraY = mem_r32s(camera + 4);
    const bool belowSea = cameraY < K_LOWER_PLANE;
    mem_w32(FRAME_AT(frame, 0x398), belowSea);
    mem_w16(corners + 2, 0); mem_w16(corners, mem_r16(angles)); mem_w16(corners + 4, mem_r16(angles + 4));
    rot_matrix_yxz_gte(corners, rotation); transpose_matrix(rotation, inverse);
    for (size_t _i1 = 0; _i1 < 2; ++_i1) { const u32 matrix = ((const u32[]){rotation, inverse})[_i1]; 
        mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
     }
    for (u32 i = 0; i < 4; ++i) mem_w16(corners + 8 * i + 4, ((u32)(far)));
    for (u32 i = 0; i < 4; ++i) mem_w16(corners + 8 * i, (i == 0 || i == 3) ? 0u - width : width);
    for (u32 i = 0; i < 4; ++i) mem_w16(corners + 8 * i + 2, i < 2 ? 0u - height : height);
    set_rot_matrix(rotation); set_trans_matrix(rotation);
    for (u32 i = 0; i < 4; ++i) rot_trans(corners + 8 * i, point(i), flag);
    copyWords(0x800B2BF8u, projectionMatrix, 8);
    select(0, 0xFFFFFFFFu); select(2, ((u32)(outline_min_x(points, 4))));
    select(5, ((u32)(outline_max_x(points, 4))));
    u32 hits = 15, selection = 0x25;
    bool hit(u32 plane, u32 index) { return (hits & (plane << (index & 31))) != 0; }
    for (u32 i = 0; i < 4; ++i) {
        if (clip_segment_height(camera, point(i), 0, point(8 + i))) hits |= 0x100u << i;
        if (clip_segment_height(camera, point(i), K_LOWER_PLANE, point(12 + i))) hits |= 0x1000u << i;
        mem_w32(FRAME_AT(frame, 0x3A0), 0xD0 + 16 * i); mem_w32(FRAME_AT(frame, 0x3A4), 0x90 + 16 * i);
    }
    for (u32 plane = 0; plane < 2; ++plane) {
        if (!(hits & (plane ? K_LOWER_HITS : K_GROUND_HITS))) continue;
        set_rot_matrix(projectionMatrix); set_trans_matrix(projectionMatrix);
        for (u32 i = 0; i < 4; ++i) project_rotated(point(8 + 4 * plane + i), screens + 16 * plane + 4 * i);
        for (u32 i = 0; i < 4; ++i) {
            const u32 dest = point(16 + 4 * plane + i), screen = screens + 16 * plane + 4 * i;
            mem_w32(dest + 4, 0); mem_w32(dest, ((u32)(mem_r16s(screen))));
            mem_w32(dest + 8, ((u32)(mem_r16s(screen + 2))));
        }
    }
    if (belowSea && !(hits & (K_GROUND_HITS | K_LOWER_HITS))) return 0;
    for (u32 i = 0; i < 4; ++i) {
        mem_w16(corners + 8 * i, (i & 1) ? 32767 : 0x8000);
        mem_w16(corners + 8 * i + 4, ((u32)(far)));
        mem_w16(corners + 8 * i + 2, 0u - ((u32)(cameraY)) + (i < 2 ? 0u : ((u32)(K_LOWER_PLANE))));
    }
    set_rot_matrix(inverse);
    for (u32 i = 0; i < 4; ++i) {
        if (i == 3) mem_w32(FRAME_AT(frame, 0x39C), horizon + 24);
        rot_trans_pers(corners + 8 * i, horizon + 8 * i, fog, flag);
    }
    set_rot_matrix(rotation);
    for (u32 plane = 0; plane < 2; ++plane) {
        const u32 left = horizon + 16 * plane, right = left + 8;
        if (!clip_screen_line(left, right, halfWidth, halfHeight)) continue;
        mem_w16(left + 4, ((u32)(far))); mem_w16(right + 4, ((u32)(far)));
        unproject_rotated(left, point(4 + 2 * plane), projection);
        unproject_rotated(right, point(5 + 2 * plane), projection);
        hits |= plane ? 0xC0 : 0x30;
        if (!plane) {
            selection |= 0x18; select(3, 4); select(4, 5);
        } else {
            if (!(selection & 8) || mem_r32s(point(6)) < mem_r32s(point(4))) { select(3, 6); selection |= 8; }
            if (!(selection & 16) || mem_r32s(point(5)) < mem_r32s(point(7))) { select(4, 7); selection |= 16; }
        }
    }
    const bool fullPlane = (hits & K_GROUND_HITS) == K_GROUND_HITS ||
        ((hits & K_LOWER_HITS) == K_LOWER_HITS && cameraY != (belowSea ? 0 : K_LOWER_PLANE));
    if (!fullPlane && belowSea) {
        selection &= ~1u;
        u32 count = 0, last = 0;
        for (u32 i = 0; i < 4; ++i) if (hit(0x1000, i)) {
            last = i + 12; mem_w32(order + 4 * count, last);
            copyWords(point(last), compact + 16 * count, 3); ++count;
        }
        if (count == 1) {
            if (selection & 8) selection &= ~4u;
            if (selection & 16) selection &= ~32u;
            selection |= 1; select(0, indexAt(order, 0));
        } else if (count == 2 || count == 3) {
            const u32 maximum = ((u32)(outline_max_x(compact, ((s32)(count)))));
            const u32 minimum = ((u32)(outline_min_x(compact, ((s32)(count)))));
            const u32 left = indexAt(order, minimum), right = indexAt(order, maximum);
            select(1, left); select(6, right); selection |= 0x42;
            if (count == 3) {
                for (u32 i = 0; i < 3; ++i) if (i != minimum && i != maximum) { last = i; break; }
                select(0, indexAt(order, last)); selection |= 1;
                if (hit(0x100, left - 12)) { select(2, left - 4); selection |= 4; }
                if (hit(0x100, right - 12)) { select(5, right - 4); selection |= 32; }
            }
        } else if (count == 4) {
            const u32 maximum = ((u32)(outline_max_x(compact, 4)));
            const u32 minimum = ((u32)(outline_min_x(compact, 4)));
            u32 n = 0;
            for (u32 i = 0; i < 4; ++i) if (i != minimum && i != maximum) mem_w32(others + 4 * n++, i);
            const u32 a = indexAt(others, 0), b = indexAt(others, 1);
            const bool opposite = AC3_ABS(((s32)(minimum)) - ((s32)(maximum))) == 2;
            u32 sorted[4];
            if (opposite) {
                const bool bFirst = mem_r32s(compact + 16 * b + 8) < mem_r32s(compact + 16 * a + 8);
                set4(sorted, indexAt(order, bFirst ? b : a), indexAt(order, minimum), indexAt(order, bFirst ? a : b), indexAt(order, maximum));
            } else {
                const bool bLow = mem_r32s(compact + 16 * b) < mem_r32s(compact + 16 * a);
                const u32 low = bLow ? b : a, high = bLow ? a : b;
                if (mem_r32s(point(high) + 8) < mem_r32s(point(maximum) + 8)) set4(sorted, low, minimum, maximum, high);
                else set4(sorted, minimum, low, high, maximum);
            }
            for (u32 i = 0; i < 4; ++i) mem_w32(spare + 4 * i, sorted[i]);
            const u32 slots[4] = {1, 2, 5, 6};
            for (u32 i = 0; i < 4; ++i) {
                const u32 index = indexAt(spare, i), value = indexAt(order, index);
                select(slots[i], hit(0x100, index) ? value - 4 : value);
            }
            selection = (selection | 0x66) & ~0x18u;
            for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 slot = ((const u32[]){2u, 5u})[_i2]; 
                const u32 index = indexAt(selected, slot);
                if (hit(0x100, index)) select(slot, index + 8);
             }
        }
    } else if (!fullPlane) {
        u32 count = 0;
        for (u32 i = 0; i < 4; ++i) if (hit(0x100, i)) {
            mem_w32(order + 4 * count, i + 8); copyWords(point(i + 8), groundCompact + 16 * count, 4); ++count;
        }
        if (count >= 3) {
            const u32 minimum = ((u32)(outline_min_x(groundCompact, ((s32)(count)))));
            const u32 maximum = ((u32)(outline_max_x(groundCompact, ((s32)(count)))));
            select(2, indexAt(order, minimum)); select(5, indexAt(order, maximum));
        }
    } else {
        u32 minimum = 0, maximum = 0, planes = 0;
        if ((hits & K_LOWER_HITS) == K_LOWER_HITS) {
            minimum = ((u32)(outline_min_x(point(12), 4)));
            maximum = ((u32)(outline_max_x(point(12), 4))); planes = 2;
        }
        if ((hits & K_GROUND_HITS) == K_GROUND_HITS) {
            minimum = ((u32)(outline_min_x(point(8), 4)));
            maximum = ((u32)(outline_max_x(point(8), 4))); planes |= 1;
        }
        u32 n = 0;
        for (u32 i = 0; i < 4; ++i) if (i != minimum && i != maximum) mem_w32(spare + 4 * n++, i);
        const u32 a = indexAt(spare, 0), b = indexAt(spare, 1);
        const bool opposite = AC3_ABS(((s32)(minimum)) - ((s32)(maximum))) == 2;
        u32 sorted[4];
        if (opposite) {
            const bool bFirst = mem_r32s(point(b) + 8) < mem_r32s(point(a) + 8);
            set4(sorted, bFirst ? b : a, minimum, bFirst ? a : b, maximum);
        } else {
            const bool bLow = mem_r32s(point(b)) < mem_r32s(point(a));
            const u32 low = bLow ? b : a, high = bLow ? a : b;
            if (mem_r32s(point(high) + 8) < mem_r32s(point(maximum) + 8)) set4(sorted, low, minimum, maximum, high);
                else set4(sorted, minimum, low, high, maximum);
        }
        for (u32 i = 0; i < 4; ++i) mem_w32(order + 4 * i, sorted[i]);
        if (outline_same_facing(points, 4)) {
            for (u32 i = 0; i < 4; ++i) {
                const u32 index = indexAt(order, i);
                select(i, index + (belowSea ? (hit(0x100, index) ? 8 : 0) : (mem_r16s(outline + 16) > 0 ? 12 : 8)));
            }
            selection = 15;
        } else if (belowSea || cameraY == K_LOWER_PLANE) {
            select(0, indexAt(order, 0) + 12);
            if (opposite) {
                for (u32 i = 1; i < 4; ++i) select(i, indexAt(order, i) + 8);
                selection = 15;
            } else {
                for (u32 i = 0; i < 4; ++i) select(i + 1, indexAt(order, i) + 8);
                select(5, indexAt(order, 3) + 12); selection = 63;
            }
        } else {
            select(0, 0xFFFFFFFFu);
            for (u32 i = 0; i < 4; ++i) select(i + 1, indexAt(order, i) + ((planes & 2) ? 12 : 8));
            selection = 31;
        }
    }
    mem_w16(corners, 0); mem_w16(corners + 4, 0); mem_w16(corners + 2, mem_r16(angles + 2));
    rot_matrix_yxz_gte(corners, rotation); set_rot_matrix(rotation);
    s32 minX = INT32_MAX, minZ = minX;
    for (u32 slot = 0; slot < 7; ++slot) if (selection & (1u << slot)) {
        const u32 count = mem_r32(outline + 24), dest = resultPoints + 16 * count;
        const s32 index = mem_r32s(selected + 4 * slot);
        if (index < 0) { mem_w32(dest + 8, 0); mem_w32(dest, 0); }
        else {
            copyWords(point(((u32)(index))), order, 3); apply_rot_matrix_lv(order, compact);
            mem_w32(dest, mem_r32(compact)); mem_w32(dest + 8, mem_r32(compact + 8));
        }
        minX = AC3_MIN(minX, mem_r32s(dest)); minZ = AC3_MIN(minZ, mem_r32s(dest + 8));
        mem_w32(outline + 24, count + 1);
    }
    u32 result = mem_r32(outline + 24);
    for (s32 i = 0; i < mem_r32s(outline + 24); ++i) {
        const u32 dest = resultPoints + 16 * ((u32)(i));
        mem_w32(dest, mem_r32(dest) - 32768u - ((u32)(minX)));
        mem_w32(dest + 8, mem_r32(dest + 8) - 32768u - ((u32)(minZ)));
        for (u32 axis = 0; axis < 3; ++axis)
            mem_w32(dest + 4 * axis, ((u32)(AC3_CLAMP(mem_r32s(dest + 4 * axis), -32768, 32767))));
        mem_w16(outline + 28 + 4 * ((u32)(i)), mem_r16(dest));
        mem_w16(outline + 30 + 4 * ((u32)(i)), mem_r16(dest + 8));
        result = i + 1 < mem_r32s(outline + 24);
    }
    mem_w32(K_TILE_ORIGIN_X, ((u32)(minX))); mem_w32(K_TILE_ORIGIN_Z, ((u32)(minZ)));
    return result;
}

/* 80061614 */
u32 terrain_outline(u32 position, u32 angles, u32 viewport, u32 outline)
{
    
    GUEST_FRAME(frame, 0x18);
    terrain_outline_build(viewport, position, angles, outline);
    for (s32 i = 0; i < mem_r32s(outline + 24); ++i) {
        const u32 polygon = outline + 4 * ((u32)(i)), vertex = outline + 8 * ((u32)(i));
        mem_w16(vertex + 0xE0, mem_r16(polygon + 28));
        mem_w16(vertex + 0xE2, 0u - mem_r16(outline + 4));
        mem_w16(vertex + 0xE4, mem_r16(polygon + 30));
    }
    terrain_outline_place(outline);
    return terrain_outline_grid(outline);
}

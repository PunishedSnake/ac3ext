/*
 * ports/o2_c/hangar_tunnel.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/hangar_tunnel.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_HANGAR (0x80112DA8u)

#define K_DISPLAY (0x800BCE48u)

#define K_ANGLES (0x80)
#define K_POSITIONS (0x84)
#define K_RING_VERTICES (0x104)

#define K_CURRENT_XY (4)
#define K_CURRENT_DEPTH (0x84)
#define K_CURRENT_FOG (0x104)

#define K_RING_MATRIX (0x1BC)
#define K_VIEW_MATRIX (0x1DC)

#define K_SEGMENT_LENGTH (390)

static bool outsideScreen(u32 a, u32 b, u32 c, u32 d)
{
    const u32 points[] = {a, b, c, d};
    bool left = true, right = true, above = true, below = true;
    for (size_t _i1 = 0; _i1 < AC3_COUNT(points); ++_i1) { u32 point = (points)[_i1]; 
        const s32 x = mem_r16s(point), y = mem_r16s(point + 2);
        left &= x < 0; right &= x > 320;
        above &= y < 0; below &= y > 480;
     }
    return left || right || above || below;
}

/* 800FF4EC */
u32 o2_hangar_tunnel_camera(u32 hangar, u32 view)
{
    
    GUEST_FRAME(frame, 56);
    s32 speed = ((s32)(mem_r32(hangar + 12) & 511)) - 256;
    if (speed < 0) speed = -speed;
    speed += 128;
    const s32 accumulated = ((s16)(mem_r16(hangar + 0x72) + speed));
    const s32 advanced = accumulated / K_SEGMENT_LENGTH;
    mem_w16(hangar + 0x70, speed);
    mem_w16(hangar + 0x74, advanced);
    mem_w16(hangar + 0x72, accumulated - advanced * K_SEGMENT_LENGTH);
    if (advanced) {
        mem_w32(hangar + 0x7C, (mem_r32(hangar + 0x7C) + ((u32)(advanced))) & 7);
        const u32 tunnelState = mem_r32(hangar + 0x14), starState = mem_r32(hangar + 0x18);
        if (tunnelState == 1 || tunnelState == 3) mem_w32(hangar + 0x20, mem_r32(hangar + 0x20) + advanced);
        if (starState == 1 || starState == 3) mem_w32(hangar + 0x24, mem_r32(hangar + 0x24) + advanced);
        const u32 angles = mem_r32(hangar + K_ANGLES), positions = mem_r32(hangar + K_POSITIONS);
        const u32 anchorX = mem_r32(positions + 62 * 16), anchorY = mem_r32(positions + 62 * 16 + 4),
                  anchorZ = mem_r32(positions + 62 * 16 + 8);
        for (s32 sample = 63; sample >= advanced; --sample) {
            const u32 priorAngle = angles + ((u32)(sample - 1)) * 8;
            const u32 angle0 = mem_r32(priorAngle), angle1 = mem_r32(priorAngle + 4);
            mem_w32(priorAngle + 8, angle0); mem_w32(priorAngle + 12, angle1);
            const u32 priorPosition = positions + ((u32)(sample - 1)) * 16;
            const u32 x = mem_r32(priorPosition), y = mem_r32(priorPosition + 4), z = mem_r32(priorPosition + 8);
            mem_w32(priorPosition + 16, x - anchorX);
            mem_w32(priorPosition + 20, y - anchorY);
            mem_w32(priorPosition + 24, z - anchorZ);
        }
        const u32 newAngles = mem_r32(hangar + K_ANGLES), newPositions = mem_r32(hangar + K_POSITIONS);
        s32 pathAngle = mem_r16s(hangar + 0x6C) + 1;
        gte_mtc2(0, 0); gte_mtc2(1, K_SEGMENT_LENGTH);
        s32 remaining = advanced;
        do {
            const s32 sine = rsin(pathAngle * 16);
            const u32 angle = newAngles + ((u32)(remaining - 1)) * 8;
            mem_w16(angle, sine >> 6); mem_w16(angle + 2, sine >> 5); mem_w16(angle + 4, 0);
            rot_matrix_gte(angle + 8, view + K_RING_MATRIX);
            for (u32 word = 0; word < 5; ++word) gte_ctc2(word, mem_r32(view + K_RING_MATRIX + 4 * word));
            const u32 prior = newPositions + ((u32)(remaining)) * 16;
            for (u32 component = 0; component < 3; ++component) gte_ctc2(5 + component, mem_r32(prior + 4 * component));
            --remaining;
            gte_op(0x480012u);
            const u32 position = newPositions + ((u32)(remaining)) * 16;
            for (u32 component = 0; component < 3; ++component) mem_w32(position + 4 * component, gte_mfc2(25 + component));
            ++pathAngle;
        } while (remaining > 0);
        mem_w16(hangar + 0x6C, pathAngle - 1);
    }
    const s32 distance = mem_r16s(hangar + 0x72);
    const u32 positions = mem_r32(hangar + K_POSITIONS);
    const s32 dx = wrap_sub(mem_r32s(positions + 62 * 16), mem_r32s(positions + 63 * 16));
    const s32 dy = wrap_sub(mem_r32s(positions + 62 * 16 + 4), mem_r32s(positions + 63 * 16 + 4));
    const s32 dz = wrap_sub(mem_r32s(positions + 62 * 16 + 8), mem_r32s(positions + 63 * 16 + 8));
    gte_mtc2(8, (distance * 4096) / K_SEGMENT_LENGTH);
    gte_mtc2(9, dx); gte_mtc2(10, dy); gte_mtc2(11, dz);
    mem_w16(view + 0x198, 0); mem_w16(hangar + 0x8C, 0);
    gte_op(0x198003Du);
    const u32 cameraX = gte_mfc2(25), cameraY = gte_mfc2(26), cameraZ = gte_mfc2(27);
    const u32 behind = mem_r32(hangar + K_POSITIONS);
    for (u32 component = 0; component < 3; ++component) {
        gte_mtc2(9 + component, mem_r32(behind + 42 * 16 + 4 * component));
        gte_ctc2(21 + component, mem_r32(behind + 43 * 16 + 4 * component));
    }
    mem_w32(hangar + 0x90, cameraX); mem_w32(hangar + 0x94, cameraY);
    gte_op(0x980011u);
    mem_w32(hangar + 0x98, cameraZ);
    const u32 camera[] = {cameraX, cameraY, cameraZ};
    for (u32 component = 0; component < 3; ++component) {
        mem_w32(hangar + 0x60 + 4 * component, 0u - camera[component]);
        mem_w32(view + 0x1AC + 4 * component, 0u - camera[component]);
    }
    const s32 lookX = wrap_sub(gte_mfc2(25), cameraX), lookY = wrap_sub(gte_mfc2(26), cameraY),
              lookZ = wrap_sub(gte_mfc2(27), cameraZ);
    const u32 pitch = ratan2_lib(lookY, lookZ);
    mem_w16(view + 0x194, pitch); mem_w16(hangar + 0x88, pitch);
    const u32 yaw = ratan2_lib(lookX, lookZ);
    mem_w16(view + 0x196, yaw); mem_w16(hangar + 0x8A, yaw);
    rot_matrix(view + 0x194, hangar + 0x4C);
    transpose_matrix(hangar + 0x4C, hangar + 0x2C);
    apply_matrix_lv(hangar + 0x2C, view + 0x1AC, view + 0x1AC);
    const u32 x = mem_r32(view + 0x1AC), y = mem_r32(view + 0x1B0), z = mem_r32(view + 0x1B4);
    mem_w32(hangar + 0x40, x); mem_w32(hangar + 0xA0, x);
    mem_w32(hangar + 0x44, y); mem_w32(hangar + 0xA4, y);
    mem_w32(hangar + 0x48, z); mem_w32(hangar + 0xA8, z);
    return z;
}

void o2_hangar_project_ring(u32 hangar, u32 view, u32 section, bool bend)
{
    for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(view + K_VIEW_MATRIX + 4 * word));
    for (u32 first = 0; first < 16; first += 3) {
        const u32 count = first == 15 ? 1 : 3;
        for (u32 vertex = 0; vertex < count; ++vertex) {
            const u32 point = mem_r32(hangar + K_RING_VERTICES) + 8 * (first + vertex);
            if (bend) {
                const s32 time = mem_r32s(hangar + 0x20), segment = ((s32)(section)) - 1;
                const u32 state = mem_r32(hangar + 0x14);
                if (time / 8 == segment) {
                    const s32 extent = wrap_sub(7, wrap_sub(time, ((u32)(segment)) * 8));
                    mem_w16(point + 4, state == 1 ? wrap_mul(extent, 25000) / 64 : 0);
                } else if (time / 8 == ((s32)(section))) {
                    const s32 reverse = wrap_neg(time), fraction = reverse % 8;
                    mem_w16(point + 4, state == 3 ? wrap_mul(fraction, 25000) / 64 : 0);
                }
            }
            gte_mtc2(2 * vertex, mem_r32(point));
            gte_mtc2(2 * vertex + 1, mem_r32(point + 4));
        }
        gte_op(count == 1 ? 0x180001u : 0x280030u);
        for (u32 vertex = 0; vertex < count; ++vertex)
            mem_w32(view + K_CURRENT_XY + 4 * (first + vertex), gte_mfc2(count == 1 ? 14 : 12 + vertex));
        for (u32 vertex = 0; vertex < count; ++vertex)
            mem_w32(view + K_CURRENT_DEPTH + 4 * (first + vertex), gte_mfc2(count == 1 ? 19 : 17 + vertex));
        const u32 fog = gte_mfc2(count == 1 ? 24 : 8);
        for (u32 vertex = count; vertex > 0; --vertex) mem_w32(view + K_CURRENT_FOG + 4 * (first + vertex - 1), fog);
    }
}

/* 800FF95C */
u32 o2_hangar_tunnel_draw(u32 hangar, u32 view, u32 packet)
{
    
    GUEST_FRAME(frame, 72);
    const u32 textureX = mem_r16(hangar + 0xB0), textureY = mem_r16(hangar + 0xB2);
    const u32 v = 224 - ((mem_r32(hangar + 0x7C) << 2) & 31), ot = mem_r32(hangar + 8);
    mem_w32(FRAME_AT(frame, 16), textureX); mem_w32(FRAME_AT(frame, 20), textureY);
    mem_w32(FRAME_AT(frame, 24), v); mem_w32(FRAME_AT(frame, 28), ot);
    for (u32 section = 0; section < 7; ++section) {
        rot_matrix_gte(mem_r32(mem_r32(K_HANGAR) + K_ANGLES) + section * 64, view + K_RING_MATRIX);
        trans_matrix(view + K_RING_MATRIX, mem_r32(hangar + K_POSITIONS) + section * 128);
        comp_matrix(hangar + 0x2C, view + K_RING_MATRIX, view + K_VIEW_MATRIX);
        o2_hangar_project_ring(hangar, view, section, true);
        if (section) {
            for (u32 colour = 21; colour <= 23; ++colour) gte_ctc2(colour, 2048);
            for (u32 face = 0; face < 16; ++face) {
                const s32 state = mem_r32s(hangar + 0x14), time = mem_r32s(hangar + 0x20) / 8,
                          segment = ((s32)(section)) - 1;
                if ((state == 1 && time < segment) || (state == 3 && segment < time)) break;
                const u32 next = (face + 1) & 15;
                const u32 previous = view + 0x44 + 4 * face, previousNext = view + 0x44 + 4 * next;
                const u32 current = view + 4 + 4 * face, currentNext = view + 4 + 4 * next;
                if (outsideScreen(previous, previousNext, current, currentNext)) continue;
                const u32 a = mem_r32(previous), c = mem_r32(current), d = mem_r32(currentNext);
                gte_mtc2(12, a); gte_mtc2(13, c); gte_mtc2(14, d);
                mem_w32(packet + 8, a); mem_w32(packet + 24, c);
                gte_op(0x1400006u);
                mem_w32(packet + 4, 0x2C838383u);
                mem_w32(packet + 32, d); mem_w32(packet + 16, mem_r32(previousNext));
                if (((s32)(gte_mfc2(24))) < 0) continue;
                mem_w32(packet + 12, (v << 8) | (textureY << 16));
                mem_w32(packet + 20, (v << 8) | (textureX << 16) | 31);
                mem_w32(packet + 28, (v + 31) << 8); mem_w32(packet + 36, ((v + 31) << 8) | 31);
                s32 depth = mem_r32s(view + 0xC4 + 4 * face) >> 8;
                if (depth >= 256) depth = 255;
                const u32 bucket = ot + ((u32)(depth)) * 4;
                mem_w32(packet, mem_r32(bucket) | 0x09000000u);
                mem_w32(bucket, packet & 0x00FFFFFFu);
                packet += 40;
            }
            const u32 upload = packet;
            mem_w32(upload, 0x0C000000u); mem_w32(upload + 4, 0xA0000000u);
            mem_w32(upload + 48, 0x01000000u);
            mem_w32(upload + 12, 0x00010010u); mem_w32(upload + 8, 0x00D103F0u);
            const u32 display = mem_r32(K_DISPLAY);
            for (u32 component = 0; component < 3; ++component) gte_ctc2(21 + component, mem_r8(display + 16 + component) << 4);
            packet += 52;
            for (u32 colour = 0; colour < 16; ++colour) {
                gte_mtc2(28, mem_r16s(hangar + 0xBC + 2 * colour));
                gte_mtc2(8, mem_r32(view + K_CURRENT_FOG));
                gte_op(0x980011u);
                mem_w16(upload + 16 + 2 * colour, gte_mfc2(29));
            }
            s32 depth = (mem_r32s(view + 0xC4) >> 8) + 5;
            if (depth >= 256) depth = 255;
            const u32 bucket = ot + ((u32)(depth)) * 4;
            mem_w32(upload, (mem_r32(upload) & 0xFF000000u) | (mem_r32(bucket) & 0x00FFFFFFu));
            mem_w32(bucket, (mem_r32(bucket) & 0xFF000000u) | (upload & 0x00FFFFFFu));
        }
        for (u32 vertex = 0; vertex < 16; ++vertex) {
            const u32 point = view + 4 * vertex;
            const u32 xy = mem_r32(point + 4), depth = mem_r32(point + 0x84), fog = mem_r32(point + 0x104);
            mem_w32(point + 0x44, xy); mem_w32(point + 0xC4, depth); mem_w32(point + 0x144, fog);
        }
    }
    return packet;
}

/* 80100304 */
u32 o2_hangar_lights_draw(u32 hangar, u32 view, u32 packet)
{
    
    GUEST_FRAME(frame, 64);
    const u32 textureX = mem_r16(hangar + 0xB0), textureY = mem_r16(hangar + 0xB2),
              scroll = (mem_r32(hangar + 0x7C) & 7) * 4, ot = mem_r32(hangar + 8);
    mem_w32(FRAME_AT(frame, 16), textureX); mem_w32(FRAME_AT(frame, 20), scroll);
    for (u32 band = 0; band < 16; ++band) {
        rot_matrix_gte(mem_r32(hangar + K_ANGLES) + (48 + band) * 8, view + K_RING_MATRIX);
        trans_matrix(view + K_RING_MATRIX, mem_r32(hangar + K_POSITIONS) + (48 + band) * 16);
        comp_matrix(hangar + 0x2C, view + K_RING_MATRIX, view + K_VIEW_MATRIX);
        o2_hangar_project_ring(hangar, view, band, false);
        if (band) {
            for (u32 colour = 21; colour <= 23; ++colour) gte_ctc2(colour, 2048);
            const u32 v = (((band - 1) & 7) * 4 - scroll) & 31;
            for (u32 face = 0; face < 16; ++face) {
                const u32 state = mem_r32(hangar + 0x14);
                const s32 time = wrap_sub(mem_r32(hangar + 0x20), 48);
                if ((state == 1 && time < ((s32)(band))) || (state == 3 && ((s32)(band)) < time)) break;
                const u32 next = (face + 1) & 15;
                const u32 previous = view + 0x44 + 4 * face, previousNext = view + 0x44 + 4 * next;
                const u32 current = view + 4 + 4 * face, currentNext = view + 4 + 4 * next;
                if (outsideScreen(previous, previousNext, current, currentNext)) continue;
                mem_w32(packet + 8, mem_r32(previous)); mem_w32(packet + 16, mem_r32(previousNext));
                const u32 c = mem_r32(current), d = mem_r32(currentNext);
                mem_w32(packet + 4, 0x2C838383u);
                mem_w32(packet + 12, ((v + 192) << 8) | (textureY << 16));
                mem_w32(packet + 28, (v + 199) << 8); mem_w32(packet + 36, ((v + 199) << 8) | 31);
                mem_w32(packet + 20, ((v + 192) << 8) | (textureX << 16) | 31);
                mem_w32(packet + 24, c); mem_w32(packet + 32, d);
                s32 depth = mem_r32s(view + 0xC4 + 4 * face) >> 8;
                if (depth >= 256) depth = 255;
                const u32 bucket = ot + ((u32)(depth)) * 4;
                mem_w32(packet, mem_r32(bucket) | 0x09000000u); mem_w32(bucket, packet & 0x00FFFFFFu);
                packet += 40;
            }
        }
        for (u32 vertex = 0; vertex < 16; ++vertex) {
            const u32 point = view + 4 * vertex;
            const u32 xy = mem_r32(point + 4), depth = mem_r32(point + 0x84), fog = mem_r32(point + 0x104);
            mem_w32(point + 0x44, xy); mem_w32(point + 0x144, fog); mem_w32(point + 0xC4, depth);
        }
    }
    return packet;
}

/* 80100B94 */
u32 o2_hangar_stars_draw(u32 hangar, u32 view, u32 packet)
{
    
    GUEST_FRAME(frame, 64);
    const s32 advanced = mem_r16s(hangar + 0x74);
    const u32 ot = mem_r32(hangar + 8);
    mem_w32(FRAME_AT(frame, 16), ot);
    if (advanced) {
        for (u32 star = 0; star < 48; ++star) {
            const u32 index = mem_r32(hangar + 0xDC) + 2 * star;
            s32 segment = mem_r16s(index) + advanced;
            if (segment >= 62) segment %= 62;
            mem_w16(index, segment);
        }
    }
    const u32 display = mem_r32(K_DISPLAY);
    for (u32 component = 0; component < 3; ++component) gte_ctc2(21 + component, mem_r8(display + 16 + component) << 4);
    gte_mtc2(6, 0x2CB4B4B4u);
    mem_w32(FRAME_AT(frame, 20), view + 4);
    for (u32 star = 0; star < 48; ++star) {
        const u32 state = mem_r32(hangar + 0x18);
        const s32 segment = mem_r16s(mem_r32(hangar + 0xDC) + 2 * star), timer = mem_r32s(hangar + 0x24);
        if ((state == 1 && timer < segment) || (state == 3 && segment < timer)) continue;
        const u32 current = mem_r32(K_HANGAR);
        rot_matrix(current + 0x88, view + 0x44);
        trans_matrix(view + 0x44, mem_r32(mem_r32(K_HANGAR) + 0xE0) + 16 * star);
        const s32 index = mem_r16s(mem_r32(hangar + 0xDC) + 2 * star);
        rot_matrix(mem_r32(hangar + K_ANGLES) + ((u32)(index)) * 8, view + 0x64);
        trans_matrix(view + 0x64, mem_r32(hangar + K_POSITIONS) + ((u32)(index)) * 16);
        comp_matrix(view + 0x64, view + 0x44, view + 4);
        comp_matrix(hangar + 0x2C, view + 4, view + 0x24);
        for (u32 word = 0; word < 8; ++word) gte_ctc2(word, mem_r32(view + 0x24 + 4 * word));
        gte_mtc2(0, 0); gte_mtc2(1, 0);
        gte_op(0x180001u);
        mem_w32(packet + 20, 0x000FE02Fu);
        mem_w16(packet + 28, 0xEF20); mem_w32(packet + 12, 0x343FE020u); mem_w16(packet + 36, 0xEF2F);
        const s32 depth = ((s32)(gte_mfc2(19)));
        mem_w32(view + 0xA0, gte_mfc2(14));
        if (depth <= 0) continue;
        gte_op(0x780010u);
        s32 size = 64000 / depth;
        if (size < 2) size = 2;
        const s32 left = mem_r16s(view + 0xA0) - size / 4, right = left + size / 2;
        const s32 top = mem_r16s(view + 0xA2) - size / 2, bottom = top + size;
        mem_w32(view, depth >> 8);
        if (right < 0 || left > 320 || bottom < 0 || top > 480) continue;
        mem_w32(packet + 16, (((u32)(top)) << 16) | ((u32)(right)));
        mem_w32(packet + 8, (((u32)(top)) << 16) | ((u32)(left)));
        mem_w32(packet + 24, (((u32)(bottom)) << 16) | ((u32)(left)));
        mem_w32(packet + 32, (((u32)(bottom)) << 16) | ((u32)(right)));
        mem_w32(packet + 4, gte_mfc2(22));
        s32 bucketIndex = mem_r32s(view);
        if (bucketIndex >= 256) bucketIndex = 255;
        const u32 bucket = ot + ((u32)(bucketIndex)) * 4;
        mem_w32(packet, mem_r32(bucket) | 0x09000000u); mem_w32(bucket, packet & 0x00FFFFFFu);
        packet += 40;
    }
    if (mem_r32(hangar + 0x18) == 1 && mem_r32s(hangar + 0x24) >= 64) {
        mem_w32(hangar + 0x24, 0); mem_w32(hangar + 0x18, 2);
    }
    if (mem_r32(hangar + 0x18) == 3 && mem_r32s(hangar + 0x24) >= 64) {
        mem_w32(hangar + 0x24, 0); mem_w32(hangar + 0x18, 0);
    }
    return packet;
}

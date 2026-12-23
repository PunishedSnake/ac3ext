/*
 * ports/exe_c/hud_scales.c - the compass and the pitch ladder.
 * 80064D98..800657B0 of the original.
 */
#include "logic/ports/exe_c/hud_markers.h"

#define K_COMPASS_LETTERS (0x800B2C38u)
#define K_GLYPH_WIDTHS (0x800BCDD4u)

#define K_SCALE_SCRATCH (0x1F800000u)

/* 80065598 */
static void hud_compass_label(u32 hud, u32 heading);
void hud_compass(u32 hud)
{
    
    GUEST_FRAME(frame, 0x58);
    const u32 matrix = FRAME_AT(frame, 0x10), fog = FRAME_AT(frame, 0x30), flag = FRAME_AT(frame, 0x34);
    rot_matrix_yxz_t(mem_r32(mem_r32(G_WORLD) + 40) + 20, matrix);
    set_rot_matrix(matrix);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    set_trans_matrix(matrix);
    const u32 pitch = (0u - ((u32)(mem_r16s(mem_r32(hud + 8))))) & 0x3FFFu;
    const s32 height = (3 * (mem_r16s(G_SIN_COS + 2 * pitch) >> 2)) / 4;
    mem_w16(K_SCALE_SCRATCH + 2, ((u32)(height)));
    mem_w16(K_SCALE_SCRATCH, 0); mem_w16(K_SCALE_SCRATCH + 4, 2048);
    rot_trans_pers(K_SCALE_SCRATCH, K_SCALE_SCRATCH + 36, fog, flag);
    /* A corner behind the eye or past the GTE's range has no place on the
     * screen, only the edge its numbers stopped at. The game kept that as
     * the next line's start: a line across the whole picture, which the
     * PS1's GPU did not draw because it was longer than 1023 pixels. In 16:9
     * the GTE's X is squeezed and it was not: the green line through the
     * compass when the cockpit's nose left the horizon. */
    bool from = mem_r32s(flag) >= 0;
    for (u32 heading = 512; heading <= 16384; heading += 512) {
        const u32 angle = heading & 0x3FFFu;
        mem_w16(K_SCALE_SCRATCH, ((u32)(mem_r16s(G_SIN_COS + 2 * angle) >> 3)));
        mem_w16(K_SCALE_SCRATCH + 4, ((u32)(mem_r16s(G_SIN_COS + 2 * (angle + 0x1000)) >> 3)));
        rot_trans_pers(K_SCALE_SCRATCH, K_SCALE_SCRATCH + 24, fog, flag);
        const bool seen = mem_r32s(flag) >= 0, line = seen && from;
        from = seen;
        if (!line) {
            mem_w32(K_SCALE_SCRATCH + 36, mem_r32(K_SCALE_SCRATCH + 24));
            if (seen) hud_compass_label(hud, heading);
            continue;
        }
        marker_line(hud_rgb_at(HUD_COLOR), mem_r32(K_SCALE_SCRATCH + 36), mem_r32(K_SCALE_SCRATCH + 24));
        mem_w32(K_SCALE_SCRATCH + 36, mem_r32(K_SCALE_SCRATCH + 24));
        hud_compass_label(hud, heading);
    }
}

/* 800657B0 */
static void hud_compass_label(u32 hud, u32 heading)
{
    
    GUEST_FRAME(frame, 0x80);
    const u32 angle = heading & 0x3FFFu;
    if (angle & 0x7FFu) return;
    const bool diagonal = (angle & 0x800u) != 0;
    const u32 width = diagonal ? 192u : 128u;
    const u32 left = (angle - width) & 0x3FFFu, right = (angle + width) & 0x3FFFu;
    const s32 leftX = mem_r16s(G_SIN_COS + 2 * left) >> 3, leftZ = mem_r16s(G_SIN_COS + 2 * (left + 0x1000)) >> 3;
    const s32 rightX = mem_r16s(G_SIN_COS + 2 * right) >> 3, rightZ = mem_r16s(G_SIN_COS + 2 * (right + 0x1000)) >> 3;
    const s32 centerX = diagonal ? mem_r16s(G_SIN_COS + 2 * angle) >> 3 : rightX;
    const s32 centerZ = diagonal ? mem_r16s(G_SIN_COS + 2 * (angle + 0x1000)) >> 3 : rightZ;
    const u32 pitch = (0u - ((u32)(mem_r16s(mem_r32(hud + 8))))) & 0x3FFFu;
    const s32 bottom = (3 * (mem_r16s(G_SIN_COS + 2 * pitch) >> 2)) >> 2;
    const s32 top = bottom - (diagonal ? 144 : 196);
    const u32 vertices = FRAME_AT(frame, 0x20), screens = FRAME_AT(frame, 0x50), fog = FRAME_AT(frame, 0x68), flag = FRAME_AT(frame, 0x6C);
    const s32 xs[6] = {leftX, centerX, diagonal ? rightX : leftX, diagonal ? leftX : rightX, centerX, rightX};
    const s32 zs[6] = {leftZ, centerZ, diagonal ? rightZ : leftZ, diagonal ? leftZ : rightZ, centerZ, rightZ};
    const u32 vertexCount = diagonal ? 6u : 4u;
    for (u32 i = 0; i < vertexCount; ++i) {
        mem_w16(vertices + 8 * i, ((u32)(xs[i])));
        mem_w16(vertices + 8 * i + 4, ((u32)(zs[i])));
    }
    for (u32 i = 0; i < vertexCount; ++i)
        mem_w16(vertices + 8 * i + 2, ((u32)(i < (diagonal ? 3u : 2u) ? top : bottom)));
    void projectThree(u32 first) {
        mem_w32(FRAME_AT(frame, 0x10), screens + 4 * (first + 1));
        mem_w32(FRAME_AT(frame, 0x14), screens + 4 * (first + 2));
        mem_w32(FRAME_AT(frame, 0x18), fog); mem_w32(FRAME_AT(frame, 0x1C), flag);
        rot_trans_pers3(vertices + 8 * first, vertices + 8 * (first + 1), vertices + 8 * (first + 2), screens + 4 * first, screens + 4 * (first + 1), screens + 4 * (first + 2), fog, flag);
    }
    projectThree(0);
    if (diagonal) projectThree(3);
    else rot_trans_pers(vertices + 24, screens + 12, fog, flag);
    const u32 rgb = hud_dim(hud_rgb_at(HUD_COLOR + 3), 2);
    for (u32 letter = 0; letter < (diagonal ? 2u : 1u); ++letter) {
        const u32 glyph = K_GLYPH_WIDTHS + 2 * mem_r8(K_COMPASS_LETTERS + 2 * (angle >> 11) + letter);
        const u32 l = mem_r8(glyph), r = l + mem_r8(glyph + 1), row = diagonal ? 3 : 2;
        GsPoly *q = hud_image(rgb, HUD_CLUT, 54, hud_uv(l, 40), hud_uv(r, 40), hud_uv(l, 50), hud_uv(r, 50));
        dr_xy4(q, mem_r32(screens + 4 * letter), mem_r32(screens + 4 * (letter + 1)), mem_r32(screens + 4 * (letter + row)), mem_r32(screens + 4 * (letter + row + 1)));
        marker_keep(g_markers.letter, &g_markers.letters, AC3_COUNT(g_markers.letter));
    }
}

/* 80064D98 */
void hud_pitch_ladder(u32 hud)
{
    
    GUEST_FRAME(frame, 0xB8);
    const u32 matrix = FRAME_AT(frame, 0x20), controlMatrix = FRAME_AT(frame, 0x50);
    const u32 fog = FRAME_AT(frame, 0x70), flag = FRAME_AT(frame, 0x74), lastScreen = K_SCALE_SCRATCH + 32;
    mem_w32(FRAME_AT(frame, 0x7C), lastScreen); mem_w32(FRAME_AT(frame, 0x80), K_SCALE_SCRATCH + 8);
    const s32 pitch = mem_r16s(mem_r32(hud + 8));
    mem_w32(FRAME_AT(frame, 0x84), fog);
    mem_w16(K_SCALE_SCRATCH + 26, 0); mem_w32(FRAME_AT(frame, 0x78), ((u32)(pitch)));
    mem_w16(K_SCALE_SCRATCH + 24, ((u32)(pitch)));
    mem_w32(FRAME_AT(frame, 0x88), flag);
    mem_w16(K_SCALE_SCRATCH + 28, mem_r16(mem_r32(hud + 8) + 4));
    rot_matrix_yxz_t(K_SCALE_SCRATCH + 24, matrix);
    rot_matrix_yxz_t(mem_r32(hud + 16), controlMatrix);
    mul_matrix2(controlMatrix, matrix);
    set_rot_matrix(matrix);
    mem_w32(matrix + 28, 0); mem_w32(matrix + 24, 0); mem_w32(matrix + 20, 0);
    set_trans_matrix(matrix);
    const u32 rung_at = FRAME_AT(frame, 0x90);          /* a rung's two ends on the screen */
    mem_w16(K_SCALE_SCRATCH + 24, ((u32)(227 * (pitch / 227 - 4))));
    void projectRung(void) {
        mem_w32(FRAME_AT(frame, 0x10), rung_at + 4); mem_w32(FRAME_AT(frame, 0x14), lastScreen);
        mem_w32(FRAME_AT(frame, 0x18), fog); mem_w32(FRAME_AT(frame, 0x1C), flag);
        rot_trans_pers3(K_SCALE_SCRATCH, K_SCALE_SCRATCH + 8, K_SCALE_SCRATCH + 16, rung_at, rung_at + 4, lastScreen, fog, flag);
    }
    void finishRung(u32 rgb) { if (mem_r32s(flag) >= 0) marker_line(rgb, mem_r32(rung_at), mem_r32(rung_at + 4)); }
    void setArc(u32 angle) {
        const s32 y = -mem_r16s(G_SIN_COS + 2 * angle) >> 4;
        const s32 z = mem_r16s(G_SIN_COS + 2 * (angle + 0x1000)) >> 4;
        for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 point = ((const u32[]){16u, 8u, 0u})[_i1]; mem_w16(K_SCALE_SCRATCH + point + 2, ((u32)(y))); }
        for (size_t _i2 = 0; _i2 < 3; ++_i2) { const u32 point = ((const u32[]){16u, 8u, 0u})[_i2]; mem_w16(K_SCALE_SCRATCH + point + 4, ((u32)(z))); }
    }
    for (s32 rung = -4; rung <= 4; ++rung) {
        const s32 weight = rung < 0 ? rung + 5 : 5 - rung;
        const u32 brightness = ((u32)(AC3_MIN(255, 16 * weight * weight)));
        const u32 rgb = hud_rgb(mem_r8(HUD_COLOR) * brightness >> 8, mem_r8(HUD_COLOR + 1) * brightness >> 8, mem_r8(HUD_COLOR + 2) * brightness >> 8);
        setArc(mem_r16(K_SCALE_SCRATCH + 24) & 0x3FFFu);
        const s32 angle = mem_r16s(K_SCALE_SCRATCH + 24);
        if (!angle) {
            const s32 distance = AC3_MAX(445, pitch < 0 ? -pitch : pitch);
            mem_w16(K_SCALE_SCRATCH, ((u32)(-100 - (distance >> 2))));
            mem_w16(K_SCALE_SCRATCH + 8, ((u32)(-100 - (distance >> 1))));
        } else {
            const s32 distance = AC3_ABS(angle - pitch);
            mem_w16(K_SCALE_SCRATCH, ((u32)(-200 - (distance >> 4))));
            mem_w16(K_SCALE_SCRATCH + 8, ((u32)(-200 - (distance >> 3))));
        }
        mem_w16(K_SCALE_SCRATCH + 16, mem_r16(K_SCALE_SCRATCH + 8) + 20u);
        projectRung(); finishRung(rgb);
        mem_w16(K_SCALE_SCRATCH + 8, 0u - mem_r16(K_SCALE_SCRATCH + 8));
        mem_w16(K_SCALE_SCRATCH, 0u - mem_r16(K_SCALE_SCRATCH));
        mem_w16(K_SCALE_SCRATCH + 16, mem_r16(K_SCALE_SCRATCH + 8) - 20u);
        projectRung(); finishRung(rgb);
        mem_w16(K_SCALE_SCRATCH + 24, mem_r16(K_SCALE_SCRATCH + 24) + 227u);
    }
    mem_w16(K_SCALE_SCRATCH + 24, ((u32)(pitch)));
    mem_w16(K_SCALE_SCRATCH, ((u32)(-208))); mem_w16(K_SCALE_SCRATCH + 8, ((u32)(-192)));
    mem_w16(K_SCALE_SCRATCH + 16, ((u32)(-152)));
    setArc(((u32)(pitch)) & 0x3FFFu);
    projectRung();
    finishRung(hud_rgb_at(HUD_COLOR));
    const u32 leftFlags = mem_r32(flag);
    mem_w32(FRAME_AT(frame, 0x40), mem_r32(lastScreen));
    for (size_t _i3 = 0; _i3 < 3; ++_i3) { const u32 point = ((const u32[]){0u, 8u, 16u})[_i3]; mem_w16(K_SCALE_SCRATCH + point, 0u - mem_r16(K_SCALE_SCRATCH + point)); }
    projectRung();
    finishRung(hud_rgb_at(HUD_COLOR));
    mem_w32(FRAME_AT(frame, 0x48), mem_r32(lastScreen));
    if ((leftFlags | mem_r32(flag)) & 0x80000000u) return;
    s32 degrees = 360 * pitch / 16384;
    void drawDigitPair(s32 digit, s32 xOffset) {
        for (size_t _i4 = 0; _i4 < 2; ++_i4) { const u32 screen = ((const u32[]){FRAME_AT(frame, 0x40), FRAME_AT(frame, 0x48)})[_i4]; 
            hud_digit(digit, (u32)(mem_r16s(screen) + xOffset), (u32)(mem_r16s(screen + 2) - 3), 3, mem_r8(HUD_COLOR + 9));
            marker_keep(g_markers.digit, &g_markers.digits, AC3_COUNT(g_markers.digit));
         }
    }
    if (degrees < 0) { drawDigitPair(-1, -9); degrees = -degrees; }
    drawDigitPair((degrees / 10) % 10, -4);
    drawDigitPair(degrees % 10, 1);
}

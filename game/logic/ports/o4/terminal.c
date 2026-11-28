/*
 * ports/o4/terminal.c - translated from upstream AC3-decomp engine/sim/game/ports/o4/terminal.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_STATE (0x800D1544u)

#define K_COLUMNS (44)
#define K_ROWS (25)

#define K_TEXT (4)
#define K_CURSOR_X (0x450)
#define K_CURSOR_Y (0x451)
#define K_CURSOR_LOOK (0x452)
#define K_BLINK (0x453)

#define K_DELAY (0x460)
#define K_COMMAND (0x462)

#define K_PURGE_LINE (0x800D1520u)

#define K_PURGE_LINES (0x800D0FC4u)

#define K_NEWLINE (0x800CD690u)

#define K_ESPECIAL (0x800CD694u)
#define K_SPECIAL (0x800CD6A4u)
#define K_PARAMETER (0x800CD6B4u)
#define K_SUBSYSTEM (0x800CD6C0u)
#define K_PURGED (0x800CD6CCu)

#define K_SPINNER (0x800CD6D4u)

#define K_STREAM_REQUEST (0x800D14F8u)

#define K_KEY_SOUND (0x3F)

#define K_PLAYER_NAME (0x948)

#define K_GLYPH_CODE (0x66000000u)
#define K_GLYPH_CLUT (0x18580000u)
#define K_GLYPH_SIZE (0x00100006u)

u32 libc_strcat(u32 d, u32 s)
{
    u32 n = 0;
    while (mem_r8(d + n)) ++n;
    for (u32 i = 0;; ++i) {
        const u32 c = mem_r8(s + i);
        mem_w8(d + n + i, c);
        if (!c) break;
    }
    return d;
}

/* 800CDEFC */
u32 o4_text_clear(void)
{
    
    const u32 st = mem_r32(K_STATE);
    mem_w8(st + K_CURSOR_Y, 0);
    mem_w8(st + K_CURSOR_X, 0);
    const u32 text = mem_r32(K_STATE) + K_TEXT;
    for (u32 k = 0; k < K_COLUMNS * K_ROWS / 4; ++k) mem_w32(text + 4 * k, 0);
    return 0;
}

/* 800CDF38 */
u32 o4_text_scroll(void)
{
    
    const u32 text = mem_r32(K_STATE) + K_TEXT;
    const u32 kept = K_COLUMNS * (K_ROWS - 1) / 4;
    for (u32 k = 0; k < kept; ++k) mem_w32(text + 4 * k, mem_r32(text + K_COLUMNS + 4 * k));
    for (u32 k = 0; k < K_COLUMNS / 4; ++k) mem_w32(text + 4 * (kept + k), 0);
    return 0;
}

/* 800CDF88 */
u32 o4_text_newline(void)
{
    
    GUEST_FRAME(f, 24);
    mem_w8(mem_r32(K_STATE) + K_CURSOR_X, 0);
    const u32 st = mem_r32(K_STATE);
    const u32 row = mem_r8(st + K_CURSOR_Y);
    if (row >= K_ROWS - 1) return o4_text_scroll();
    mem_w8(st + K_CURSOR_Y, row + 1);
    return row + 1;
}

/* 800CDFDC */
u32 o4_text_return(void)
{
    
    mem_w8(mem_r32(K_STATE) + K_CURSOR_X, 0);
    return mem_r32(K_STATE);
}

/* 800CDFEC */
u32 o4_cursor_back(void)
{
    
    const u32 st = mem_r32(K_STATE);
    const u32 col = mem_r8(st + K_CURSOR_X);
    if (col) {
        mem_w8(st + K_CURSOR_X, col - 1);
        return col - 1;
    }
    mem_w8(st + K_CURSOR_X, K_COLUMNS - 1);
    const u32 st2 = mem_r32(K_STATE);
    const u32 row = mem_r8(st2 + K_CURSOR_Y);
    if (row) mem_w8(st2 + K_CURSOR_Y, row - 1);
    else mem_w8(st2 + K_CURSOR_X, 0);
    return row - 1;
}

/* 800CE040 */
u32 o4_text_backspace(void)
{
    
    GUEST_FRAME(f, 24);
    o4_cursor_back();
    o4_put_char(' ');
    return o4_cursor_back();
}

/* 800CE070 */
u32 o4_text_locate(s32 col, s32 row)
{
    
    if (col < 0) col = 0;
    if (col >= ((s32)(K_COLUMNS))) col = K_COLUMNS - 1;
    if (row < 0) row = 0;
    if (row >= ((s32)(K_ROWS))) row = K_ROWS - 1;
    mem_w8(mem_r32(K_STATE) + K_CURSOR_X, ((u32)(col)));
    mem_w8(mem_r32(K_STATE) + K_CURSOR_Y, ((u32)(row)));
    return mem_r32(K_STATE);
}

/* 800CE0C0 */
u32 o4_text_control(u32 c)
{
    
    GUEST_FRAME(f, 24);
    switch (c) {
    case 1: mem_w8(mem_r32(K_STATE) + K_CURSOR_LOOK, 1); return 1;
    case 2: mem_w8(mem_r32(K_STATE) + K_CURSOR_LOOK, 2); return 2;
    case 8: return o4_text_backspace();
    case 10: return o4_text_newline();
    case 13: return o4_text_return();
    default: return c - 1 < 13 ? 0x800CE144u : 0;
    }
}

u32 o4_cell_put(u32 c)
{
    const u32 st = mem_r32(K_STATE);
    mem_w8(st + K_TEXT + K_COLUMNS * mem_r8(st + K_CURSOR_Y) + mem_r8(st + K_CURSOR_X), c);
    const u32 st2 = mem_r32(K_STATE);
    const u32 col = mem_r8(st2 + K_CURSOR_X) + 1;
    mem_w8(st2 + K_CURSOR_X, col);
    if ((col & 0xFFu) >= K_COLUMNS) return o4_text_newline();
    return 1;
}

/* 800CE154 */
u32 o4_put_char(u32 c)
{
    
    GUEST_FRAME(f, 32);
    if (((s32)(c)) < 32) {
        const u32 result = o4_text_control(c);
        if (!c) return result;
    } else {
        o4_cell_put(c);
        mem_w8(mem_r32(K_STATE) + K_BLINK, 0);
    }
    return voice_for_repeat(K_KEY_SOUND);
}

u32 o4_print_text(u32 s, u32 result)
{
    for (u32 c = mem_r8(s++); c; c = mem_r8(s++)) {
        if (c < 32) result = o4_text_control(c);
        else result = o4_cell_put(c);
    }
    return result;
}

/* 800CE218 */
u32 o4_print(u32 s, u32 incoming)
{
    
    GUEST_FRAME(f, 32);
    return o4_print_text(s, incoming);
}

/* 800CE2E4 */
u32 o4_purge_line(u32 i)
{
    
    GUEST_FRAME(f, 0x120);
    const u32 line = FRAME_AT(f, 0x10);
    mem_w8(line, mem_r8(K_NEWLINE));
    mem_w8(line + 1, mem_r8(K_NEWLINE + 1));
    lib_memset(line + 2, 0, 254);
    libc_strcat(line, mem_r32(K_PURGE_LINES + 4 * i));
    /* the suffix strings: translations move them (patched_addr) */
    if (i < 10) libc_strcat(line, patched_addr(0x800CE35Cu, K_ESPECIAL));
    if (i - 10 < 73) libc_strcat(line, patched_addr(0x800CE378u, K_SPECIAL));
    if (i - 83 < 21) libc_strcat(line, patched_addr(0x800CE394u, K_PARAMETER));
    if (((s32)(i)) >= 104) libc_strcat(line, patched_addr(0x800CE3ACu, K_SUBSYSTEM));
    libc_strcat(line, patched_addr(0x800CE3BCu, K_PURGED));
    o4_print_text(line, 0);
    return mem_r32(K_PURGE_LINES + 4 * (i + 1)) == 0 ? 1u : 0u;
}

/* 800CE498 */
u32 o4_name_char(u32 cmd)
{
    
    GUEST_FRAME(f, 24);
    const u32 c = mem_r8(mem_r32(G_SCENE) + K_PLAYER_NAME + mem_r8(cmd + 3));
    if (c < 32) return 1;
    o4_cell_put(c);
    mem_w8(mem_r32(K_STATE) + K_BLINK, 0);
    return voice_for_repeat(K_KEY_SOUND);
}

/* 800CE554 */
u32 o4_draw_text(u32 ot, u32 p, s32 x0, s32 y0, u32 color)
{
    
    GUEST_FRAME(f, 0x28);
    void glyph(u32 c, s32 x, s32 y) {
        mem_w32(p + 4, color | K_GLYPH_CODE);
        mem_w32(p + 12, ((c & 0xFu) << 3) | (((u32)(((s32)(c)) >> 4)) << 12) | K_GLYPH_CLUT);
        mem_w32(p + 16, K_GLYPH_SIZE);
        mem_w16(p + 8, ((u32)(x)));
        mem_w16(p + 10, ((u32)(y)));
        mem_w32(p, mem_r32(ot) | 0x04000000u);
        mem_w32(ot, p & 0x00FFFFFFu);
        p += 20;
    }
    u32 text = mem_r32(K_STATE) + K_TEXT;
    s32 y = y0;
    do {
        s32 x = x0;
        do {
            const u32 c = mem_r8(text++);
            if (c > 32) glyph(c - 32, x, y);
            x += 6;
        } while (x < x0 + 6 * ((s32)(K_COLUMNS)));
        y += 16;
    } while (y < y0 + 16 * ((s32)(K_ROWS)));
    const u32 st = mem_r32(K_STATE);
    mem_w8(st + K_BLINK, mem_r8(st + K_BLINK) + 1);
    const u32 look = mem_r8(mem_r32(K_STATE) + K_CURSOR_LOOK);
    if (look) {
        const u32 s2 = mem_r32(K_STATE);
        u32 c = ' ';
        if (look == 1) c = (mem_r8(s2 + K_BLINK) & 0x10u) ? ' ' : 0x7F;
        else if (look == 2) c = mem_r32(K_SPINNER + ((mem_r8(s2 + K_BLINK) >> 1) & 0xCu));
        const u32 s3 = mem_r32(K_STATE);
        const s32 cursor_y = y0 + ((s32)(mem_r8(s3 + K_CURSOR_Y) << 4));
        const s32 cursor_x = x0 + ((s32)(6 * mem_r8(s3 + K_CURSOR_X)));
        if (c != ' ') glyph(c - 32, cursor_x, cursor_y);
    }
    mem_w8(p + 3, 1);
    mem_w32(p + 4, 0xE1000006u);
    mem_w32(p, (mem_r32(p) & 0xFF000000u) | (mem_r32(ot) & 0x00FFFFFFu));
    mem_w32(ot, (mem_r32(ot) & 0xFF000000u) | (p & 0x00FFFFFFu));
    return p + 8;
}

/* 800CE808 */
u32 o4_script_step(u32 script, u32 texts)
{
    
    GUEST_FRAME(f, 32);
    const u32 st = mem_r32(K_STATE);
    if (mem_r16s(st + K_DELAY)) {
        const u32 left = mem_r16(st + K_DELAY) - 1;
        mem_w16(st + K_DELAY, left);
        if (left & 0xFFFFu) return 0;
    }
    u32 cmd = script + 4 * ((u32)(mem_r16s(mem_r32(K_STATE) + K_COMMAND)));
    void next_command(void) {
        const u32 s = mem_r32(K_STATE);
        mem_w16(s + K_COMMAND, mem_r16(s + K_COMMAND) + 1);
        cmd += 4;
    }
    u32 kind = mem_r8(cmd);
    if (kind < 6) {
        switch (kind) {
        case 0: return 1;
        case 1: o4_put_char(mem_r8(cmd + 2)); break;
        case 2: o4_print(mem_r32(texts + 4 * mem_r8(cmd + 3)), 0); break;
        case 3: o4_name_char(cmd); break;
        case 4:
            if (o4_purge_line(mem_r32(K_PURGE_LINE))) {
                next_command();
            } else {
                const u32 second = mem_r32(K_PURGE_LINE) + 1;
                mem_w32(K_PURGE_LINE, second);
                if (o4_purge_line(second)) next_command();
                else mem_w32(K_PURGE_LINE, mem_r32(K_PURGE_LINE) + 1);
            }
            break;
        case 5:
            cd_reset(0, 0);
            cd_request_stream(K_STREAM_REQUEST, 0, 0);
            break;
        }
        kind = mem_r8(cmd);
    }
    if (kind != 4) next_command();
    mem_w16(mem_r32(K_STATE) + K_DELAY, mem_r8(cmd + 1));
    return 0;
}

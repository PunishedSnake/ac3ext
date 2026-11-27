/*
 * ports/exe_c/terrain_grid.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_c/terrain_grid.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* 80060CB8 */
u32 terrain_outline_grid(u32 outline)
{
    
    GUEST_FRAME(frame, 0x278);
    const u32 work = FRAME_AT(frame, 0x10), rows = work + 128, side = work + 256;
    const u32 bounds = work + 0x1F0, sample = work + 0x238;
    const s32 count = mem_r32s(outline + 24);
    void clearBounds(void) { for (u32 field = 72; field < 96; field += 4) mem_w32(outline + field, 0); }
    if (!count) {
        clearBounds();
        const u32 staleRow = mem_r32(rows);
        mem_w32(outline + 96, staleRow);
        return staleRow;
    }
    for (u32 row = 0; row < 32; ++row) { mem_w32(rows + 4 * row, 0); mem_w32(work + 4 * row, 0xFFFFFFFFu); }
    mem_w16(bounds + 2, 32767); mem_w16(bounds, 32767);
    mem_w16(bounds + 6, 0x8000); mem_w16(bounds + 4, 0x8000);
    const u32 polygon = outline + 28;
    for (s32 vertex = 0; vertex < count; ++vertex) {
        const u32 point = polygon + 4 * ((u32)(vertex));
        const s32 x = mem_r16s(point), y = mem_r16s(point + 2);
        if (mem_r16s(bounds + 4) < x) mem_w16(bounds + 4, ((u32)(x)));
        if (mem_r16s(bounds + 6) < y) mem_w16(bounds + 6, ((u32)(y)));
        if (x < mem_r16s(bounds)) mem_w16(bounds, ((u32)(x)));
        if (y < mem_r16s(bounds + 2)) mem_w16(bounds + 2, ((u32)(y)));
    }
    mem_w16(bounds + 8, mem_r16(bounds) & 0xF800u);
    mem_w16(bounds + 12, (mem_r16(bounds + 4) + 2047u) & 0xF800u);
    const s32 columns = (mem_r16s(bounds + 12) - mem_r16s(bounds + 8)) >> 11;
    mem_w16(bounds + 10, mem_r16(bounds + 2) & 0xF800u);
    mem_w16(bounds + 14, (mem_r16(bounds + 6) + 2047u) & 0xF800u);
    const s32 rowCount = (mem_r16s(bounds + 14) - mem_r16s(bounds + 10)) >> 11;
    if (columns < 0 || rowCount < 0 || columns >= 32 || rowCount >= 32) {
        clearBounds(); return 0;
    }
    for (s32 edge = 0; edge < count; ++edge) {
        const u32 a = polygon + 4 * ((u32)(edge)), b = polygon + 4 * ((u32)((edge + 1) % count));
        const s32 x0 = mem_r16s(a), x1 = mem_r16s(b), y0 = mem_r16s(a + 2), y1 = mem_r16s(b + 2);
        const s32 x = AC3_MIN(x0, x1) & -2048, y = AC3_MIN(y0, y1) & -2048;
        const s32 nx = (((AC3_MAX(x0, x1) + 2047) & -2048) - x) >> 11;
        const s32 ny = (((AC3_MAX(y0, y1) + 2047) & -2048) - y) >> 11;
        const u32 data = work + 4 * ((u32)(edge));
        mem_w16(data + 0x200, ((u32)(x))); mem_w16(data + 0x202, ((u32)(y)));
        const s32 firstColumn = (x - mem_r16s(bounds + 8)) >> 11, firstRow = (y - mem_r16s(bounds + 10)) >> 11;
        mem_w32(data + 0x1B8, ((u32)(firstColumn))); mem_w32(data + 0x1D4, ((u32)(firstRow)));
        mem_w32(data + 0x180, ((u32)(firstColumn + nx))); mem_w32(data + 0x19C, ((u32)(firstRow + ny)));
    }
    u32 bit(s32 column) { return 1u << (((u32)(column)) & 31); }
    u32 rowAddress(u32 base, s32 row) { return base + 4 * ((u32)(row)); }
    void mark(s32 row, u32 mask) { const u32 address = rowAddress(rows, row); mem_w32(address, mem_r32(address) | mask); }
    for (s32 edge = 0; edge < count; ++edge) {
        const u32 data = work + 4 * ((u32)(edge));
        gte_mtc2(12, mem_r32(polygon + 4 * ((u32)(edge))));
        gte_mtc2(13, mem_r32(polygon + 4 * ((u32)((edge + 1) % count))));
        const s32 left = mem_r32s(data + 0x1B8), right = mem_r32s(data + 0x180);
        const s32 top = mem_r32s(data + 0x1D4), bottom = mem_r32s(data + 0x19C);
        mem_w16(sample + 2, mem_r16(data + 0x202));
        for (s32 row = top; row <= bottom; ++row) {
            mem_w16(sample, mem_r16(data + 0x200)); gte_mtc2(14, mem_r32(sample));
            u32 positive = 0;
            for (s32 column = left; column <= right; ++column) {
                gte_op(0x1400006u);
                mem_w16(sample, mem_r16(sample) + 2048u);
                if (((s32)(gte_mfc2(24))) > 0) positive |= bit(column);
                gte_mtc2(14, mem_r32(sample));
            }
            mem_w32(rowAddress(side, row), ~positive);
            mem_w16(sample + 2, mem_r16(sample + 2) + 2048u);
        }
        for (s32 row = top + 1; row < bottom; ++row) {
            const u32 signs = mem_r32(rowAddress(side, row));
            for (s32 column = left + 1; column < right; ++column) {
                if (((signs >> ((((u32)(column)) - 1u) & 31)) ^ (signs >> (((u32)(column)) & 31))) & 1u) {
                    mark(row - 1, bit(column - 1)); mark(row, bit(column - 1)); break;
                }
            }
        }
        for (s32 column = left + 1; column < right; ++column) {
            u32 previous = mem_r32(rowAddress(side, top));
            for (s32 row = top + 1; row < bottom; ++row) {
                const u32 current = mem_r32(rowAddress(side, row));
                if ((previous ^ current) & bit(column)) { mark(row - 1, 3u << ((((u32)(column)) - 1u) & 31)); break; }
                previous = current;
            }
        }
        if (right - left < 2) mark(bottom - 1, bit(left));
        else {
            const u32 previous = mem_r32(rowAddress(side, bottom - 1));
            for (s32 column = left + 1; column < right; ++column)
                if ((previous ^ mem_r32(rowAddress(side, bottom))) & bit(column)) mark(bottom - 1, 3u << ((((u32)(column)) - 1u) & 31));
        }
        if (bottom - top < 2) mark(top, bit(right - 1));
        else {
            for (s32 row = top + 1; row < bottom; ++row) {
                const u32 signs = mem_r32(rowAddress(side, row));
                if (((signs >> ((((u32)(right)) - 1u) & 31)) ^ (signs >> (((u32)(right)) & 31))) & 1u) {
                    mark(row - 1, bit(right - 1)); mark(row, bit(right - 1));
                }
            }
        }
    }
    for (s32 row = 0; row < rowCount; ++row) {
        u32 prefix = 1;
        for (s32 column = 0; column < columns; ++column) {
            if (prefix & mem_r32(rowAddress(rows, row))) {
                mem_w32(rowAddress(side, row), ((u32)(((s32)(prefix)) >> 1))); break;
            }
            prefix |= prefix << 1;
        }
    }
    for (s32 row = 0; row < rowCount; ++row) {
        u32 suffix = 0x80000000u;
        for (s32 column = 31; column >= 0; --column) {
            if (suffix & mem_r32(rowAddress(rows, row))) {
                mem_w32(rowAddress(rows, row), ~((suffix << 1) | mem_r32(rowAddress(side, row)))); break;
            }
            suffix |= ((u32)(((s32)(suffix)) >> 1));
        }
    }
    for (u32 field = 0; field < 3; ++field) mem_w32(outline + 72 + 4 * field, ((u32)(mem_r16s(bounds + 8 + 2 * field) >> 11)));
    mem_w32(outline + 88, ((u32)(columns))); mem_w32(outline + 92, ((u32)(rowCount)));
    u32 result = ((u32)(mem_r16s(bounds + 14) >> 11)); mem_w32(outline + 84, result);
    for (s32 row = 0; row < rowCount; ++row) {
        mem_w32(outline + 96 + 4 * ((u32)(row)), mem_r32(rowAddress(rows, row)));
        result = row + 1 < rowCount ? 1u : 0u;
    }
    return result;
}

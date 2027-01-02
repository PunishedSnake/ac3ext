/*
 * ports/exe_a/text.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/text.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

/* Both menu callers have a 0x218 frame with the text at +0x10.
 * Allow 512 bytes including NUL and leave the caller's saved words alone. */
enum { TEXT_LIMIT = 511 };

#define K_DIGITS_END (0x800C1350u)

#define K_UPPER_DIGITS (0x80010134u)

#define K_LOWER_DIGITS (0x80010148u)

#define K_NULL_TEXT (0x800BCB9Cu)

#define K_CTYPE (0x800BCA55u)

#define K_SHORT (1)
#define K_LONG (2)
#define K_WIDE (4)
#define K_ALT (0x10)
#define K_LEFT (0x20)
#define K_ZERO (0x40)

#define K_PREFIX_LOWER_X (0x80)
#define K_PREFIX_UPPER_X (0x100)
#define K_PREFIX_OCTAL (0x200)
#define K_PREFIX_BINARY (0x400)

/* 80027C24 */
u32 text_put(u32 c, u32 out)
{
    
    const u32 p = mem_r32(out);
    if (p - mem_r32(out + 4) >= TEXT_LIMIT) return c;
    mem_w8(p, c);
    mem_w32(out, p + 1);
    return c;
}

/* 80027C3C */
u32 number_digits(u32 lo, u32 hi, u32 flags, s32 precision, u32 base, u32 len_out, u32 digits)
{
    
    GUEST_FRAME(f, 0x50);
    u32 shift = 0, mask = 0;
    if (base == 8) { shift = 3; mask = 7; }
    else if (base == 2) { shift = 1; mask = 1; }
    else if (base == 16) { shift = 4; mask = 15; }
    u32 p = K_DIGITS_END;
    if (precision != 0) {
        if (flags & K_WIDE) {
            u64 v = (((u64)(hi)) << 32) | lo;
            if (shift) {
                do {
                    const u32 d = mem_r8(digits + (mask & ((u32)(v))));
                    v >>= shift;
                    mem_w8(--p, d);
                } while (v);
            } else {
                const u64 b = ((u64)(((s64)(((s32)(base))))));
                do {
                    const u64 q = udivdi3(v, b);
                    const u32 rem = ((u32)(v)) - ((u32)(q)) * base;
                    const u32 d = mem_r8(digits + rem);
                    v = q;
                    mem_w8(--p, d);
                } while (v);
            }
        } else {
            u32 v = lo;
            if (shift) {
                do {
                    const u32 d = mem_r8(digits + (v & mask));
                    v >>= shift;
                    mem_w8(--p, d);
                } while (v);
            } else {
                do {
                    const u32 q = base ? v / base : 0xFFFFFFFFu;
                    const u32 d = mem_r8(digits + (v - q * base));
                    v = q;
                    mem_w8(--p, d);
                } while (v);
            }
        }
    }
    mem_w32(len_out, K_DIGITS_END - p);
    return p;
}

/* 80027E80 */
s32 text_field(u32 out, u32 text, u32 flags, u32 sign, s32 width, s32 precision, s32 len)
{
    
    GUEST_FRAME(f, 0x38);
    s32 body = ((s32)((flags >> 9) & 1u)) + len + (sign ? 1 : 0);
    if (flags & (K_PREFIX_LOWER_X | K_PREFIX_UPPER_X)) body += 2;
    const s32 total = body < precision ? precision : body;
    if (!(flags & (K_LEFT | K_ZERO)))
        for (s32 i = total; i < width; ++i) text_put(' ', out);
    if (sign) {
        text_put(sign, out);
    } else if (flags & (K_PREFIX_LOWER_X | K_PREFIX_UPPER_X | K_PREFIX_OCTAL)) {
        text_put('0', out);
        if (flags & K_PREFIX_LOWER_X) text_put('x', out);
        else if (flags & K_PREFIX_UPPER_X) text_put('X', out);
        else if (flags & K_PREFIX_BINARY) text_put('b', out);
    }
    if ((flags & (K_LEFT | K_ZERO)) == K_ZERO)
        for (s32 i = total; i < width; ++i) text_put('0', out);
    for (s32 i = body; i < precision; ++i) text_put('0', out);
    for (s32 i = 0; i < len; ++i) text_put(mem_r8(text + ((u32)(i))), out);
    if (flags & K_LEFT)
        for (s32 i = total; i < width; ++i) text_put(' ', out);
    return total < width ? width : total;
}

/* 80028074 */
u32 text_format(u32 fmt, u32 args, u32 out)
{
    
    GUEST_FRAME(f, 0x50);
    const u32 len_at = FRAME_AT(f, 0x20), char_at = FRAME_AT(f, 0x24);
    u32 count = 0;
    bool digit(u32 c) { return (mem_r8(K_CTYPE + c) & 4u) != 0; }
    u32 next_word(void) {
        args += 4;
        return mem_r32(args - 4);
    }
    for (;;) {
        if (count >= TEXT_LIMIT) return TEXT_LIMIT;
        u32 c = mem_r8(fmt++);
        while (c && c != '%') {
            text_put(c, out);
            if (++count == TEXT_LIMIT) return count;
            c = mem_r8(fmt++);
        }
        if (!c) return count;
        --fmt;
        u32 flags = 0, sign = 0;
        s32 width = 0, precision = -1;
        bool done = false;
        while (!done) {
            ++fmt;
            const u32 t = mem_r8(fmt);
            u32 lo = 0, hi = 0;
    void take_unsigned(u32 prefix) {
                if (flags & K_WIDE) {
                    args += 8;
                    lo = mem_r32(args - 8);
                    hi = mem_r32(args - 4);
                } else {
                    args += 4;
                    lo = (flags & K_SHORT) ? mem_r16(args - 4) : mem_r32(args - 4);
                    hi = 0;
                }
                if ((flags & K_ALT) && (lo | hi)) flags |= prefix;
            }
    void number(u32 base, u32 table, u32 lead) {
                const u32 text = number_digits(lo, hi, flags, precision, base, len_at, table);
                count += ((u32)(text_field(out, text, flags, lead, width, precision, mem_r32s(len_at))));
                done = true;
            }
            switch (t) {
            case 0: return count;
            case ' ':
                if (!sign) sign = ' ';
                break;
            case '#': flags |= K_ALT; break;
            case '+': sign = '+'; break;
            case '-': flags |= K_LEFT; break;
            case '0':
                if (sign != '-' && precision <= 0) flags |= K_ZERO;
                break;
            case 'h': flags |= K_SHORT; break;
            case 'l': flags |= K_LONG; break;
            case 'L': flags |= K_WIDE | 8u; break;
            case '.': {
                ++fmt;
                u32 d = mem_r8(fmt);
                if (d == '*') {
                    precision = (s32)next_word();
                    if (precision > TEXT_LIMIT) precision = TEXT_LIMIT;
                    break;
                }
                s32 n = 0;
                while (digit(d)) {
                    n = AC3_MIN(TEXT_LIMIT, n * 10 - 48 + (s32)d);
                    ++fmt;
                    d = mem_r8(fmt);
                }
                --fmt;
                precision = n;
                break;
            }
            case '*':
            case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                if (t == '*') {
                    width = ((s32)(next_word()));
                    if (width < 0) {
                        width = width < -TEXT_LIMIT ? TEXT_LIMIT : -width;
                        flags |= K_LEFT;
                    } else if (width > TEXT_LIMIT) width = TEXT_LIMIT;
                } else {
                    s32 n = 0;
                    do {
                        n = AC3_MIN(TEXT_LIMIT, n * 10 - 48 + (s32)mem_r8(fmt));
                        ++fmt;
                    } while (digit(mem_r8(fmt)));
                    width = n;
                    --fmt;
                }
                break;
            case 'n':
                if (!(flags & K_LONG) && (flags & K_SHORT)) mem_w16(next_word(), count);
                else mem_w32(next_word(), count);
                done = true;
                break;
            case 'c':
                mem_w8(char_at, next_word());
                count += ((u32)(text_field(out, char_at, flags, 0, width, precision, 1)));
                done = true;
                break;
            case 's': {
                u32 s = next_word();
                if (!s) s = K_NULL_TEXT;
                const s32 limit = precision >= 0 ? precision : TEXT_LIMIT;
                s32 n = 0;
                while (n < limit && mem_r8(s + (u32)n)) ++n;
                count += ((u32)(text_field(out, s, flags, 0, width, n, n)));
                done = true;
                break;
            }
            case 'X':
                take_unsigned(K_PREFIX_UPPER_X);
                number(16, K_UPPER_DIGITS, 0);
                break;
            case 'p':
                if (precision == -1) precision = 8;
                [[fallthrough]];
            case 'x':
                take_unsigned(K_PREFIX_LOWER_X);
                number(16, K_LOWER_DIGITS, 0);
                break;
            case 'o':
                take_unsigned(K_PREFIX_OCTAL);
                number(8, K_LOWER_DIGITS, 0);
                break;
            case 'b':
                take_unsigned(K_PREFIX_BINARY);
                number(2, K_LOWER_DIGITS, 0);
                break;
            case 'U': case 'Z':
                flags |= K_LONG;
                [[fallthrough]];
            case 'u':
                take_unsigned(0);
                number(10, K_LOWER_DIGITS, 0);
                break;
            case 'D': case 'I':
                flags |= K_LONG;
                [[fallthrough]];
            case 'd': case 'i': {
                if (flags & K_WIDE) {
                    args += 8;
                    lo = mem_r32(args - 8);
                    hi = mem_r32(args - 4);
                } else {
                    args += 4;
                    lo = (flags & K_SHORT) ? ((u32)(((s32)(mem_r16s(args - 4))))) : mem_r32(args - 4);
                    hi = ((u32)(((s32)(lo)) >> 31));
                }
                if (((s32)(hi)) < 0) {
                    lo = 0u - lo;
                    hi = 0u - hi - (lo ? 1u : 0u);
                    sign = '-';
                }
                number(10, K_LOWER_DIGITS, sign);
                break;
            }
            default:
                ++count;
                text_put(t, out);
                done = true;
                break;
            }
        }
        ++fmt;
    }
}

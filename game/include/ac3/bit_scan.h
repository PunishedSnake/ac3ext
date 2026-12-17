#ifndef AC3_BIT_SCAN_H
#define AC3_BIT_SCAN_H
#include <stdint.h>

/* PLZCW counts copies of the sign bit below bit 31 of each word.
 * Keep the low word nonnegative, and discard the independent upper result. */
static inline unsigned ac3_clz_nonzero(uint32_t x)
{
#ifdef _EE
    uint64_t count;
    __asm__("plzcw %0, %1" : "=r"(count) : "r"(x >> 1));
    return (uint32_t)count;
#else
    return __builtin_clz(x);
#endif
}

static inline unsigned ac3_low_bit(uint32_t x)
{
#ifdef _EE
    /* For bit k, the k bits below it are all ones in the mask.
     * This works for bit 31 too. Callers must supply a nonempty mask. */
    const uint32_t mask = (x & (0u - x)) - 1u;
    uint64_t count;
    __asm__("plzcw %0, %1" : "=r"(count) : "r"(mask));
    return 31u - (uint32_t)count;
#else
    return __builtin_ctz(x);
#endif
}

static inline unsigned ac3_low_bit64(uint64_t x)
{
    const uint32_t lo = (uint32_t)x;
    return lo ? ac3_low_bit(lo) : 32u + ac3_low_bit((uint32_t)(x >> 32));
}
#endif

/*
 * ac3/types.h - basic types for the native game code.
 *
 * The game code works on 32-bit guest values (PS1 addresses, fixed-point
 * numbers, packed GPU words). Unsigned 32-bit arithmetic wraps; signed
 * arithmetic is done on explicit casts so that wrapping is well defined
 * (the code is built with -fwrapv as well).
 */
#ifndef AC3_TYPES_H
#define AC3_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(_EE)
/* The same spellings as ps2sdk's tamtypes.h, so the game and ps2sdk headers
 * can be included together (on the EE, uint32_t is `unsigned long`). */
#include <tamtypes.h>
#elif !defined(_EE)
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;
#endif

#define AC3_INLINE static inline __attribute__((always_inline))

/* Sign-extend the low 16 bits of a guest word. */
AC3_INLINE s32 sext16(u32 v) { return (s32)(s16)v; }

/* Sign-extend the low 8 bits of a guest word. */
AC3_INLINE s32 sext8(u32 v) { return (s32)(s8)v; }

#endif

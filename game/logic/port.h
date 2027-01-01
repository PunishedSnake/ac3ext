/*
 * logic/port.h - common header of the game logic (the files under logic/).
 *
 * The game logic was translated from upstream AC3-decomp's C++ by
 * tools/port/cxx2c.py and is being reviewed module by module. This header
 * gives it the core services and the small helpers the translation uses.
 */
#ifndef AC3_LOGIC_PORT_H
#define AC3_LOGIC_PORT_H

#include "ac3/types.h"
#include "ac3/bit_scan.h"
#include "core/guest.h"
#include "core/mem.h"
#include "core/stack.h"
#include "core/state.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- helpers for the translation ---------------------------------------- */

/* Marks code the translator could not convert; must not survive review. */
#define AC3_TODO(what) __ac3_todo_##what

#define AC3_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* std::min / max / clamp / abs / swap (operands of one type, as in C++). */
#define AC3_MIN(a, b) ({ __auto_type a_ = (a); __auto_type b_ = (b); b_ < a_ ? b_ : a_; })
#define AC3_MAX(a, b) ({ __auto_type a_ = (a); __auto_type b_ = (b); a_ < b_ ? b_ : a_; })
#define AC3_CLAMP(v, lo, hi) ({ __auto_type v_ = (v); __auto_type lo_ = (lo); __auto_type hi_ = (hi); \
                                v_ < lo_ ? lo_ : hi_ < v_ ? hi_ : v_; })
#define AC3_ABS(v) ({ __auto_type v_ = (v); v_ < 0 ? -v_ : v_; })
#define AC3_MAX_LIST(first, ...) ({ __typeof__(first) l_[] = { first, __VA_ARGS__ }; __auto_type m_ = l_[0]; \
    for (size_t k_ = 1; k_ < AC3_COUNT(l_); k_++) if (m_ < l_[k_]) m_ = l_[k_]; m_; })
#define AC3_MIN_LIST(first, ...) ({ __typeof__(first) l_[] = { first, __VA_ARGS__ }; __auto_type m_ = l_[0]; \
    for (size_t k_ = 1; k_ < AC3_COUNT(l_); k_++) if (l_[k_] < m_) m_ = l_[k_]; m_; })
/* The AppenDisc's film (tools/ac3lib/appendisc.py): its stream, and the place of
 * the game's table of movies it gets, one the game has for nothing. */
#define STREAM_X49 (0x800u | 487u)
#define MOVIE_X49  5u
#define K_ENGINE_PAGE 0x20u   /* options dialog: first Re-Sublimation page (ports/o2_a/engine_pages.c) */
enum { ENGINE_GRAPHICS, ENGINE_EXTRAS, ENGINE_SAVED, ENGINE_FREE_FLIGHT, ENGINE_LIST, ENGINE_ROUTES, ENGINE_BUILDER, ENGINE_ACES };     /* from there */
#define AC3_SWAP(a, b) do { __auto_type t_ = (a); (a) = (b); (b) = t_; } while (0)

AC3_INLINE u32 AC3_CLZ32(u32 v) { return v ? ac3_clz_nonzero(v) : 32u; }
AC3_INLINE u32 AC3_CTZ32(u32 v) { return v ? ac3_low_bit(v) : 32u; }
AC3_INLINE u32 AC3_CTO32(u32 v) { return AC3_CTZ32(~v); }   /* std::countr_one */

/* ---- operands that translation patches change ----------------------------
 * The fan translations (Load Word Team, Project NEMO) edit a few immediates
 * in the original code: string addresses moved by the new text, a scroll
 * limit for taller credits. The native code reads such an operand from the
 * original instruction, which is still loaded in guest memory, so one build
 * follows whichever translation's data is loaded. JP keeps the value written
 * in the code (`original`); if the word is not the expected instruction, the
 * original value is used. (docs/TECHNICAL_NOTES.md lists the edits.) */
AC3_INLINE s32 patched_imm(u32 insn_at, u32 opcode, s32 original)
{
    const u32 w = mem_r32(insn_at);
    return (w >> 26) == opcode ? (s32)(s16)(w & 0xFFFFu) : original;
}
/* An address loaded by lui/addiu whose addiu (opcode 9) is at insn_at. */
AC3_INLINE u32 patched_addr(u32 insn_at, u32 original)
{
    const u32 hi = (original + 0x8000u) & 0xFFFF0000u;
    return hi + (u32)patched_imm(insn_at, 9, (s32)(original - hi));
}

/* Logging (upstream log::warn/info/error): silent in the game. */
#define AC3_LOG_WARN(...)  ((void)0)
#define AC3_LOG_INFO(...)  ((void)0)
#define AC3_LOG_ERROR(...) ((void)0)
#define AC3_LOG_DEBUG(...) ((void)0)

#include "logic/geom.h"

/* ---- wrapping arithmetic (MIPS semantics) -------------------------------- */
AC3_INLINE s32 wrap_add(s32 a, s32 b) { return (s32)((u32)a + (u32)b); }
AC3_INLINE s32 wrap_sub(s32 a, s32 b) { return (s32)((u32)a - (u32)b); }
AC3_INLINE s32 wrap_neg(s32 a)        { return (s32)(0u - (u32)a); }
AC3_INLINE s32 wrap_mul(s32 a, s32 b) { return (s32)((u32)a * (u32)b); }
AC3_INLINE u32 wrap_shl(u32 v, u32 s) { return v << (s & 31u); }
AC3_INLINE u32 wrap_shr(u32 v, u32 s) { return v >> (s & 31u); }
AC3_INLINE s32 wrap_sar(s32 v, u32 s) { return v >> (s & 31u); }

/* HI/LO results of MULT, MULTU, DIV, DIVU */
typedef struct HiLo { u32 hi, lo; } HiLo;
AC3_INLINE HiLo wrap_mult(s32 a, s32 b)
{
    const u64 r = (u64)((s64)a * (s64)b);
    return (HiLo){ (u32)(r >> 32), (u32)r };
}
AC3_INLINE HiLo wrap_multu(u32 a, u32 b)
{
    const u64 r = (u64)a * (u64)b;
    return (HiLo){ (u32)(r >> 32), (u32)r };
}
AC3_INLINE HiLo wrap_div(s32 n, s32 d)
{
    if (d == 0) return (HiLo){ (u32)n, n >= 0 ? 0xFFFFFFFFu : 1u };
    if ((u32)n == 0x80000000u && d == -1) return (HiLo){ 0u, 0x80000000u };
    return (HiLo){ (u32)(n % d), (u32)(n / d) };
}
AC3_INLINE HiLo wrap_divu(u32 n, u32 d)
{
    if (d == 0) return (HiLo){ n, 0xFFFFFFFFu };
    return (HiLo){ n % d, n / d };
}

/* ---- guest memory bulk helpers (upstream Memory::copy / fill) ------------ */
AC3_INLINE void mem_copy(u32 dst, u32 src, u32 n)
{
    for (u32 i = 0; i < n; ++i) mem_w8(dst + i, mem_r8(src + i));
}
AC3_INLINE void mem_fill(u32 dst, u8 v, u32 n)
{
    u8 *p = mem_ptr(dst, n);
    if (p) { memset(p, v, n); return; }
    for (u32 i = 0; i < n; ++i) mem_w8(dst + i, v);
}
void mem_extend(void);   /* the optional extended area (far terrain enhancement) */

/* ---- the renderer ---------------------------------------------------------- */
u32 effect_slot(u32 slot);     /* (ports/exe_e/weather_particles.c) */
extern u16 g_proj_frac[256];   /* terrain/model projected vertex slots (work + 32 + 16 i) */
extern u16 g_model_frac[256];  /* model screens (work + 16 + 4 i) */
#include "ac3/far_vu.h"
#include "ac3/gs_rec.h"
#include "ac3/far_mesh.h"
/* Shared coverage for the CPU outline and VU detail picker. */
#define TERRAIN_GUARD_SCALE 1.10f
extern u32 g_map_generation, g_grid_revision;
void far_grid_changed(u32 x, u32 z);
void display_retire_geometry(void);
void display_begin_world(u32 ot, u32 buf);
void display_begin_ground(u32 arena);
int display_near_again(u32 ot_entry, const FarVuFrame *frame, const float (*o)[3], u32 n);
/* The camera of the tick whose picture between is being drawn (smooth.c) */
typedef struct { int known; s32 pos[3]; s16 ang[3], rot[9]; } TickView;
extern TickView g_tick_view;
/* One ground for both pictures of a tick (far_terrain.c). GROUND_TWO: the lists
 * being made serve this picture and the tick's own; GROUND_AGAIN: they are there. */
enum { GROUND_ALONE, GROUND_TWO, GROUND_AGAIN };
extern int g_ground;
int ground_pair(s32 near_cut, bool can);
/* (GROUND_TWO) the other camera's outline of the near tiles, and where its grid begins (terrain_draw) */
typedef struct { u32 outline; s32 origin_x, origin_z; } OtherEye;
extern OtherEye g_other_eye;
void terrain_begin_picture(u32 ot, u32 buf);

/* Scenery has 16-bit vertex depths but only 4094 world buckets. Retain
 * the real depth for GS Z and perspective even in the last bucket. */
#define SCENERY_LIMIT 57344
static inline u32 scenery_slot(u32 depth) { return AC3_MIN(depth >> 3, 4093u); }

void display_far_vu(u32 ot_base, u32 ot_entry, const FarVuFrame *frame, const FarVuTile *tiles, u32 n);
void model_native_flush(u32 ot, s32 slot, bool visible, u32 local_table);
void display_native_poly(u32 ot, u32 slot, const u32 *words, u32 n, const u16 *frac, const u16 *vz, u32 zs);
void display_native_local(u32 ot, u32 slot, u32 node, const u32 *words, u32 n, const u16 *frac, const u16 *vz, u32 zs);

/* Widescreen: X squeeze of projections during the 3D passes (16.16) */
extern s32 g_view_squeeze;
/* VIEW DISTANCE EXTENDED: the land, the haze and the fog bands end at so many times the original's distance */
#define VIEW_REACH (g_view_distance ? 4 : 1)

/* ---- hardware services ---------------------------------------------------- */
#define PSX_HW_PRESENT 1
#include "logic/hw_api.h"

/* ---- game state and functions ---------------------------------------------- */
#include "logic/game_consts.h"
#include "logic/game_types.h"

/* PC-only interpolation state (upstream smooth.cpp): opaque here. */
typedef struct SmoothState SmoothState;
#include "logic/game_vars.h"
#include "logic/settings.h"

/* FRAME RATE 60 (smooth.c): the picture between two ticks shows what grows or
 * turns with a count of ticks half a tick younger. Twice the count, or twice
 * less one: a producer scales by half as much. */
extern int g_smooth_half;
extern int g_smooth_same;      /* (tests, smooth.c) */
extern int g_smooth_now;       /* the draw passes run for that picture: no sounds, calls, scripts; those are the tick's own */
AC3_INLINE s32 half_ticks(s32 count) { return 2 * count - (g_smooth_half && count > 0); }

#include "logic/free_flight.h"

/* Guest registers a function called by address hands back to its caller
 * besides v0 (upstream Game::port_regs). */
extern PortRegs g_port_regs;
AC3_INLINE void port_regs_set(u32 n, u32 v)
{
    g_port_regs.mask |= 1u << n;
    g_port_regs.value[n] = v;
}
#include "logic/game_protos.h"

#endif

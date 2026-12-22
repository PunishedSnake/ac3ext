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
#define K_ENGINE_PAGE 0x20u   /* options dialog: first Re-Sublimation settings page (logic/settings.h) */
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

/* ---- GTE (geometry coprocessor) ------------------------------------------- */
/* Register transfers, inline: the GTE's register file is plain memory here
 * (game/platform/gte.c); only the registers with side effects or packed
 * reads go out of line. Same results as the GTE's MTC2/MFC2/CTC2/CFC2. */
extern u32 g_gte_file[64];   /* data 0-31, control 32-63 */
u32  gte_mfc2_slow(u32 reg);
void gte_mtc2_slow(u32 reg, u32 value);
void gte_ctc2_slow(u32 reg, u32 value);
AC3_INLINE u32 gte_mfc2(u32 reg)
{
    reg &= 31;
    switch (reg) {
    case 1: case 3: case 5: case 8: case 9: case 10: case 11:
        return (u32)(s32)(s16)g_gte_file[reg];
    case 7: case 16: case 17: case 18: case 19:
        return g_gte_file[reg] & 0xFFFF;
    case 15: return g_gte_file[14];
    case 28: case 29: case 31: return gte_mfc2_slow(reg);
    }
    return g_gte_file[reg];
}
AC3_INLINE void gte_mtc2(u32 reg, u32 value)
{
    reg &= 31;
    if (reg == 15 || reg == 28 || reg == 29 || reg == 31) gte_mtc2_slow(reg, value);
    else g_gte_file[reg] = value;
}
AC3_INLINE u32 gte_cfc2(u32 reg)
{
    reg &= 31;
    switch (reg) {
    case 4: case 12: case 20: case 26: case 27: case 29: case 30:
        return (u32)(s32)(s16)g_gte_file[32 + reg];
    }
    return g_gte_file[32 + reg];
}
AC3_INLINE void gte_ctc2(u32 reg, u32 value)
{
    reg &= 31;
    if (reg == 31) gte_ctc2_slow(reg, value);
    else g_gte_file[32 + reg] = value;
}
void gte_op_slow(u32 command);
/* The command words the game uses, each with its own native function
 * (platform/gte.c); gte_op calls it when its command is a constant. */
#include "ac3/gte_ks.h"
#define GTE_K_DECL(x) void gte_k_##x(void);
GTE_KS(GTE_K_DECL)
/* A GTE command. NCLIP (the commonest: ~830k in a minute of flight) inline,
 * exactly as the GTE: MAC0 from the three screen points, its overflow flags,
 * FLAG rebuilt for this command alone; everything else out of line. */
AC3_INLINE void gte_op(u32 command)
{
    if ((command & 0x3F) != 0x06) {
        if (__builtin_constant_p(command)) switch (command) {
#define GTE_K_CASE(x) case 0x##x##u: gte_k_##x(); return;
            GTE_KS(GTE_K_CASE)
#undef GTE_K_CASE
        }
        gte_op_slow(command);
        return;
    }
    const s32 x0 = (s16)g_gte_file[12], y0 = (s16)(g_gte_file[12] >> 16);
    const s32 x1 = (s16)g_gte_file[13], y1 = (s16)(g_gte_file[13] >> 16);
    const s32 x2 = (s16)g_gte_file[14], y2 = (s16)(g_gte_file[14] >> 16);
    const s64 m = (s64)(x0 * y1) + (x1 * y2) + (x2 * y0) - (s64)(x0 * y2) - (x1 * y0) - (x2 * y1);
    u32 flag = 0;
    if (((u64)m + (1ull << 31)) >> 32) flag = (m > 0 ? 1u << 16 : 1u << 15) | 0x80000000u;
    g_gte_file[24] = (u32)m;
    g_gte_file[32 + 31] = flag;
}
void gte_rtpt_group(const u32 g[5], u32 out[7]);   /* RTPT on a stored vertex group */
s32  gte_nclip3(u32 s0, u32 s1, u32 s2);            /* SXY0..2 set, NCLIP, MAC0 */
/* Native enhancements (game/platform/gte.c): fast projection with sub-pixel
 * fractions, and the packet side channel that carries them to the GS. */
extern int gte_fast_on;
void gte_light_list(int begin);
void gte_rtpt_group_fast(const u32 g[5], u32 out[7], u16 frac[3]);
void gte_project_model_fast(const uint32_t *src, uint32_t groups, uint32_t *xy, uint16_t *sz, uint16_t *frac);
void gte_project_stream_fast(const u32 *src, s32 count, u32 *dst, u16 *frac, int max_slots);
void gte_packet_note(u32 cmd_addr, const u16 *frac, int n);
/* the same with the corners' own depths (SZ in the terrain's scale; kind:
 * NOTE_DEPTH_*, ac3/gs_rec.h), for packets of the frame's stage */
void gte_packet_note_depth(u32 cmd_addr, const u16 *frac, const u16 *z, int n, int kind);
extern int g_own_depth;        /* (draw_records.c) */
u32 effect_slot(u32 slot);     /* (ports/exe_e/weather_particles.c) */
u32  gte_value_frac(u32 xy);   /* fraction of a projected value, 0 if unknown */
extern u16 g_proj_frac[256];   /* terrain/model projected vertex slots (work + 32 + 16 i) */
extern u16 g_model_frac[256];  /* model screens (work + 16 + 4 i) */
/* Native polygons (runtime/src/gpu.c): command words for an ordering-table
 * entry kept outside guest RAM; g_native_polys is set when the GPU front end
 * takes them. */
extern int g_native_polys;
void display_far_band(s32 start, s32 end);   /* far terrain fade band, depth / 4 */
#include "ac3/far_vu.h"
#include "ac3/gs_rec.h"
#include "ac3/far_mesh.h"
int display_far_vu_ok(void);                  /* the far rings can go to VU1 (ac3/far_vu.h) */
/* Shared coverage for the CPU outline and VU detail picker. */
#define TERRAIN_GUARD_SCALE 1.10f
extern u32 g_map_generation, g_grid_revision;
void far_grid_changed(u32 x, u32 z);
void display_retire_geometry(void);
void display_begin_world(u32 ot, u32 buf);
void terrain_begin_picture(u32 ot, u32 buf);

/* Scenery has 16-bit vertex depths but only 4094 world buckets. Retain
 * the real depth for GS Z and perspective even in the last bucket. */
#define SCENERY_LIMIT 57344
static inline u32 scenery_slot(u32 depth) { return AC3_MIN(depth >> 3, 4093u); }

static inline u32 terrain_fade_band(int tile) { return tile ? 1u : 0u; }
void display_far_vu(u32 ot_base, u32 ot_entry, const FarVuFrame *frame, const FarVuTile *tiles, u32 n);
void model_native_flush(u32 ot, s32 slot, bool visible, u32 local_table);
/* VU1 terrain (runtime/src/gpu/gpu_hooks.c): a tile's list for VU1, then its
 * quads one by one (0: draw it the usual way) */
int vu_terrain_begin(u32 ot, u32 verts, u32 nverts, int gouraud, const s32 fc[3]);
int vu_terrain_quad(u32 polygon, u32 slot);   /* ports/exe_c/model_polygons.c */
int vu_terrain_quad_p(const u32 *polygon, const u32 *verts, u32 slot);   /* the same, from host pointers */
void display_native_poly(u32 ot, u32 slot, const u32 *words, u32 n, const u16 *frac, s32 depth, u32 fade,
                         const u16 *vz, u32 band);
void display_native_local(u32 ot, u32 slot, u32 node, const u32 *words, u32 n, const u16 *frac, s32 depth, const u16 *vz);

/* State of upstream's PC-renderer extensions to the GTE: inactive here. */
struct gte_exact { float sx, sy, vz, vx, vy; bool ok; };
typedef struct gte_exact Exact;
#define g_gte_precise     false
/* Widescreen: X squeeze of projections during the 3D passes (16.16) */
extern s32 gte_x_squeeze;
#define g_gte_x_squeeze   gte_x_squeeze
extern struct gte_exact g_gte_exact_fifo[3];

/* ---- hardware services ---------------------------------------------------- */
#define PSX_HW_PRESENT 1
#include "logic/hw_api.h"

/* ---- game state and functions ---------------------------------------------- */
#include "logic/game_consts.h"
#include "logic/game_types.h"

/* PC-only interpolation state (upstream smooth.cpp): opaque here. */
typedef struct SmoothPose SmoothPose;
typedef struct SmoothState SmoothState;
#include "logic/game_vars.h"
#include "logic/settings.h"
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

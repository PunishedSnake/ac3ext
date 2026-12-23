/*
 * ports/exe_b/hud_layer.h - lines, two-line strokes and signs collected by
 * the lock-on marks and the landing aid while they go through their
 * targets, then drawn kind by kind, each kind from its last to its first.
 */
#ifndef AC3_LOGIC_PORTS_EXE_B_HUD_LAYER_H
#define AC3_LOGIC_PORTS_EXE_B_HUD_LAYER_H

#include "logic/hud_draw.h"

#define K_BLIPS (0x800C67A0u)
#define K_RELATIONS (0x800C6ED0u)

typedef struct { u32 rgb, a, b, c; } HudStroke;     /* (a line's c is not used) */
typedef struct { u32 lines, strokes; HudStroke line[128], stroke[128]; } HudLayer;

AC3_INLINE void layer_line(HudLayer *l, u32 rgb, u32 a, u32 b) { if (l->lines < 128) l->line[l->lines++] = (HudStroke){ rgb, a, b, 0 }; }
AC3_INLINE void layer_stroke(HudLayer *l, u32 rgb, u32 a, u32 b, u32 c) { if (l->strokes < 128) l->stroke[l->strokes++] = (HudStroke){ rgb, a, b, c }; }
static inline void layer_draw_strokes(const HudLayer *l) { for (u32 i = l->strokes; i-- > 0; ) hud_line2(l->stroke[i].rgb, l->stroke[i].a, l->stroke[i].b, l->stroke[i].c); }
static inline void layer_draw_lines(const HudLayer *l) { for (u32 i = l->lines; i-- > 0; ) hud_line(l->line[i].rgb, l->line[i].a, l->line[i].b); }

#endif

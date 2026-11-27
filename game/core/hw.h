/*
 * core/hw.h - the hardware services the game uses.
 *
 * The original program reached the hardware only through Sony's PsyQ
 * libraries (libgpu, libetc, libspu, libcd, libpad, libcard, libapi). The
 * native game calls the same services here, by library function, with
 * arguments that are guest addresses of the original structures (DISPENV,
 * DRAWENV, ordering tables, ...).
 *
 * The platform layer implements them: on the PS2 on top of ps2sdk (GS, SPU2,
 * CDVD, pads, memory cards); on the host test build by forwarding to
 * upstream AC3-decomp's PS1 machine model (tools/reference/hybrid).
 *
 * Only the services the native code calls so far are declared; the list
 * grows with the port.
 */
#ifndef AC3_CORE_HW_H
#define AC3_CORE_HW_H

#include "ac3/types.h"

/* libetc VSync(mode): mode 0 waits for the next vertical blank, n > 0 waits
 * n blanks since the last call, -1 returns the blank counter. */
u32  psx_vsync(s32 mode);

/* libgpu SetDispMask(on): display enable. */
void psx_set_disp_mask(u32 on);

/* libgpu PutDispEnv(env): program the display from a DISPENV at `env`. */
void psx_put_disp_env(u32 env);

/* libgpu PutDrawEnv(env): send a DRAWENV's prepared packet (see
 * display_build_draw_env_packet) to the GPU. */
void psx_put_draw_env(u32 env);

/* libgpu DrawOTag(ot): draw the primitive list linked from ordering table entry `ot`. */
void psx_draw_otag(u32 ot);

/* libapi GetRCnt(spec): read a root counter (timer). */
u32  psx_get_rcnt(u32 spec);

#endif

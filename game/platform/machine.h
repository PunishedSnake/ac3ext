/*
 * platform/machine.h - the core PsyQ-level services: the logical field clock,
 * BIOS events, interrupt/DMA callback registration, root counters, display
 * and drawing environments, and the libpad protocol.
 *
 * The game counts fields (vertical blanks). This layer advances that logical
 * clock exactly as the PS1 would: every field polls the pads, steps the CD
 * and pumps the sound, so the game behaves the same on the PS2 as on the
 * host test build. Real vertical blanks only pace it (see docs/PLATFORM.md).
 *
 * The devices it drives (GPU, CD, SPU, MDEC) are reached through the dev_*
 * interface below; each backend (host reference, PS2) provides it.
 *
 * Behaviour follows upstream AC3-decomp's machine/machine.cpp (used with the
 * author's permission), rewritten in C.
 */
#ifndef AC3_PLATFORM_MACHINE_H
#define AC3_PLATFORM_MACHINE_H

#include "ac3/types.h"

/* One controller as the game sees it: a PS1 pad report. */
struct psx_pad {
    u8  connected;
    u8  type;            /* 0x41 digital, 0x73 DualShock analog */
    u16 buttons;         /* PAD_* bits, 1 = held (the report is inverted) */
    u8  lx, ly, rx, ry;  /* sticks, 0x80 = centre */
};

/* Pad button bits, in PS1 report order. */
enum {
    PAD_SELECT = 1u << 0,  PAD_L3 = 1u << 1,     PAD_R3 = 1u << 2,     PAD_START = 1u << 3,
    PAD_UP = 1u << 4,      PAD_RIGHT = 1u << 5,  PAD_DOWN = 1u << 6,   PAD_LEFT = 1u << 7,
    PAD_L2 = 1u << 8,      PAD_R2 = 1u << 9,     PAD_L1 = 1u << 10,    PAD_R1 = 1u << 11,
    PAD_TRIANGLE = 1u << 12, PAD_CIRCLE = 1u << 13, PAD_CROSS = 1u << 14, PAD_SQUARE = 1u << 15,
};

/* BIOS event descriptor state (OpenEvent/EnableEvent/TestEvent). */
enum {
    EVENT_DISABLED = 0x1000,   /* opened, not enabled */
    EVENT_ENABLED  = 0x2000,   /* waiting for its cause */
    EVENT_READY    = 0x4000,   /* cause occurred, not yet tested */
};
/* Event mode: call the handler instead of marking the event ready. */
#define EVENT_MODE_CALLBACK 0x1000u

struct psx_event {
    u8  used;
    u32 cls, spec, mode, func, state;
};

/* The machine state the core services keep. */
struct psx_machine {
    u32 field;              /* logical vertical blank counter */
    u32 vsync_ref;          /* field of the last VSync() call (VSync(n) is relative to it) */
    u32 disp_env, draw_env; /* guest addresses of the last DISPENV / DRAWENV */

    struct psx_event events[32];
    s32 critical_depth;     /* EnterCriticalSection nesting */
    u32 dma_handler[8];     /* DMACallback(ch) */
    u32 irq_handler[16];    /* InterruptCallback(irq) */
    u32 vsync_hook;         /* VSyncCallback */
    u32 intr_mask;
    u8  callbacks_stopped;  /* StopCallback .. RestartCallback */
    u32 pad_com;            /* PadEnableCom mode */

    struct psx_pad pads[2];

    /* Frontend hooks (may be null): called before a field ends, to read the
     * controllers for the new field, and after the field's devices stepped. */
    void (*on_vblank)(u32 field);
    void (*poll_input)(u32 field, struct psx_pad pads[2]);
    void (*on_field)(void);
    void (*on_draw)(u32 ot);
};

extern struct psx_machine g_psx;

/* Starts with pad 1 connected as a DualShock, everything else cleared. */
void psx_machine_init(void);

/* Advances the logical clock by one field. */
void psx_field_advance(void);

/* BIOS DeliverEvent(class, spec): devices (CD, memory card) report causes. */
void psx_deliver_event(u32 cls, u32 spec);

/* ---- device interface, provided by the backend ---------------------- */

/* GPU (libgpu level, arguments are guest addresses). */
void dev_gpu_put_disp_env(u32 env);
void dev_gpu_put_draw_env(u32 env);
void dev_gpu_get_disp_env(u32 env);     /* copies the current DISPENV to env */
void dev_gpu_get_draw_env(u32 env);
void dev_gpu_draw_otag(u32 ot);
void dev_gpu_draw_prim(u32 prim);
void dev_gpu_clear_image(u32 rect, u32 r, u32 g, u32 b);
void dev_gpu_load_image(u32 rect, u32 src);
void dev_gpu_store_image(u32 rect, u32 dst);
void dev_gpu_move_image(u32 rect, u32 x, u32 y);
void dev_gpu_reset_graph(u32 mode);
void dev_gpu_set_disp_mask(u32 on);

/* CD: one field of drive time; fields still owed for a read the game is
 * blocked on; keep a movie stream fed. */
void dev_cd_tick(void);
int  dev_cd_debt_frames(void);
void dev_cd_stream_ahead(void);

/* SPU: mix one field of sound. */
void dev_spu_pump(void);

/* MDEC: start decoding a run-length buffer. */
void dev_mdec_in(u32 buf, u32 mode);

#endif

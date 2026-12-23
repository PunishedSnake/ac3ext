/* What the device layer offers the game (docs/PLATFORM.md). */
#ifndef AC3_DEVICES_H
#define AC3_DEVICES_H

#include <stdint.h>

/* ---- GPU front end (gpu.c); what is drawn: ac3/gs_rec.h ---- */
void     gpu_vblank(void);
void     gpu_reset(void);
void     gpu_display_on(int on);
void     gpu_display_start(uint32_t x, uint32_t y);
void     gpu_display_mode(uint32_t mode);

/* ---- Display (display.c) ---- */
int  display_init(void);
void display_present(uint32_t disp_start, uint32_t disp_mode, int disp_off);
int  display_paces(void);                            /* 1 if present() waits for the real VSync */
uint64_t rt_time_us(void);                           /* monotonic microseconds since boot */

/* ---- Profiling (EE COP0 Count, 294.912 MHz; host: monotonic ns) ---- */
enum { PROF_RASTER, PROF_PRESENT, PROF_VSYNC_WAIT, PROF_CD, PROF_MDEC, PROF_UPLOAD, PROF_GSB, PROF_SPU, PROF_COUNT };
uint32_t prof_now(void);
void     prof_add(int bucket, uint32_t start);
void     prof_frame(void);

#endif

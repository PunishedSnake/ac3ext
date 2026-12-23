/* What the device layer offers the game (docs/PLATFORM.md). */
#ifndef AC3_DEVICES_H
#define AC3_DEVICES_H

#include <stdint.h>

/* ---- GPU front end (gpu.c) ---- */
uint32_t gpu_read(uint32_t port);                    /* 0 = GPUREAD, 4 = GPUSTAT */
void     gpu_write(uint32_t port, uint32_t value);   /* 0 = GP0, 4 = GP1 */
void     gpu_vblank(void);
void     gpu_dma_block(uint32_t addr, uint32_t words, int to_gpu);
void     gpu_dma_linked_list(uint32_t addr);
void     gpu_draw_state(uint32_t *texpage, uint32_t *area_tl, uint32_t *area_br, uint32_t *offset);
void     irq_raise(int line);
enum { RT_IRQ_GPU = 1 };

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

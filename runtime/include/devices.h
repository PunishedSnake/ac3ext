/* PS1 devices modelled by the runtime. Register windows (physical):
 *   1F801070 I_STAT / I_MASK      irq.c
 *   1F801080 DMA channels, DPCR, DICR   dma.c
 *   1F801100 root counters 0-2     timers.c
 *   1F801800 CD-ROM controller     cdrom.c
 *   1F801810 GPU GP0/GP1           gpu.c
 */
#ifndef AC3_DEVICES_H
#define AC3_DEVICES_H

#include <stdint.h>
#include "cpu_state.h"

/* ---- Interrupts (irq.c) ---- */
enum {
    RT_IRQ_VBLANK = 0, RT_IRQ_GPU = 1, RT_IRQ_CDROM = 2, RT_IRQ_DMA = 3,
    RT_IRQ_TMR0 = 4, RT_IRQ_TMR1 = 5, RT_IRQ_TMR2 = 6, RT_IRQ_PAD = 7, RT_IRQ_SIO = 8, RT_IRQ_SPU = 9,
};
extern uint32_t g_istat, g_imask;
void sio0_deliver_ack(void);
/* SPU (spu.c) and audio output (audio_out.c) */
uint32_t spu_read(uint32_t off, int width);
void     spu_write(uint32_t off, uint32_t value, int width);
void     spu_dma(uint32_t addr, uint32_t words, int to_spu);
void     spu_cd_push(int16_t l, int16_t r);
uint32_t spu_cd_queued(void);
void     spu_vblank(void);
int      audio_out_init(void);
/* memory card (memcard.c) */
void     memcard_init(void);
int      memcard_present(int port);
int      memcard_read(int port, uint32_t sector, uint8_t *dst);
int      memcard_write(int port, uint32_t sector, const uint8_t *src);
void     memcard_vblank(void);
int      mc_open(const char *path, uint32_t mode);      /* BIOS "bu00:" files */
int      mc_is_fd(int fd);
int      mc_rw(int fd, uint32_t guest, uint32_t len, int write);
int      mc_lseek(int fd, int32_t off, int whence);
void     mc_close(int fd);
int      mc_firstfile(const char *path, uint32_t direntry);
int      mc_nextfile(uint32_t direntry);
int      mc_erase(const char *path);
int      mc_rename(const char *from, const char *to);
void     audio_out_push(const int16_t *lr, uint32_t frames);
void rt_edge_poke(void);         /* next block edge takes the slow path (irq.c) */   /* lands a pending controller /ACK (IRQ7) */
void     irq_raise(int line);
void     psx_check_interrupts_at(CPUState *cpu, uint32_t resume_pc);
uint64_t rt_time_us(void);
uint64_t rt_cycles(void);                  /* guest CPU cycles since boot */                 /* monotonic microseconds since boot */
void     irq_hook_set(uint32_t jmpbuf);      /* BIOS HookEntryInt */
void     irq_return_from_exception(CPUState *cpu);   /* BIOS ReturnFromException */
int      irq_in_exception(void);
uint32_t irq_hook_get(void);
extern uint32_t g_irq_taken;
void     irq_enqueue_handler(int prio, uint32_t entry);  /* BIOS SysEnqIntRP */
void     irq_dequeue_handler(int prio, uint32_t entry);  /* BIOS SysDeqIntRP */

/* ---- Root counters (timers.c) ---- */
uint32_t timers_read(uint32_t off, int width);
void     timers_write(uint32_t off, uint32_t value, int width);
void     timers_tick(uint64_t now_us);

/* ---- DMA (dma.c) ---- */
uint32_t dma_read(uint32_t off);
void     dma_write(uint32_t off, uint32_t value);

/* ---- CD-ROM (cdrom.c) ---- */
int      cdrom_open(const char *image_name);
uint8_t  cdrom_read(uint32_t port);
void     cdrom_write(uint32_t port, uint8_t value);
void     cdrom_tick(uint64_t now_us);
uint32_t cdrom_dma_read_word(void);          /* DMA3 */

/* ---- SIO0 pad / memory card (sio0.c) and input (input.c) ---- */
uint32_t sio0_read(uint32_t off, int width);
void     sio0_write(uint32_t off, uint32_t value, int width);
void     input_vblank(void);

/* ---- MDEC (mdec.c) ---- */
uint32_t mdec_read(uint32_t port);
uint32_t mdec_read_bulk(uint32_t *dst, uint32_t n);           /* 0 = data out, 4 = status */
void     mdec_write(uint32_t port, uint32_t value);   /* 0 = command/param, 4 = control */

/* ---- GPU (gpu.c) ---- */
uint32_t gpu_read(uint32_t port);            /* 0 = GPUREAD, 4 = GPUSTAT */
void     gpu_write(uint32_t port, uint32_t value);   /* 0 = GP0, 4 = GP1 */
void     gpu_vblank(void);
void     gpu_dma_block(uint32_t addr, uint32_t words, int to_gpu);
void     gpu_dma_linked_list(uint32_t addr);
void     gpu_draw_state(uint32_t *texpage, uint32_t *area_tl, uint32_t *area_br, uint32_t *offset);

/* ---- Display (display.c) and pad (input.c) ---- */
int  display_init(void);
void display_present(uint32_t disp_start, uint32_t disp_mode, int disp_off);
int  display_paces(void);                     /* 1 if present() waits for the real VSync */
int  input_init(void);

/* ---- Profiling (EE COP0 Count, 294.912 MHz; host: monotonic ns) ---- */
/* PROF_PC builds: tag runtime services for the guest-PC sampler (prof.c) */
#if defined(_EE) && defined(AC3_PROF_PC)
extern volatile uint32_t g_prof_where;
#define PROF_IN(n)  uint32_t prof_where_saved_ = g_prof_where; g_prof_where = (n)
#define PROF_OUT()  (g_prof_where = prof_where_saved_)
#else
#define PROF_IN(n)  ((void)0)
#define PROF_OUT()  ((void)0)
#endif
/* fine-grained cycle counters (per GTE op, GP0 command, MDEC stage): make PROF_DETAIL=1 */
#ifdef AC3_PROF_DETAIL
#define PROF_D(...) __VA_ARGS__
#else
#define PROF_D(...)
#endif
enum { PROF_RASTER, PROF_PRESENT, PROF_VSYNC_WAIT, PROF_CD, PROF_MDEC, PROF_UPLOAD, PROF_GSB, PROF_SPU, PROF_GTE, PROF_COUNT };
uint32_t prof_now(void);
void     prof_add(int bucket, uint32_t start);
void     prof_frame(void);
void     prof_pc_init(void);
void     prof_pc_dump(void);                     /* called once per guest VBlank */

/* Nested guest execution (main.c): run until *stop becomes nonzero. */
void rt_run(CPUState *cpu, volatile int *stop);
/* Call a guest function and return when it returns to the caller. */
uint32_t rt_call_guest(CPUState *cpu, uint32_t addr, uint32_t a0, uint32_t a1);
#define RT_RETURN_MAGIC 0xBFC0FFF0u

#endif

/* AC3ext PS2 runtime: shared internals.
 *
 * The generated code (psxrecomp static output) is compiled against psxrecomp's
 * public headers (cpu_state.h, psx_runtime.h). This runtime implements the
 * symbols that code needs, natively for the PS2 EE.
 */
#ifndef AC3RT_H
#define AC3RT_H

#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include "cpu_state.h"
#include "devices.h"

/* ---- Guest memory (PS1 physical map) -------------------------------------- */
#define PSX_RAM_SIZE        0x00200000u   /* 2 MB, mirrored through 0x00800000 */
#define PSX_RAM_MIRROR_END  0x00800000u
#define PSX_SCRATCH_BASE    0x1F800000u
#define PSX_SCRATCH_SIZE    0x00000400u
#define PSX_IO_BASE         0x1F801000u
#define PSX_IO_SIZE         0x00002000u
#define PSX_PAGE_SHIFT      6u            /* code-write tracking granularity: 64-byte lines */
#define PSX_PAGES           (PSX_RAM_SIZE >> PSX_PAGE_SHIFT)

extern uint8_t g_ram[PSX_RAM_SIZE];          /* storage */
extern uint8_t *g_psx_ram;                  /* psxrecomp's name for it (psx_cyc.h) */
extern uint32_t g_psx_ram_mask;
extern uint8_t g_psx_scratch[PSX_SCRATCH_SIZE];

static inline uint32_t psx_phys(uint32_t addr) { return addr & 0x1FFFFFFFu; }

/* Code-page write tracking for the static dispatcher's CRC gate. */
extern uint8_t  g_code_watch[PSX_PAGES];   /* 1 = line holds dispatchable code */
extern uint32_t g_code_gen[PSX_PAGES];     /* bumped on any write to a watched line */
extern uint32_t g_code_gen_any;
extern uint32_t g_guest_writes;          /* guest stores outside the current stack frame */
extern CPUState *g_rt_cpu;
void ram_write_block(uint32_t addr, const uint32_t *src, uint32_t words);
void ram_read_block(uint32_t addr, uint32_t *dst, uint32_t words);            /* bumped on any write to any watched page */

uint32_t psx_read_word(uint32_t addr);
uint16_t psx_read_half(uint32_t addr);
uint8_t  psx_read_byte(uint32_t addr);
void     psx_write_word(uint32_t addr, uint32_t value);
void     psx_write_half(uint32_t addr, uint16_t value);
void     psx_write_byte(uint32_t addr, uint8_t value);

/* I/O register space (0x1F801000-0x1F802FFF); handlers in io.c */
uint32_t io_read(uint32_t phys, int width);
void     io_write(uint32_t phys, uint32_t value, int width);

/* ---- Storage (storage.c) ---- */
const char *storage_init(const char *override, const char *boot);   /* folder holding the game files, or NULL */
int storage_read_only(void);   /* the game files are on a disc */
FILE       *storage_open(const char *name);
FILE       *storage_open_mode(const char *name, const char *mode);

/* ---- Boot / loop ----------------------------------------------------------- */
int  exe_load(CPUState *cpu, const char *name, uint32_t sp);
int  bios_hle_dispatch(CPUState *cpu);       /* 1 if pc was a BIOS vector and was handled */
void rt_fatal(const char *fmt, ...) __attribute__((noreturn, format(printf, 1, 2)));
void rt_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

/* Static dispatcher (generated overlays_static.c) */
int psx_overlay_dispatch(CPUState *cpu, uint32_t addr);

#endif

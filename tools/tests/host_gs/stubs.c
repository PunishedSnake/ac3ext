#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/mman.h>
#include "runtime/include/gpu_internal.h"
#include "game/platform/ps2/hardware_stats.h"
#ifndef HOST_FLIGHT                                /* (flight.c has the game and its GPU front end) */
struct hardware_stats hw_stats;
int gpu_hud_squeeze(const RasterState *rs, int *a, int *b, int *c, int *d) { return 0; }
void psx_cd_catch_up(void) {}
/* (no pool: blocks from the heap, never given back, no memory of evicted tiles) */
#include "game/include/ac3/emotion_pool.h"
EpStats ep_stats;
int ep_group(EpHandle *h, void **parts, const uint32_t *sizes, unsigned count, unsigned tag)
{
    for (unsigned i = 0; i < count; ++i) { parts[i] = calloc(1, sizes[i]); h[i] = 1; }
    return 1;
}
void ep_group_release(EpHandle *h, unsigned count) { memset(h, 0, count * sizeof *h); }
void ep_victim_reset(void) {}
void ep_victim_read(void) {}
void ep_victim_flight(void) {}
void ep_victim_drop(unsigned tile) {}
void ep_victim_save(unsigned tile, uint32_t version, const void *pixels, unsigned incoming) {}
int ep_victim_take(unsigned tile, uint32_t version, void *pixels) { return 0; }
void gsb_note_image() {}
#endif
uint16_t g_dump[512][1024];                    /* PS1 VRAM as it should be */
int AddIntcHandler(int a, void *b, int c) { return 0; }
void EnableIntc(int a) {}
void ExitHandler(void) {}
void SetGsCrt(int a, int b, int c) {}
int dma_channel_fast_waits(int c) { return 0; }
int dma_channel_initialize(int c, void *h, int f) { return 0; }
unsigned long long sent_qw, sent_ref; unsigned sends;
static uint64_t rb_blt, rb_pos, rb_reg;
int dma_channel_send_normal(int c, const uint64_t *d, int n, int a, int b) { rb_blt = d[2]; rb_pos = d[4]; rb_reg = d[6]; return 0; }
/* the PS1 VRAM image: CT16 at page 424, 704 wide, x from 320 */
int dma_channel_receive_normal(int c, void *to, int bytes, int f, int s)
{
    uint8_t *alias = (uint8_t *)((uintptr_t)to | 0x20000000u);
    const int w = rb_reg & 0xFFF, h = (rb_reg >> 32) & 0xFFF, x = rb_pos & 0x7FF, y = (rb_pos >> 16) & 0x7FF, blk = rb_blt & 0x3FFF;
    if (blk == 424 * 32) for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) ((uint16_t *)alias)[j * w + i] = g_dump[(y + j) & 511][(320 + x + i) & 1023];
    else memset(alias, 0, bytes);
    return 0;
}
void (*g_on_chain)(const uint64_t *, int);
int dma_channel_send_chain(int c, void *d, int n, int f, int s) { sent_qw += n; ++sends; if (g_on_chain) g_on_chain(d, n); return 0; }
int dma_channel_wait(int c, int t) { return 0; }
int g_behind, g_gs_readbacks, g_sound_queue;
void prof_add(int k, uint32_t t) {} 
uint32_t prof_now(void) { return 0; }
void rt_fatal(const char *f, ...) { va_list a; va_start(a, f); vprintf(f, a); puts(""); abort(); }
int g_quiet;
void rt_log(const char *f, ...) { if (g_quiet) return; va_list a; va_start(a, f); vprintf(f, a); }
void texpack_end_burst(void) {}
uint8_t vu1_terrain_code[1], vu1_terrain_code_end[1];      /* (revisions before 24 December 2026 had one more program) */
uint8_t vu1_far_code[8192], vu1_far_code_end[1], vu1_land_code[4096], vu1_land_code_end[1], vu1_mesh_code[4096], vu1_mesh_code_end[1], vu1_tris_code[4096], vu1_tris_code_end[1], vu1_clip_code[4096], vu1_clip_code_end[1];
#ifndef HOST_FLIGHT
void gpu_set_texpage(RasterState *r, uint32_t tp)   /* (runtime/src/gpu_raster.c) */
{
    r->tp_x = (int)(tp & 0xF) * 64; r->tp_y = (int)((tp >> 4) & 1) * 256; r->semi_mode = (int)((tp >> 5) & 3); r->tp_depth = (int)((tp >> 7) & 3);
    r->flip_x = (tp >> 12) & 1; r->flip_y = (tp >> 13) & 1;
}
#endif
void host_maps(void)
{
    const uintptr_t at[] = { 0x10000000, 0x12000000, 0x12001000 };
    for (int i = 0; i < 3; i++) if (mmap((void *)at[i], 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) abort();
    /* the uncached alias of the program's own data */
    extern char __executable_start, _end;
    const uintptr_t lo = ((uintptr_t)&__executable_start | 0x20000000u) & ~4095ul, n = ((uintptr_t)&_end - (uintptr_t)&__executable_start + 8191) & ~4095ul;
    if (mmap((void *)lo, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) abort();
}
#ifdef HOST_FLIGHT
/* the devices a flight calls: none */
extern uint8_t g_ram[];
uint32_t g_mdec_decodes, g_prof_gp0;
void prof_frame(void) {}
void irq_raise(int n) {}
uint32_t psx_read_word(uint32_t a) { uint32_t v; memcpy(&v, g_ram + (a & 0x1FFFFC), 4); return v; }
void psx_write_word(uint32_t a, uint32_t v) { memcpy(g_ram + (a & 0x1FFFFC), &v, 4); }
void ram_read_block(uint32_t a, void *d, uint32_t n) { memcpy(d, g_ram + (a & 0x1FFFFC), 4 * n); }
uint32_t mem_slow_read(uint32_t a, uint32_t n) { return 0; }
void mem_slow_write(uint32_t a, uint32_t v, uint32_t n) {}
/* Emotion Pool's memory, below 4 GB for the DMA tags' addresses */
void *host_low(size_t align, size_t n)
{
    uint8_t *p = mmap(NULL, n + 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (p == MAP_FAILED) return NULL;
    memcpy(p, &n, sizeof n);
    return p + 4096;
}
void host_low_free(void *p) { size_t n; if (!p) return; memcpy(&n, (uint8_t *)p - 4096, sizeof n); munmap((uint8_t *)p - 4096, n + 4096); }
uint32_t disc_trim_record(void) { return 0; }
uint32_t texpack_trim_one(void) { return 0; }
#define NOTHING(n) long n(void) { return 0; }
NOTHING(texpack_note) NOTHING(texpack_trim_cold) NOTHING(dev_audio_submit) NOTHING(disc_both) NOTHING(disc_find) NOTHING(disc_follow)
NOTHING(disc_note_read) NOTHING(disc_present) NOTHING(disc_read) NOTHING(disc_sector_count)
NOTHING(storage_recover_settings) NOTHING(storage_save_settings)
NOTHING(storage_read_only) NOTHING(card_store_read_settings) NOTHING(card_store_write_settings)
#else
/* what far_terrain.c calls and this run does not need */
#define NOTHING(n) int n(void) { return 0; }
NOTHING(display_begin_world) NOTHING(display_far_list) NOTHING(display_far_mesh) NOTHING(display_far_range) NOTHING(display_far_written)
NOTHING(display_retire_geometry) NOTHING(far_mesh) NOTHING(tv_level) NOTHING(tv_quad) NOTHING(tv_tile) NOTHING(tv_tile_pos)
#endif
/* PHOTO MODE is never on here (its own test: ../jpeg.c); a flight has the
 * game's g_photo */
#include "game/logic/photo.h"
__attribute__((weak)) PhotoLook g_photo;
void *jpeg_begin(int w, int h, int q) { return NULL; }
void jpeg_rows(void *j, const uint8_t *rgb, int stride, int rows) {}
uint8_t *jpeg_end(void *j, uint32_t *size) { return NULL; }
int photo_store(const uint8_t *data, uint32_t size, int *where) { return -1; }

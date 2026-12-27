/* The device layer's shared internals: the game's RAM as the GPU's front end
 * reads it, the game's files, the log. */
#ifndef AC3RT_H
#define AC3RT_H

#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include "devices.h"

#define PSX_RAM_SIZE 0x00200000u
extern uint8_t g_ram[];
void ram_write_block(uint32_t addr, const uint32_t *src, uint32_t words);
void ram_read_block(uint32_t addr, uint32_t *dst, uint32_t words);
uint32_t psx_read_word(uint32_t addr);
void     psx_write_word(uint32_t addr, uint32_t value);

/* ---- Storage (storage.c) ---- */
const char *storage_init(const char *override, const char *boot);   /* folder holding the game files, or NULL */
int storage_read_only(void);                         /* the game files are on a disc */
int storage_recover_settings(void);
int storage_save_settings(const char *text, uint32_t size);
FILE *storage_open(const char *name);
FILE *storage_open_mode(const char *name, const char *mode);

void rt_fatal(const char *fmt, ...) __attribute__((noreturn, format(printf, 1, 2)));
void rt_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif

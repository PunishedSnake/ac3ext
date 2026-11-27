/*
 * flow/boot.h - program start.
 */
#ifndef AC3_FLOW_BOOT_H
#define AC3_FLOW_BOOT_H

#include "ac3/types.h"

/* Copy a PS-X EXE image (ACE3.BIN) to its load address in guest RAM. */
bool boot_load_executable(const u8 *exe, u32 size);

/* Start the game; returns the first phase function to run. */
u32 boot_game(void);
u32 boot_main_start(u32 return_address);
u32 boot_phase(void);

#endif

/*
 * platform/card.h - memory card image storage, provided per platform.
 *
 * platform/card.c keeps each PS1 card as a 128 KB image and writes it
 * through to storage after every change. The host build stores .mcd files;
 * the PS2 build stores the images in a save folder on the PS2 memory card.
 */
#ifndef AC3_PLATFORM_CARD_H
#define AC3_PLATFORM_CARD_H

#include "ac3/types.h"

/* Reads slot's image (up to size bytes); bytes read, or -1 if none stored. */
int  card_store_load(int slot, u8 *image, u32 size);

/* Writes slot's whole image. Failure is reported once, not fatal. */
void card_store_save(int slot, const u8 *image, u32 size);

/* Logs a note about slot's card (formatted a new card, ...). */
void card_store_note(int slot, const char *what);

/* Host: where slot's image lives; persist 0 keeps it in memory only. */
void card_store_set_path(int slot, const char *path, int persist);

#endif

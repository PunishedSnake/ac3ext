/*
 * platform/card.h - memory card image storage, provided per platform.
 *
 * platform/card.c keeps each PS1 card as a 128 KB image in memory and
 * hands it to storage after every change. The host build stores .mcd files;
 * the PS2 build stores each of the game's files as its own file in a PS2
 * save directory on the physical memory card (platform/ps2/card_store.c).
 */
#ifndef AC3_PLATFORM_CARD_H
#define AC3_PLATFORM_CARD_H

#include "ac3/types.h"

/* Reads slot's image (up to size bytes); bytes read, -1 if none stored (a
 * blank formatted card is used), CARD_STORE_UNFORMATTED (the game sees an
 * unformatted card and may format it) or CARD_STORE_ABSENT (no card). */
#define CARD_STORE_UNFORMATTED (-2)
#define CARD_STORE_ABSENT      (-3)
#ifdef _EE
int card_store_changed(int slot);
void card_store_probe(int slot);        /* looks at the card, for card_store_changed */
#endif
int  card_store_load(int slot, u8 *image, u32 size);

/* Writes slot's whole image. Failure is reported once, not fatal. */
void card_store_save(int slot, const u8 *image, u32 size);

/* The player's format: the image has its header, now the card itself. 1, or 0
 * if it failed or this is no longer the unformatted card that was loaded; the
 * next card check reads the card anew then. */
int  card_store_format(int slot, const u8 *image);

/* Logs a note about slot's card (formatted a new card, ...). */
void card_store_note(int slot, const char *what);

/* Host: where slot's image lives; persist 0 keeps it in memory only. */
void card_store_set_path(int slot, const char *path, int persist);

/* Image helpers (platform/card.c) for backends that store files, not images. */
#define CARD_IMAGE_SIZE (128u * 1024u)
void card_image_format(u8 *image);
/* Adds a file (size rounded up to 8 KB blocks); 0 if it does not fit. */
int  card_image_add(u8 *image, const char *name, const u8 *data, u32 size);
typedef void (*card_file_cb)(const char *name, int first_block, u32 size, void *ctx);
void card_image_files(const u8 *image, card_file_cb cb, void *ctx);
u32  card_image_read(const u8 *image, int first_block, u32 offset, u8 *out, u32 n);

#endif

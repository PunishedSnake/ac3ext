/*
 * platform/disc.h - the game disc as a sector source, provided per platform.
 *
 * platform/cd.c models the PS1 CD drive (libcd) on top of this. A disc here
 * is the game's whole data set: on the PS2 the merged two-disc image that
 * tools/prepare_gamefiles.py builds (both discs' files, the English patch
 * applied, one ACE.SPH index serving both); on the host test build the
 * upstream reference's mounted disc images.
 *
 * Sectors are "whole" Mode 2 sectors without the 12-byte sync: 4 bytes of
 * header (BCD minute/second/frame, mode), 8 bytes of subheader (file,
 * channel, submode, coding, twice), then 2048 bytes of data (Form 1) or
 * 2324 bytes of XA audio (Form 2): 2340 bytes in all.
 */
#ifndef AC3_PLATFORM_DISC_H
#define AC3_PLATFORM_DISC_H

#include "ac3/types.h"

#define DISC_WHOLE_SECTOR 2340u
#define DISC_USER_SECTOR  2048u

/* Is a game disc available? */
int  disc_present(void);

/* Reads sector lba (whole, as above); 0 past the end or on a read error. */
int  disc_read(u32 lba, u8 out[DISC_WHOLE_SECTOR]);

/* Sectors on the drive (the lead-out position the game asks for). */
u32  disc_sector_count(void);

/* Finds a file in the root directory by name (no version suffix). */
int  disc_find(const char *name, u32 *lba, u32 *size);

/* The game is about to read from lba (lets a two-disc source switch which
 * disc's translated records the game's pack table points at). */
void disc_note_read(u32 lba);

/* Number of the booted disc when both discs are served as one, else 0. */
u32  disc_both(void);

/* Reading ahead for a page (logic/pantry.c), beside the drive's own streams:
 * whole sectors' data, `to` on 64 bytes. 1: there; 0: on its way, ask again
 * for the same; -1: it cannot be read. */
int  disc_fetch(u32 lba, u32 sectors, u8 *to);
/* From sector first, exactly bytes of file data. Reserve a whole final
 * sector for DVD DMA. Padding is unspecified and never part of the asset. */
int  disc_fetch_bytes(const char *name, u32 first, u32 bytes, u8 *to);
s32  disc_file_size(const char *name);
void disc_fetch_end(void);

/* A record of the game's is about to be read from lba on: it stays in memory
 * afterwards, as far as there is room, and is read from there the next time. */
void disc_shelf(u32 lba, u32 sectors);
void disc_shelf_room(u32 bytes);        /* somebody needs so much in one piece: the oldest go until there is; ~0: all */

/* Switches the records that differ per disc to disc `number`. */
void disc_follow(u32 number);

#endif

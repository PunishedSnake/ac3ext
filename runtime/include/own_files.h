/* own_files.h - the player's own files: photos (PHOTO001.JPG) and maps
 * (MAP001.AC3M), storage.c.
 *
 * Beside the game's files where that can be written to: the folder of a
 * harness, or the USB drive the game runs from. From a disc: on a USB drive, in
 * /AC3EXT; and where there is none, in the save's directory on a memory card. */
#ifndef OWN_FILES_H
#define OWN_FILES_H
#include <stdint.h>

enum { OWN_ON_FOLDER, OWN_ON_USB, OWN_ON_CARD, OWN_ON_CARD_2, OWN_PLACES, OWN_ON_CARD_MOST = 60 };

void own_files_ready(void);              /* a USB drive will be wanted: it needs a second or two */
int own_drive_there(void);               /* from a disc: it is there now (own_list waits for none) */
/* form: the name with its number in it. number 0: the first one that is free,
 * on the drive or else on a card; or one there is, at *where. The number, or -1. */
int own_store(const char *form, int number, int most, const uint8_t *data, uint32_t size, int *where);
int own_read(const char *form, int number, int where, uint8_t *to, uint32_t max);        /* bytes, -1: not there */
int own_list(const char *form, int where, int most, int *numbers);                       /* those there are up to that number; how many */

/* the memory cards' part (platform/ps2/card_store.c); port 0, 1 */
int card_own_there(int port, const char *name);                                          /* 1, 0, -1: no card to use */
int card_own_read(int port, const char *name, uint8_t *to, uint32_t max);
int card_own_list(int port, const char *form, int most, int *numbers);
int card_own_write(int port, const char *name, const uint8_t *data, uint32_t size);      /* 0, or -1 */
#endif

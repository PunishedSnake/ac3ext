/*
 * platform/ps2/card_store.c - memory card images on the PS2.
 *
 * The PS1 cards are kept as MEMCARD1.MCR / MEMCARD2.MCR in the game folder
 * (the raw 128 KB layout PS1 emulators and card tools use), where the
 * earlier AC3ext builds kept them, so existing saves carry over and can be
 * copied to and from a PC.
 *
 * Writing a whole image to USB after every 128-byte frame would stall the
 * game while it saves, so changes are marked and written out once the game
 * has stopped writing for half a second (card_store_tick, every field).
 */
#include "platform/card.h"

#include <stdio.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);   /* runtime/src/storage.c */
void rt_log(const char *fmt, ...);

#define FLUSH_AFTER_FIELDS 30

static const char *const card_file[2] = { "MEMCARD1.MCR", "MEMCARD2.MCR" };
static const u8 *pending_image[2];
static u32 pending_size[2], quiet_fields[2];

int card_store_load(int slot, u8 *image, u32 size)
{
    FILE *f = storage_open_mode(card_file[slot], "rb");
    if (!f)
        return -1;
    size_t got = fread(image, 1, size, f);
    fclose(f);
    rt_log("memcard %d: %s loaded\n", slot + 1, card_file[slot]);
    return (int)got;
}

static void write_out(int slot)
{
    FILE *f = storage_open_mode(card_file[slot], "wb");
    if (!f) {
        rt_log("memcard %d: cannot write %s, saves will not persist\n", slot + 1, card_file[slot]);
        pending_image[slot] = 0;
        return;
    }
    size_t put = fwrite(pending_image[slot], 1, pending_size[slot], f);
    fclose(f);
    rt_log("memcard %d: saved %s (%s)\n", slot + 1, card_file[slot], put == pending_size[slot] ? "ok" : "short write");
    pending_image[slot] = 0;
}

void card_store_save(int slot, const u8 *image, u32 size)
{
    pending_image[slot] = image;
    pending_size[slot] = size;
    quiet_fields[slot] = 0;
}

/* Called once per field: writes images the game has finished changing. */
void card_store_tick(void)
{
    for (int slot = 0; slot < 2; slot++)
        if (pending_image[slot] && ++quiet_fields[slot] >= FLUSH_AFTER_FIELDS)
            write_out(slot);
}

void card_store_note(int slot, const char *what)
{
    rt_log("memcard %d: %s (%s)\n", slot + 1, what, card_file[slot]);
}

void card_store_set_path(int slot, const char *path, int persist)
{
    (void)slot; (void)path; (void)persist;   /* fixed names in the game folder */
}

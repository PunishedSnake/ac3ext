/*
 * platform/card.c - PS1 memory cards: libcard (raw 128-byte frames) and the
 * BIOS card file system (open/read/write/firstfile on "bu00:" / "bu10:").
 *
 * Each card is a 128 KB PS1 card image kept in memory:
 *
 *   frame 0          header ("MC", XOR checksum in byte 127)
 *   frames 1..15     directory: one entry per 8 KB data block
 *                    +0x00 state (0xA0 free, 0x51 first, 0x52 middle, 0x53 last block of a file)
 *                    +0x04 file size (first block), +0x08 next block (0xFFFF = end), +0x0A name
 *   frames 16..35    broken-frame list (unused, 0xFFFFFFFF)
 *   frame 63         copy of the header (libcard's "clear" check)
 *   blocks 1..15     file data, 8 KB each
 *
 * so saves stay compatible with PS1 card tools and emulators. Every change
 * is written through to storage: on the host a .mcd file, on the PS2 a file
 * in AC3EXT's save folder on the PS2 memory card (platform/ps2, libmc).
 *
 * Completion is reported synchronously through BIOS events, as libcard's
 * interrupt handler would: hardware class for frame I/O, software class for
 * card checks and asynchronous file I/O.
 *
 * Behaviour follows upstream AC3-decomp's machine/card.cpp (used with the
 * author's permission), rewritten in C.
 */
#include "core/hw.h"
#include "core/mem.h"
#include "platform/machine.h"
#include "platform/card.h"

#include <stdio.h>
#include <string.h>

#define FRAME_SIZE   128u
#define FRAMES       1024u
#define CARD_SIZE    (FRAME_SIZE * FRAMES)
#define BLOCK_SIZE   8192u
#define DATA_BLOCKS  15

/* BIOS event classes and causes libcard waits on. */
#define EVENT_CLASS_CARD_HW 0xF0000011u
#define EVENT_CLASS_CARD_SW 0xF4000001u
#define EVENT_IOE           0x0004u   /* operation finished */
#define EVENT_NEW_CARD      0x2000u   /* card changed / unformatted */
#define EVENT_TIMEOUT       0x0100u   /* no card in the slot */
#define EVENT_ERROR         0x8000u

/* Directory entry fields and states. */
#define DIR_STATE  0x00u
#define DIR_SIZE   0x04u
#define DIR_LINK   0x08u
#define DIR_NAME   0x0Au
#define NAME_MAX   20u
#define LINK_END   0xFFFFu
#define STATE_FREE   0xA0u
#define STATE_FIRST  0x51u
#define STATE_MIDDLE 0x52u
#define STATE_LAST   0x53u

/* BIOS open() flags: create (block count in the high half-word), no-wait. */
#define OPEN_CREATE 0x0200u
#define OPEN_NOWAIT 0x8000u

/* BIOS struct DIRENTRY: name[20], attr, size at 0x18, next, head block at 0x20. */
#define DIRENTRY_SIZE 0x28u
#define DIRENTRY_NAME 0x00u
#define DIRENTRY_LEN  0x18u
#define DIRENTRY_HEAD 0x20u

#define MAX_FILES 8

struct card_file {
    u8  used, async;
    int slot, first_block;
    u32 pos, size;
};

static struct {
    u8  image[2][CARD_SIZE];
    u8  loaded[2];
    u8  unconfirmed[2];   /* not yet written since load: reported as a new card */
    u8  absent[2];        /* storage says no card is in the slot (tried again on each check) */
    u32 last_chan;
    struct card_file files[MAX_FILES];
    int scan_slot, scan_next_block;   /* firstfile/nextfile position (0 = done) */
    char scan_pattern[64];
} card;

/* ---- little-endian helpers on the card image -------------------------- */

static u32 get32(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }
static u32 get16(const u8 *p) { return p[0] | p[1] << 8; }
static void put32(u8 *p, u32 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); p[2] = (u8)(v >> 16); p[3] = (u8)(v >> 24); }
static void put16(u8 *p, u32 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); }

static u8 *frame(int slot, u32 index) { return card.image[slot] + index * FRAME_SIZE; }
static u8 *block_data(int slot, int block) { return card.image[slot] + (u32)block * BLOCK_SIZE; }

/* Byte 127 of header and directory frames is the XOR of the other 127. */
static void frame_checksum(u8 *f)
{
    u8 x = 0;
    for (u32 i = 0; i < FRAME_SIZE - 1; i++)
        x ^= f[i];
    f[FRAME_SIZE - 1] = x;
}

static int card_formatted(int slot) { return card.image[slot][0] == 'M' && card.image[slot][1] == 'C'; }

void card_image_format(u8 *image)
{
    memset(image, 0, CARD_SIZE);
    u8 *header = image;
    header[0] = 'M';
    header[1] = 'C';
    frame_checksum(header);
    for (int b = 1; b <= DATA_BLOCKS; b++) {
        u8 *e = image + (u32)b * FRAME_SIZE;
        put32(e + DIR_STATE, STATE_FREE);
        put16(e + DIR_LINK, LINK_END);
        frame_checksum(e);
    }
    for (u32 f = 16; f < 36; f++) {
        u8 *e = image + f * FRAME_SIZE;
        put32(e, 0xFFFFFFFFu);
        put16(e + 8, LINK_END);
        frame_checksum(e);
    }
    memcpy(image + 63 * FRAME_SIZE, header, FRAME_SIZE);
}

static void card_format_image(int slot) { card_image_format(card.image[slot]); }

static void card_save(int slot) { card_store_save(slot, card.image[slot], CARD_SIZE); }

/* Loads a card image from storage on first use; formats a blank one. */
static void card_ensure(int slot)
{
    if (card.loaded[slot])
        return;
    card.loaded[slot] = 1;
    card.unconfirmed[slot] = 1;
    card.absent[slot] = 0;
    memset(card.image[slot], 0, CARD_SIZE);
    const int got = card_store_load(slot, card.image[slot], CARD_SIZE);
    if (got == CARD_STORE_ABSENT) {          /* no card: the game says so; look again next time */
        card.absent[slot] = 1;
        card.loaded[slot] = 0;
        return;
    }
    if (got == CARD_STORE_UNFORMATTED) {     /* the game offers to format it */
        card_store_note(slot, "unformatted card");
        return;
    }
    int had = got >= 0;
    if (!card_formatted(slot)) {
        card_format_image(slot);
        card_store_note(slot, had ? "unformatted, formatting" : "new card, formatted empty");
        card_save(slot);
    }
}

/* libcard channel: 0x00 = slot 1, 0x10 = slot 2. */
static int slot_of(u32 chan) { return (chan & 0x10) ? 1 : 0; }

static void complete(u32 chan, u32 cls, u32 cause)
{
    card.last_chan = chan;
    psx_deliver_event(cls, cause);
}

/* ---- libcard -------------------------------------------------------- */

void psx_init_card(u32 pad_enable) { (void)pad_enable; card_ensure(0); }
u32  psx_start_card(void) { card_ensure(0); return 1; }
u32  psx_stop_card(void) { return 1; }
u32  psx_card_chan(void) { return card.last_chan; }

/* _card_info: is a card present, and is it the one seen before? */
u32 psx_card_info(u32 chan)
{
    int slot = slot_of(chan);
#ifdef _EE
    /* Rebind only at a card check, never in the middle of a file write. */
    if (card.loaded[slot] && !card_formatted(slot)) card_store_probe(slot);     /* (an unformatted one: the game has a question about it on the screen) */
    if (card_store_changed(slot)) card.loaded[slot] = 0;
#endif
    card_ensure(slot);
    complete(chan, EVENT_CLASS_CARD_SW, card.absent[slot] ? EVENT_TIMEOUT : card.unconfirmed[slot] ? EVENT_NEW_CARD : EVENT_IOE);
    return 1;
}

/* _card_load: read the directory; reports an unformatted card. */
u32 psx_card_load(u32 chan)
{
    int slot = slot_of(chan);
    card_ensure(slot);
    complete(chan, EVENT_CLASS_CARD_SW, card.absent[slot] ? EVENT_TIMEOUT : card_formatted(slot) ? EVENT_IOE : EVENT_NEW_CARD);
    return 1;
}

u32 psx_card_read(u32 chan, u32 index, u32 dst)
{
    int slot = slot_of(chan);
    card_ensure(slot);
    if (index >= FRAMES || card.absent[slot])
        return 0;
    const u8 *src = frame(slot, index);
    for (u32 i = 0; i < FRAME_SIZE; i++)
        mem_w8(dst + i, src[i]);
    complete(chan, EVENT_CLASS_CARD_HW, EVENT_IOE);
    return 1;
}

u32 psx_card_write(u32 chan, u32 index, u32 src)
{
    int slot = slot_of(chan);
    card_ensure(slot);
    if (index >= FRAMES || card.absent[slot])
        return 0;
    u8 *dst = frame(slot, index);
    int changed = 0;
    for (u32 i = 0; i < FRAME_SIZE; i++) {
        const u8 v = mem_r8(src + i);
        changed |= dst[i] != v;
        dst[i] = v;
    }
    card.unconfirmed[slot] = 0;
    if (changed)
        card_save(slot);
    complete(chan, EVENT_CLASS_CARD_HW, EVENT_IOE);
    return 1;
}

/* Formatting erases a PS2 card, so only one that is there and has no format
 * may be written to, whatever the screen that asked believes. */
u32 psx_card_blank(u32 chan)
{
    const int slot = slot_of(chan);
    card_ensure(slot);
    return !card.absent[slot] && !card_formatted(slot);
}

u32 psx_card_format_commit(u32 chan)
{
    const int slot = slot_of(chan);
    if (card.loaded[slot] && !card.absent[slot] && card_formatted(slot) && card_store_format(slot, card.image[slot]))
        return 1;
    card.loaded[slot] = 0;      /* read again what is really there */
    return 0;
}

/* _card_clear: acknowledge the card (rewrites frame 63 from the header). */
u32 psx_card_clear(u32 chan)
{
    int slot = slot_of(chan);
    card_ensure(slot);
    card.unconfirmed[slot] = 0;
    if (memcmp(frame(slot, 63), frame(slot, 0), FRAME_SIZE) != 0) {   /* (the game clears on every poll) */
        memcpy(frame(slot, 63), frame(slot, 0), FRAME_SIZE);
        card_save(slot);
    }
    complete(chan, EVENT_CLASS_CARD_HW, EVENT_IOE);
    return 1;
}

/* ---- BIOS card file system ----------------------------------------- */

static int name_equals(const u8 *stored, const char *want)
{
    for (u32 i = 0; i < NAME_MAX; i++) {
        char a = (char)stored[i], b = want[i];
        if (a != b)
            return 0;
        if (!a)
            return 1;
    }
    return strlen(want) <= NAME_MAX;
}

/* firstfile patterns: '?' any one character, '*' anything after. */
static int name_matches(const char *pattern, const u8 *stored)
{
    char name[NAME_MAX + 1];
    memcpy(name, stored, NAME_MAX);
    name[NAME_MAX] = 0;
    const char *n = name;
    for (const char *p = pattern; *p; p++) {
        if (*p == '*')
            return 1;
        if (*p == '?') {
            if (!*n)
                return 0;
            n++;
            continue;
        }
        if (*p != *n)
            return 0;
        n++;
    }
    return *n == 0;
}

static u32 entry_state(int slot, int block) { return get32(frame(slot, (u32)block) + DIR_STATE) & 0xFF; }

static int dir_find(int slot, const char *name)
{
    for (int b = 1; b <= DATA_BLOCKS; b++)
        if (entry_state(slot, b) == STATE_FIRST && name_equals(frame(slot, (u32)b) + DIR_NAME, name))
            return b;
    return 0;
}

/* Allocates a file of `blocks` free blocks, chained in block order. */
static int dir_create(int slot, const char *name, int blocks)
{
    int chain[DATA_BLOCKS], n = 0;
    for (int b = 1; b <= DATA_BLOCKS && n < blocks; b++)
        if (entry_state(slot, b) == STATE_FREE)
            chain[n++] = b;
    if (n < blocks)
        return 0;
    size_t name_len = strlen(name);
    for (int i = 0; i < blocks; i++) {
        u8 *e = frame(slot, (u32)chain[i]);
        memset(e, 0, FRAME_SIZE);
        put32(e + DIR_STATE, i == 0 ? STATE_FIRST : i == blocks - 1 ? STATE_LAST : STATE_MIDDLE);
        put32(e + DIR_SIZE, i == 0 ? (u32)blocks * BLOCK_SIZE : 0);
        put16(e + DIR_LINK, i + 1 < blocks ? (u32)(chain[i + 1] - 1) : LINK_END);
        if (i == 0)
            memcpy(e + DIR_NAME, name, name_len < NAME_MAX ? name_len : NAME_MAX);
        frame_checksum(e);
        memset(block_data(slot, chain[i]), 0, BLOCK_SIZE);
    }
    return chain[0];
}

/* The data block holding the index'th 8 KB of a file (0 past its end). */
static int file_block(int slot, int first, u32 index)
{
    int b = first;
    while (index-- && b) {
        u32 link = get16(frame(slot, (u32)b) + DIR_LINK);
        b = link == LINK_END || link >= DATA_BLOCKS ? 0 : (int)link + 1;
    }
    return b;
}

/* ---- image helpers for storage backends (card.h) ----------------------
 * The PS2 build keeps every PS1 file as its own file in a PS2 save
 * directory; these build the image from those files and walk it back. */

static u32 image_state(const u8 *image, int b) { return get32(image + (u32)b * FRAME_SIZE + DIR_STATE) & 0xFF; }

static int image_block(const u8 *image, int first, u32 index)
{
    int b = first;
    while (index-- && b) {
        u32 link = get16(image + (u32)b * FRAME_SIZE + DIR_LINK);
        b = link == LINK_END || link >= DATA_BLOCKS ? 0 : (int)link + 1;
    }
    return b;
}

int card_image_add(u8 *image, const char *name, const u8 *data, u32 size)
{
    const int blocks = (int)((size + BLOCK_SIZE - 1) / BLOCK_SIZE);
    int chain[DATA_BLOCKS], n = 0;
    for (int b = 1; b <= DATA_BLOCKS && n < blocks; b++)
        if (image_state(image, b) == STATE_FREE)
            chain[n++] = b;
    if (blocks < 1 || n < blocks)
        return 0;
    const size_t name_len = strlen(name);
    for (int i = 0; i < blocks; i++) {
        u8 *e = image + (u32)chain[i] * FRAME_SIZE;
        memset(e, 0, FRAME_SIZE);
        put32(e + DIR_STATE, i == 0 ? STATE_FIRST : i == blocks - 1 ? STATE_LAST : STATE_MIDDLE);
        put32(e + DIR_SIZE, i == 0 ? (u32)blocks * BLOCK_SIZE : 0);
        put16(e + DIR_LINK, i + 1 < blocks ? (u32)(chain[i + 1] - 1) : LINK_END);
        if (i == 0)
            memcpy(e + DIR_NAME, name, name_len < NAME_MAX ? name_len : NAME_MAX);
        frame_checksum(e);
        u8 *dst = image + (u32)chain[i] * BLOCK_SIZE;
        const u32 at = (u32)i * BLOCK_SIZE, take = size - at < BLOCK_SIZE ? size - at : BLOCK_SIZE;
        memset(dst, 0, BLOCK_SIZE);
        memcpy(dst, data + at, take);
    }
    return 1;
}

void card_image_files(const u8 *image, card_file_cb cb, void *ctx)
{
    for (int b = 1; b <= DATA_BLOCKS; b++) {
        if (image_state(image, b) != STATE_FIRST)
            continue;
        const u8 *e = image + (u32)b * FRAME_SIZE;
        char name[NAME_MAX + 1];
        memcpy(name, e + DIR_NAME, NAME_MAX);
        name[NAME_MAX] = 0;
        cb(name, b, get32(e + DIR_SIZE), ctx);
    }
}

u32 card_image_read(const u8 *image, int first, u32 offset, u8 *out, u32 n)
{
    u32 done = 0;
    while (done < n) {
        const int b = image_block(image, first, (offset + done) / BLOCK_SIZE);
        if (!b)
            break;
        const u32 in = (offset + done) % BLOCK_SIZE, chunk = BLOCK_SIZE - in < n - done ? BLOCK_SIZE - in : n - done;
        memcpy(out + done, image + (u32)b * BLOCK_SIZE + in, chunk);
        done += chunk;
    }
    return done;
}

/* "bu00:NAME" / "bu10:NAME" -> slot and name. */
static int path_split(u32 addr, int *slot, char *name, size_t name_size)
{
    char raw[64];
    u32 n = 0;
    for (; n < 63; n++) {
        raw[n] = (char)mem_r8(addr + n);
        if (!raw[n])
            break;
    }
    raw[n] = 0;
    *slot = 0;
    const char *rest = raw;
    const char *colon = strchr(raw, ':');
    if (colon) {
        if (colon - raw >= 3 && raw[2] == '1')
            *slot = 1;
        rest = colon + 1;
    }
    snprintf(name, name_size, "%s", rest);
    return raw[0] != 0;
}

static struct card_file *file_of(u32 fd) { return fd < MAX_FILES && card.files[fd].used ? &card.files[fd] : 0; }

static void file_complete(const struct card_file *f, int ok)
{
    if (f->async)
        complete(f->slot ? 0x10 : 0x00, EVENT_CLASS_CARD_SW, ok ? EVENT_IOE : EVENT_ERROR);
}

u32 psx_file_open(u32 path, u32 flags)
{
    char name[64];
    int slot;
    if (!path_split(path, &slot, name, sizeof name) || !name[0])
        return 0xFFFFFFFFu;
    card_ensure(slot);
    int first = dir_find(slot, name);
    if (!first && (flags & OPEN_CREATE)) {
        int blocks = (int)((flags >> 16) & 0xFFFF);
        blocks = blocks < 1 ? 1 : blocks > DATA_BLOCKS ? DATA_BLOCKS : blocks;
        first = dir_create(slot, name, blocks);
        if (!first)
            return 0xFFFFFFFFu;
        card_save(slot);
    }
    if (!first)
        return 0xFFFFFFFFu;
    for (u32 i = 0; i < MAX_FILES; i++) {
        if (card.files[i].used)
            continue;
        card.files[i] = (struct card_file){ .used = 1, .slot = slot, .first_block = first, .pos = 0,
                                            .size = get32(frame(slot, (u32)first) + DIR_SIZE),
                                            .async = (flags & OPEN_NOWAIT) != 0 };
        return i;
    }
    return 0xFFFFFFFFu;
}

u32 psx_file_close(u32 fd)
{
    struct card_file *f = file_of(fd);
    if (!f)
        return 0xFFFFFFFFu;
    f->used = 0;
    return fd;
}

u32 psx_file_lseek(u32 fd, u32 off, u32 whence)
{
    struct card_file *f = file_of(fd);
    if (!f)
        return 0xFFFFFFFFu;
    u32 pos;
    switch (whence) {
    case 0: pos = off; break;
    case 1: pos = f->pos + off; break;
    case 2: pos = f->size + off; break;
    default: return 0xFFFFFFFFu;
    }
    if (pos > f->size)
        return 0xFFFFFFFFu;
    f->pos = pos;
    return pos;
}

/* Copies between guest memory and the file's blocks, clipped to its size. */
static u32 file_transfer(struct card_file *f, u32 guest, u32 len, int writing)
{
    if (f->pos >= f->size)
        return 0;
    if (len > f->size - f->pos)
        len = f->size - f->pos;
    u32 done = 0;
    while (done < len) {
        int block = file_block(f->slot, f->first_block, f->pos / BLOCK_SIZE);
        if (!block)
            break;
        u32 offset = f->pos % BLOCK_SIZE;
        u32 chunk = BLOCK_SIZE - offset;
        if (chunk > len - done)
            chunk = len - done;
        u8 *data = block_data(f->slot, block) + offset;
        for (u32 i = 0; i < chunk; i++) {
            if (writing)
                data[i] = mem_r8(guest + done + i);
            else
                mem_w8(guest + done + i, data[i]);
        }
        f->pos += chunk;
        done += chunk;
    }
    return done;
}

u32 psx_file_read(u32 fd, u32 dst, u32 n)
{
    struct card_file *f = file_of(fd);
    if (!f)
        return 0xFFFFFFFFu;
    u32 got = file_transfer(f, dst, n, 0);
    file_complete(f, got == n);
    return got;
}

u32 psx_file_write(u32 fd, u32 src, u32 n)
{
    struct card_file *f = file_of(fd);
    if (!f)
        return 0xFFFFFFFFu;
    u32 put = file_transfer(f, src, n, 1);
    card_save(f->slot);
    file_complete(f, put == n);
    return put;
}

static int scan_from(int slot, const char *pattern, int block)
{
    for (int b = block; b <= DATA_BLOCKS; b++)
        if (entry_state(slot, b) == STATE_FIRST && name_matches(pattern, frame(slot, (u32)b) + DIR_NAME))
            return b;
    return 0;
}

static void write_direntry(u32 out, int slot, int block)
{
    const u8 *e = frame(slot, (u32)block);
    for (u32 i = 0; i < DIRENTRY_SIZE; i++)
        mem_w8(out + i, 0);
    for (u32 i = 0; i < NAME_MAX; i++)
        mem_w8(out + DIRENTRY_NAME + i, e[DIR_NAME + i]);
    mem_w32(out + DIRENTRY_LEN, get32(e + DIR_SIZE));
    mem_w32(out + DIRENTRY_HEAD, (u32)block);
}

static u32 scan_step(u32 out, int from)
{
    int b = scan_from(card.scan_slot, card.scan_pattern, from);
    card.scan_next_block = b ? b + 1 : 0;
    if (!b)
        return 0;
    write_direntry(out, card.scan_slot, b);
    return out;
}

u32 psx_first_file(u32 path, u32 out)
{
    int slot;
    if (!path_split(path, &slot, card.scan_pattern, sizeof card.scan_pattern))
        return 0;
    card_ensure(slot);
    card.scan_slot = slot;
    return scan_step(out, 1);
}

u32 psx_next_file(u32 out)
{
    return card.scan_next_block ? scan_step(out, card.scan_next_block) : 0;
}

/* ---- storage ---------------------------------------------------------
 * Host: one .mcd file per slot (default saves/card1.mcd, saves/card2.mcd).
 * The PS2 build provides its own card_store_* (platform/ps2/card_store.c). */
#ifndef _EE
#include <errno.h>
#include <sys/stat.h>

static char store_path[2][256] = { "saves/card1.mcd", "saves/card2.mcd" };
static u8 store_persist[2] = { 1, 1 }, store_failed[2];

void card_store_set_path(int slot, const char *path, int persist)
{
    if (slot < 0 || slot > 1)
        return;
    snprintf(store_path[slot], sizeof store_path[slot], "%s", path);
    store_persist[slot] = (u8)persist;
    store_failed[slot] = 0;
    card.loaded[slot] = 0;
}

int card_store_load(int slot, u8 *image, u32 size)
{
    FILE *f = fopen(store_path[slot], "rb");
    if (!f)
        return -1;
    size_t got = fread(image, 1, size, f);
    fclose(f);
    fprintf(stderr, "[info ] memory card %d: loaded %zu bytes from %s\n", slot + 1, got, store_path[slot]);
    return (int)got;
}

void card_store_save(int slot, const u8 *image, u32 size)
{
    if (!store_persist[slot])
        return;
    char dir[256];
    snprintf(dir, sizeof dir, "%s", store_path[slot]);
    char *sep = strrchr(dir, '/');
    if (sep) {
        *sep = 0;
        mkdir(dir, 0777);
    }
    FILE *f = fopen(store_path[slot], "wb");
    int bad = !f;
    if (f) {
        bad = fwrite(image, 1, size, f) != size || ferror(f);
        bad |= fclose(f) != 0;
    }
    if (!bad) {
        store_failed[slot] = 0;
    } else if (!store_failed[slot]) {
        store_failed[slot] = 1;
        fprintf(stderr, "[warn ] memory card %d: cannot write %s -- saves will NOT persist\n", slot + 1,
                store_path[slot]);
    }
}

int card_store_format(int slot, const u8 *image)
{
    card_store_save(slot, image, CARD_SIZE);
    return 1;
}

void card_store_note(int slot, const char *what)
{
    fprintf(stderr, "[info ] memory card %d: %s at %s\n", slot + 1, what, store_path[slot]);
}
#endif

/* PS1 memory card in slot 1: a 128 KB raw image (MEMCARD1.MCR in the game
 * folder, the ".mcr" layout PS1 emulators use, so saves can move between them).
 * A missing file starts as a freshly formatted card (psx-spx "Memory Card Data
 * Format": header frame, 15 free directory frames, 20 broken-sector frames,
 * write-test frame). Writes are flushed to the file one second after the last
 * one, so a save in progress is written once. */
#include <string.h>
#include "ac3rt.h"
#include "devices.h"

#define CARD_SIZE 131072u
static uint8_t  s_card[CARD_SIZE];
static int      s_present, s_dirty;
static uint32_t s_quiet;

static void frame_checksum(uint8_t *f)
{
    uint8_t x = 0;
    for (int i = 0; i < 127; i++) x ^= f[i];
    f[127] = x;
}

static void format(void)
{
    memset(s_card, 0, CARD_SIZE);
    uint8_t *f = s_card;
    f[0] = 'M'; f[1] = 'C'; frame_checksum(f);                       /* frame 0: header */
    for (int i = 1; i < 16; i++) {                                    /* directory: free blocks */
        f = s_card + i * 128;
        f[0] = 0xA0; f[8] = 0xFF; f[9] = 0xFF; frame_checksum(f);
    }
    for (int i = 16; i < 36; i++) {                                   /* broken sector list: none */
        f = s_card + i * 128;
        f[0] = f[1] = f[2] = f[3] = 0xFF; f[8] = 0xFF; f[9] = 0xFF; frame_checksum(f);
    }
    memcpy(s_card + 63 * 128, s_card, 128);                           /* frame 63: write test */
}

void memcard_init(void)
{
    FILE *f = storage_open("MEMCARD1.MCR");
    if (f && fread(s_card, 1, CARD_SIZE, f) == CARD_SIZE && s_card[0] == 'M' && s_card[1] == 'C') {
        rt_log("memcard: MEMCARD1.MCR loaded\n");
    } else {
        format();
        s_dirty = 1;                                                  /* create the file at the first flush */
        rt_log("memcard: new formatted card (MEMCARD1.MCR)\n");
    }
    if (f) fclose(f);
    s_present = 1;
}

int memcard_present(int port) { return port == 0 && s_present; }

int memcard_read(int port, uint32_t sector, uint8_t *dst)
{
    if (!memcard_present(port) || sector >= CARD_SIZE / 128) return 0;
    memcpy(dst, s_card + sector * 128, 128);
    return 1;
}

int memcard_write(int port, uint32_t sector, const uint8_t *src)
{
    if (!memcard_present(port) || sector >= CARD_SIZE / 128) return 0;
    memcpy(s_card + sector * 128, src, 128);
    s_dirty = 1; s_quiet = 0;
    return 1;
}

void memcard_vblank(void)
{
    if (!s_dirty || ++s_quiet < 60) return;
    FILE *f = storage_open_mode("MEMCARD1.MCR", "wb");
    if (!f) { static int w; if (!w++) rt_log("memcard: cannot write MEMCARD1.MCR\n"); s_dirty = 0; return; }
    size_t n = fwrite(s_card, 1, CARD_SIZE, f);
    fclose(f);
    s_dirty = 0;
    rt_log("memcard: saved MEMCARD1.MCR (%s)\n", n == CARD_SIZE ? "ok" : "short write");
}

/* ---- BIOS memory card filesystem ("bu00:" / "bu10:") ----
 * psx-spx "Memory Card Data Format": directory frames 1-15 describe blocks
 * 1-15 (8 KB each, at block * 8192): state 51h first / 52h middle / 53h last
 * block in use, A0h free (A1h-A3h deleted), file size, next block (0-14,
 * FFFFh = end), 20-character name. */
#define DIR(b)   (s_card + (b) * 128)          /* directory frame of block b (1..15) */
#define BLOCK(b) (s_card + (b) * 8192)

typedef struct { int used, first, mode; uint32_t pos, size; } McFile;
static McFile s_fd[16];

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static void wr32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }
static void dir_touch(int b) { frame_checksum(DIR(b)); s_dirty = 1; s_quiet = 0; }

/* "bu00:NAME" -> port and NAME; returns NULL if not a card path */
static const char *card_name(const char *path, int *port)
{
    if (strncmp(path, "bu", 2) != 0 || !path[2] || !path[3] || path[4] != ':') return NULL;
    *port = path[2] == '1';
    return path + 5;
}

static int find_file(const char *name)
{
    for (int b = 1; b < 16; b++) {
        const uint8_t *d = DIR(b);
        if (d[0] == 0x51 && strncmp((const char *)d + 10, name, 20) == 0) return b;
    }
    return 0;
}

/* block index chain: block b's successor (1-based), 0 at the end */
static int next_block_of(int b)
{
    uint16_t n = (uint16_t)(DIR(b)[8] | DIR(b)[9] << 8);
    return n == 0xFFFF ? 0 : n + 1;
}

int mc_open(const char *path, uint32_t mode)
{
    int port;
    const char *name = card_name(path, &port);
    if (!name || !memcard_present(port)) return -1;
    int first = find_file(name);
    if (!first && (mode & 0x200)) {                       /* create: (blocks << 16) | 200h */
        int want = (int)(mode >> 16);
        if (want <= 0) want = 1;
        int blocks[15], n = 0;
        for (int b = 1; b < 16 && n < want; b++) if ((DIR(b)[0] & 0xF0) == 0xA0) blocks[n++] = b;
        if (n < want) return -1;
        for (int i = 0; i < n; i++) {
            uint8_t *d = DIR(blocks[i]);
            memset(d, 0, 128);
            d[0] = (uint8_t)(i == 0 ? 0x51 : i == n - 1 ? 0x53 : 0x52);
            if (i == 0) { wr32(d + 4, (uint32_t)n * 8192); strncpy((char *)d + 10, name, 20); }
            uint16_t nx = i == n - 1 ? 0xFFFF : (uint16_t)(blocks[i + 1] - 1);
            d[8] = (uint8_t)nx; d[9] = (uint8_t)(nx >> 8);
            dir_touch(blocks[i]);
            memset(BLOCK(blocks[i]), 0, 8192);
        }
        first = blocks[0];
        rt_log("memcard: created %s (%d blocks)\n", name, n);
    }
    if (!first) return -1;
    for (int fd = 2; fd < 16; fd++)
        if (!s_fd[fd].used) {
            s_fd[fd] = (McFile){ 1, first, (int)mode, 0, rd32(DIR(first) + 4) };
            return fd;
        }
    return -1;
}

int mc_is_fd(int fd) { return fd >= 2 && fd < 16 && s_fd[fd].used; }

/* byte offset in the card image of file position pos, or -1 */
static int32_t file_offset(const McFile *f, uint32_t pos)
{
    int b = f->first;
    for (uint32_t skip = pos / 8192; skip && b; skip--) b = next_block_of(b);
    return b ? (int32_t)(b * 8192 + pos % 8192) : -1;
}

int mc_rw(int fd, uint32_t guest, uint32_t len, int write)
{
    McFile *f = &s_fd[fd];
    uint32_t done = 0;
    while (done < len && f->pos < f->size) {
        int32_t off = file_offset(f, f->pos);
        if (off < 0) break;
        uint32_t chunk = 8192 - f->pos % 8192;
        if (chunk > len - done) chunk = len - done;
        for (uint32_t i = 0; i < chunk; i++) {
            if (write) s_card[off + (int32_t)i] = psx_read_byte(guest + done + i);
            else psx_write_byte(guest + done + i, s_card[off + (int32_t)i]);
        }
        done += chunk; f->pos += chunk;
    }
    if (write && done) { s_dirty = 1; s_quiet = 0; }
    return (int)done;
}

int mc_lseek(int fd, int32_t off, int whence)
{
    McFile *f = &s_fd[fd];
    int64_t p = whence == 1 ? (int64_t)f->pos + off : off;
    if (p < 0 || p > f->size) return -1;
    f->pos = (uint32_t)p;
    return (int)p;
}

void mc_close(int fd) { if (mc_is_fd(fd)) s_fd[fd].used = 0; }

/* wildcard match: '?' any character, '*' the rest */
static int match(const char *pat, const char *name)
{
    for (;; pat++, name++) {
        if (*pat == '*') return 1;
        if (*pat != '?' && *pat != *name) return 0;
        if (!*pat) return 1;
    }
}

static char s_find_pat[24];
static int  s_find_port, s_find_next;

/* fills a BIOS DIRENTRY at guest dst: name[20], attr, size, next, head, system[4] */
static int find_from(int start, uint32_t dst)
{
    for (int b = start; b < 16; b++) {
        const uint8_t *d = DIR(b);
        if (d[0] != 0x51 || !match(s_find_pat, (const char *)d + 10)) continue;
        for (int i = 0; i < 20; i++) psx_write_byte(dst + (uint32_t)i, d[10 + i]);
        psx_write_word(dst + 20, 0x50);                     /* attr */
        psx_write_word(dst + 24, rd32(d + 4));               /* size */
        psx_write_word(dst + 28, 0);
        psx_write_word(dst + 32, (uint32_t)b);               /* head block */
        psx_write_word(dst + 36, 0);
        s_find_next = b + 1;
        return 1;
    }
    s_find_next = 16;
    return 0;
}

int mc_firstfile(const char *path, uint32_t dst)
{
    const char *name = card_name(path, &s_find_port);
    if (!name || !memcard_present(s_find_port)) return 0;
    strncpy(s_find_pat, *name ? name : "*", sizeof s_find_pat - 1);
    return find_from(1, dst);
}

int mc_nextfile(uint32_t dst) { return memcard_present(s_find_port) && find_from(s_find_next, dst); }

int mc_erase(const char *path)
{
    int port;
    const char *name = card_name(path, &port);
    if (!name || !memcard_present(port)) return 0;
    int b = find_file(name);
    if (!b) return 0;
    while (b) {
        int nx = next_block_of(b);
        DIR(b)[0] = (uint8_t)(0xA0 | (DIR(b)[0] & 0x0F));     /* 51/52/53 -> A1/A2/A3 deleted */
        dir_touch(b);
        b = nx;
    }
    rt_log("memcard: erased %s\n", name);
    return 1;
}

int mc_rename(const char *from, const char *to)
{
    int p1, p2;
    const char *a = card_name(from, &p1), *b = card_name(to, &p2);
    if (!a || !b || !memcard_present(p1) || find_file(b)) return 0;
    int blk = find_file(a);
    if (!blk) return 0;
    memset(DIR(blk) + 10, 0, 20);
    strncpy((char *)DIR(blk) + 10, b, 20);
    dir_touch(blk);
    return 1;
}

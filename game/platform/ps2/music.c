/*
 * platform/ps2/music.c - remastered music in place of the disc's XA music.
 *
 * tools/music/match_remaster.py finds the user's remastered tracks in the
 * disc's music channels and writes, into the game folder, MUSIC/Tnn.PCM
 * (48 kHz 16-bit stereo) and MUSIC/MAP.TXT: for each track, the disc channel
 * (file, channel, first LBA, sector stride), the range of that channel's
 * sectors it covers, and the channel frame where the track starts.
 *
 * The game keeps reading the disc exactly as before. Each XA sector the
 * drive plays (platform/cd.c) is looked up here; if a track covers it, the
 * same stretch of time from the remastered track goes to the SPU2 stream
 * instead of the sector's own audio, sector by sector: pauses and stops
 * follow the game. The remastered track plays through: it starts where the
 * game starts its version, and when the game loops back (its version is
 * often shorter), the remaster plays on to its own end and then continues
 * from where the game looped to. A seek elsewhere, another song, or a song
 * started again after a pause starts afresh where the game is.
 *
 * MAP.TXT may also name an alternative for a track ("alt T02.PCM T01.PCM":
 * Linkage (Sky mix) for the menus' Linkage): with the MENU MUSIC setting on
 * it plays instead, from its own beginning each time the song starts.
 * Without a MUSIC folder nothing changes.
 */
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif

#include "platform/spu.h"
#include "logic/settings.h"
#include "platform/ps2/cdread.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);
void spu2_pcm_push(const s16 *frames, int count);

#define MAX_ENTRIES 64
#define XA_FRAMES_PER_SECTOR 2016   /* stereo 4-bit XA */

struct music_entry {
    u8  file, channel;
    u32 rate;                       /* 37800 or 18900 */
    u32 first_lba, stride;
    u32 from_sector, to_sector;     /* sector indices within the channel */
    s32 start_frame;                /* channel frame (37.8 kHz) where the track starts */
    char track[16];
};

static struct music_entry entries[MAX_ENTRIES];
static int entry_count;
static struct { char from[16], to[16]; } alts[4];
static int alt_count;

static FILE *track_file;
static char track_open[16];

void music_init(void)
{
    FILE *f = storage_open_mode("MUSIC/MAP.TXT", "r");
    if (!f)
        return;
    char line[160];
    while (entry_count < MAX_ENTRIES && fgets(line, sizeof line, f)) {
        if (line[0] == '#')
            continue;
        if (!strncmp(line, "alt ", 4)) {
            if (alt_count < 4 && sscanf(line + 4, "%15s %15s", alts[alt_count].from, alts[alt_count].to) == 2)
                alt_count++;
            continue;
        }
        struct music_entry e;
        unsigned file, channel, rate, first, stride, from, to;
        long start;
        if (sscanf(line, "%u %u %u %u %u %u %ld %15s %u", &file, &channel, &first, &stride, &from, &to, &start,
                   e.track, &rate) != 9)
            continue;
        e.file = (u8)file;
        e.channel = (u8)channel;
        e.rate = rate;
        e.first_lba = first;
        e.stride = stride ? stride : 1;
        e.from_sector = from;
        e.to_sector = to;
        e.start_frame = (s32)start;
        entries[entry_count++] = e;
    }
    fclose(f);
    rt_log("music: %d remastered track ranges, %d alternatives\n", entry_count, alt_count);
}

/* ---- the track's frames, read ahead ----
 * Two banks of PCM_BANK frames, starting on 512-frame (2 KB) edges.
 * play_track takes frames from them; when it reads into one, the bank
 * after it is read: on a disc (DVD-R, OPL image) with libcdvd while the
 * game goes on (platform/ps2/cdread.c: reading this file between the
 * game's own sectors through the disc's file system stalled it for up to
 * 0.17 s a read), elsewhere at once, in big reads. A jump (the game seeks,
 * loops) reads where it lands. On a disc nothing waits for a read: until
 * its sectors are in, the frames play as silence (as the PS1's drive would
 * be silent through a seek), so the game never stalls on the music. */
#define PCM_BANK 131072             /* frames: 512 KB, 2.7 s at 48 kHz (on a disc,
                                     * each read costs the game's own stream a seek) */
static s16 bank_data[2][PCM_BANK * 2] __attribute__((aligned(64)));
static long bank_start[2] = { -1, -1 };
static int bank_frames[2];
static long track_frames;           /* the file's length */
static u32 track_lbn;               /* its first disc sector (on a disc) */
static int track_cd;
static CdJob bank_job[2];

/* bank k's read is in (or failed) */
static void bank_settle(int k, int wait)
{
    CdJob *j = &bank_job[k];
    if (j->state == 0) return;
    if (!wait) { cdr_poll(); if (j->state == 1 || j->state == 2) return; }
    if (!cdr_wait(j)) bank_start[k] = -1;
    j->state = 0;
}

static void read_bank(int k, long start, int wait)
{
    start &= ~511L;
    bank_settle(k, 1);
    bank_start[k] = -1;
    if (start >= track_frames) return;
    const long frames = track_frames - start < PCM_BANK ? track_frames - start : PCM_BANK;
    if (track_cd) {
        bank_job[k].lbn = track_lbn + (u32)(start * 4 / 2048);
        bank_job[k].sectors = (u32)((frames * 4 + 2047) / 2048);
        bank_job[k].buf = bank_data[k];
        bank_job[k].state = 0;
        cdr_submit(&bank_job[k]);
        bank_start[k] = start; bank_frames[k] = (int)frames;
        if (wait) bank_settle(k, 1);
        return;
    }
    if (fseek(track_file, start * 4L, SEEK_SET) != 0) return;
    const int got = (int)fread(bank_data[k], 4, (size_t)frames, track_file);
    if (got > 0) { bank_start[k] = start; bank_frames[k] = got; }
}

static int open_track(const char *name)
{
    if (track_file && !strcmp(track_open, name))
        return 1;
    bank_settle(0, 1); bank_settle(1, 1);
    if (track_file)
        fclose(track_file);
    bank_start[0] = bank_start[1] = -1;
    char path[40];
    snprintf(path, sizeof path, "MUSIC/%s", name);
    track_file = storage_open_mode(path, "rb");
    snprintf(track_open, sizeof track_open, "%s", track_file ? name : "");
    track_cd = 0;
    if (track_file) {
        fseek(track_file, 0, SEEK_END);
        track_frames = ftell(track_file) / 4;
        extern int storage_read_only(void);
        char iso[48];
        u32 size;
        cdr_iso_name(iso, sizeof iso, path);
        track_cd = storage_read_only() && cdr_find(iso, &track_lbn, &size);
        if (storage_read_only())
            rt_log("music: %s %s\n", path, track_cd ? "read with libcdvd" : "not found on the disc: read through its file system");
    }
    return track_file != NULL;
}

/* count frames of the track from frame pos (silence outside the file).
 * Returns how many of them it held back: the end of the count, from a
 * read still on its way (on a disc). */
static int play_track(long pos, int count)
{
    uint32_t started = prof_now();
    static const s16 zero[1024 * 2];
    while (count > 0) {
        if (pos < 0 || pos >= track_frames) {           /* outside the track: silence */
            const long room = pos < 0 ? -pos : count;
            const int m = (int)(room < count ? room : count) < 1024 ? (int)(room < count ? room : count) : 1024;
            spu2_pcm_push(zero, m);
            pos += m; count -= m;
            continue;
        }
        int k = -1;
        for (int i = 0; i < 2; i++)
            if (bank_start[i] >= 0 && pos >= bank_start[i] && pos < bank_start[i] + bank_frames[i]) k = i;
        if (k < 0) {                                    /* a jump: read where it lands */
            k = bank_start[0] < 0 ? 0 : bank_start[1] < 0 ? 1 : (bank_start[0] < bank_start[1] ? 0 : 1);
            if (track_cd && bank_job[k].state) bank_settle(k, 0);
            if (track_cd && bank_job[k].state) k = 1 - k;   /* (the other bank, if this one is still reading) */
            read_bank(k, pos, !track_cd);
            if (bank_start[k] < 0) { pos = track_frames; continue; }
        }
        bank_settle(k, !track_cd);                      /* (read ahead: on a disc, only if it is in) */
        if (bank_job[k].state) {                        /* still on its way: hold the rest back */
            hw_max(&hw_stats.pcm_max, prof_now() - started);
            return count;
        }
        if (bank_start[k] < 0) { pos = track_frames; continue; }
        const long off = pos - bank_start[k];
        const int n = (int)(bank_frames[k] - off) < count ? (int)(bank_frames[k] - off) : count;
        spu2_pcm_push(&bank_data[k][off * 2], n);
        pos += n; count -= n;
        const long next = bank_start[k] + bank_frames[k];
        if (bank_frames[k] == PCM_BANK && bank_start[1 - k] != next && !bank_job[1 - k].state) read_bank(1 - k, next, 0);
    }
    hw_max(&hw_stats.pcm_max, prof_now() - started);
    return 0;
}

u32 disc_base_lba(u32 lba);   /* disc.c: MAP.TXT is made against DISC1.BIN */

int music_replace_sector(u8 file, u8 channel, u8 coding, u32 lba)
{
    if (!g_setting[SET_SOUNDTRACK]) return 0;       /* (the disc's own) */
    lba = disc_base_lba(lba);
    u32 rate = (coding >> 2 & 3) == 1 ? 18900 : 37800;
    for (int i = 0; i < entry_count; i++) {
        const struct music_entry *e = &entries[i];
        if (e->file != file || e->channel != channel || e->rate != rate || lba < e->first_lba)
            continue;
        if ((lba - e->first_lba) % e->stride)
            continue;                   /* another stream interleaved in the same channel */
        u32 index = (lba - e->first_lba) / e->stride;
        if (index < e->from_sector || index >= e->to_sector)
            continue;
        const char *name = e->track;
        int alt = 0;
        for (int a = 0; a < alt_count; a++)
            if (g_setting[SET_MENU_MUSIC] && !strcmp(alts[a].from, e->track)) { name = alts[a].to; alt = 1; }
        if (!open_track(name))
            return 0;
        static u8 announced[MAX_ENTRIES];
        if (!announced[i]) {
            announced[i] = 1;
            rt_log("music: channel %u sector %u plays %s\n", (unsigned)channel, (unsigned)index, name);
        }
        /* This sector's time span, in 48 kHz frames of the track. */
        s32 frames37 = XA_FRAMES_PER_SECTOR * (s32)(37800 / rate);
        long start37 = (long)index * frames37 - e->start_frame;
        const long pos = start37 * 80 / 63;
        const int count = (int)(frames37 * 80 / 63);
        /* cur: where the remaster plays. A fresh start (another song or
         * track, a seek forward, or the same song again after half a second
         * without sectors) takes the game's position (the alternative: its
         * own beginning). The game looping back (a seek backwards while
         * playing) is noted and the remaster plays on; at its end it goes on
         * from the game's loop point. Frames held back for a read still on
         * its way (on a disc: after a jump) are played when it is in. */
        static const struct music_entry *last;
        static const char *last_name;
        static long cur, expect = -1, loop_to = -1;
        static u32 last_field;
        extern u32 psx_field_count(void);
        const u32 field = psx_field_count();
        const int fresh = e != last || name != last_name || field - last_field > 30 || pos > expect + count;
        if (fresh) {
            cur = alt ? 0 : pos;
            loop_to = -1;
        } else if (pos < expect) {
            loop_to = alt ? 0 : pos;                    /* the game looped: the remaster plays on */
        }
        last = e; last_name = name; last_field = field;
        expect = pos + count;
        int left = count;
        while (left > 0) {
            if (cur >= track_frames) {
                const long back = loop_to >= 0 ? loop_to : 0;
                if (back >= track_frames) break;
                cur = back;
            }
            const int n = track_frames - cur < left ? (int)(track_frames - cur) : left;
            const int held = play_track(cur, n);
            cur += n - held;
            if (held) break;                            /* (the rest when the read is in) */
            left -= n;
        }
        return 1;
    }
    return 0;
}

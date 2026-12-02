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
 * instead of the sector's own audio. Seeks, loops, pauses and stops follow
 * the game by construction, since the replacement is driven sector by sector.
 * Without a MUSIC folder nothing changes.
 */
#ifdef AC3_NATIVE_PS2
#include "platform/ps2/hardware_stats.h"
#endif

#include "platform/spu.h"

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

static FILE *track_file;
static char track_open[16];
static long track_pos = -1;         /* next frame the open file will read */

void music_init(void)
{
    FILE *f = storage_open_mode("MUSIC/MAP.TXT", "r");
    if (!f)
        return;
    char line[160];
    while (entry_count < MAX_ENTRIES && fgets(line, sizeof line, f)) {
        if (line[0] == '#')
            continue;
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
    rt_log("music: %d remastered track ranges\n", entry_count);
}

static int open_track(const char *name)
{
    if (track_file && !strcmp(track_open, name))
        return 1;
    if (track_file)
        fclose(track_file);
    char path[40];
    snprintf(path, sizeof path, "MUSIC/%s", name);
    track_file = storage_open_mode(path, "rb");
    snprintf(track_open, sizeof track_open, "%s", track_file ? name : "");
    track_pos = -1;
    return track_file != NULL;
}

/* count frames of the track from frame pos (silence outside the file). */
static void play_track(long pos, int count)
{
    uint32_t started = prof_now();
    /* One sector at 18.9 kHz expands to 5120 stereo frames. */
    static s16 buffer[5120 * 2] __attribute__((aligned(64)));
    while (count > 0) {
        int n = count > 5120 ? 5120 : count, got = 0;
        if (pos < 0 && pos > -n) n = (int)-pos;
        if (pos >= 0 && (pos == track_pos || fseek(track_file, pos * 4L, SEEK_SET) == 0)) {
            got = (int)fread(buffer, 4, (size_t)n, track_file);
            track_pos = pos + got;
        }
        if (got < n) memset(buffer + got * 2, 0, (size_t)(n - got) * 4);
        spu2_pcm_push(buffer, n);
        pos += n;
        count -= n;
    }
    hw_max(&hw_stats.pcm_max, prof_now() - started);
}

u32 disc_base_lba(u32 lba);   /* disc.c: MAP.TXT is made against DISC1.BIN */

int music_replace_sector(u8 file, u8 channel, u8 coding, u32 lba)
{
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
        if (!open_track(e->track))
            return 0;
        static u8 announced[MAX_ENTRIES];
        if (!announced[i]) {
            announced[i] = 1;
            rt_log("music: channel %u sector %u plays %s\n", (unsigned)channel, (unsigned)index, e->track);
        }
        /* This sector's time span, in 48 kHz frames of the track. */
        s32 frames37 = XA_FRAMES_PER_SECTOR * (s32)(37800 / rate);
        long start37 = (long)index * frames37 - e->start_frame;
        play_track(start37 * 80 / 63, (int)(frames37 * 80 / 63));
        return 1;
    }
    return 0;
}

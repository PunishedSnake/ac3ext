/*
 * xa_dump - decodes one XA audio channel of a raw (2352-byte sector) disc
 * image to 16-bit PCM on stdout, for tools/music/match_remaster.py.
 *
 *   xa_dump IMAGE FILE CHANNEL FIRST_LBA LAST_LBA [STRIDE] > out.raw
 *
 * Every sector in [FIRST_LBA, LAST_LBA] (every STRIDE-th from FIRST_LBA, if
 * given: streams interleaved in one channel) whose subheader has the given file
 * and channel and the audio flag is decoded, in order, as stereo frames
 * (mono streams are written to both channels) at the stream's own rate
 * (37800 or 18900 Hz). One line on stderr gives the rate and sector count.
 * The decoder is the same as game/platform/cd.c's.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int k0[4] = { 0, 60, 115, 98 }, k1[4] = { 0, 0, -52, -55 };

static int32_t clamp16(int32_t v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : v; }

int main(int argc, char **argv)
{
    if (argc != 6 && argc != 7) {
        fprintf(stderr, "usage: xa_dump IMAGE FILE CHANNEL FIRST_LBA LAST_LBA [STRIDE]\n");
        return 2;
    }
    FILE *f = fopen(argv[1], "rb");
    if (!f)
        return perror(argv[1]), 1;
    int want_file = atoi(argv[2]), want_chan = atoi(argv[3]);
    long first = atol(argv[4]), last = atol(argv[5]), stride = argc == 7 ? atol(argv[6]) : 1;
    if (stride < 1)
        stride = 1;
    uint8_t s[2352];
    int32_t hist[2][2] = { { 0, 0 }, { 0, 0 } };
    int16_t pcm[2][4032];
    long sectors = 0;
    unsigned rate = 0;
    for (long lba = first; lba <= last; lba += stride) {
        if (fseek(f, lba * 2352L, SEEK_SET) || fread(s, 1, 2352, f) != 2352)
            break;
        const uint8_t *sh = s + 16;
        if (sh[0] != want_file || sh[1] != want_chan || !(sh[2] & 4) || (sh[2] & 8))
            continue;
        int stereo = (sh[3] & 3) == 1, eight = (sh[3] >> 4 & 3) == 1;
        rate = (sh[3] >> 2 & 3) == 1 ? 18900 : 37800;
        int count[2] = { 0, 0 };
        for (int g = 0; g < 18; g++) {
            const uint8_t *params = s + 24 + g * 128, *data = params + 16;
            int units = eight ? 4 : 8;
            for (int u = 0; u < units; u++) {
                uint8_t p = params[4 + u];
                int shift = p & 15, filter = p >> 4 & 3, ch = stereo ? (u & 1) : 0;
                int32_t *h = hist[ch];
                for (int k = 0; k < 28; k++) {
                    int32_t sample;
                    if (eight) {
                        sample = (int16_t)(uint16_t)((unsigned)data[k * 4 + u] << 8);
                    } else {
                        int byte = data[k * 4 + (u >> 1)];
                        sample = (int16_t)(uint16_t)(((u & 1) ? byte >> 4 & 15 : byte & 15) << 12);
                    }
                    int32_t v = clamp16((sample >> shift) + ((k0[filter] * h[0] + k1[filter] * h[1] + 32) >> 6));
                    h[1] = h[0];
                    h[0] = v;
                    if (count[ch] < 4032)
                        pcm[ch][count[ch]++] = (int16_t)v;
                }
            }
        }
        int n = stereo ? (count[0] < count[1] ? count[0] : count[1]) : count[0];
        for (int i = 0; i < n; i++) {
            int16_t fr[2] = { pcm[0][i], pcm[stereo ? 1 : 0][i] };
            fwrite(fr, 2, 2, stdout);
        }
        sectors++;
    }
    fprintf(stderr, "rate %u sectors %ld\n", rate, sectors);
    return 0;
}

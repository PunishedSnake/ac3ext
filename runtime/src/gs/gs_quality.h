/*
 * gs/gs_quality.h - part of the GS backend (runtime/src/gs_backend.c): how many
 * samples a picture's world gets (EDGE SMOOTHING), from what the last ones took.
 *
 * Emotion Clock notes how long the chain of DMA, VU1 and GS is at work for each
 * picture. The setting is the most a picture may have. What is given depends on
 * who is late:
 *  - a picture comes late and the chain had work for most of its time: one step
 *    down (4, 2, 1), at once. It used to take four late ones, and then all of
 *    the smoothing went;
 *  - a picture comes late and the chain had time to spare: the EE was late. Fewer
 *    samples would not help it, so they stay, and FRAME RATE 60's picture between
 *    gives way instead (display_room_between);
 *  - there is room for twice the work, in every picture of half a second: one
 *    step up again. After a step that did not hold, the next try waits longer.
 */
enum { QUALITY_FIELD = 4915200 /* EE clocks: 294.912 MHz / 60 */, QUALITY_WINDOW = 30, QUALITY_PAUSE = 60, QUALITY_PAUSE_MOST = 960 };
typedef struct {
    int step;                   /* 0: one sample, 1: two, 2: four */
    int hold, pause;            /* pictures until the next try; after the next failure */
    int seen, since;            /* pictures in the window; since the last step up */
    uint32_t most;              /* the window's longest */
} Quality;
#define QUALITY_NEW { .step = 2, .pause = QUALITY_PAUSE, .since = 600 }
static inline int quality_most(int wish) { return wish > 2 ? 2 : wish > 1; }
static inline int quality_samples(const Quality *q, int wish)
{
    const int most = quality_most(wish);
    return 1 << (q->step < most ? q->step : most);
}
/* the chain's part in a picture that took so many fields: most of it? */
static inline int quality_heavy(uint32_t load, int fields) { return load > (uint32_t)fields * (QUALITY_FIELD / 4 * 3); }
/* A picture with a world is shown. wish: the setting; load: the chain's work for the
 * last one, in EE clocks; fields: how long a picture is shown; late: later than the one
 * before. 1: a step up, -1: down. */
static inline int quality_shown(Quality *q, int wish, uint32_t load, int fields, int late)
{
    const int most = quality_most(wish);
    if (q->step > most) q->step = most;
    if (q->since < 100000) ++q->since;
    if (late && q->step && quality_heavy(load, fields)) {
        --q->step;
        if (q->since < 600) { if (q->pause < QUALITY_PAUSE_MOST) q->pause *= 2; }
        else q->pause = QUALITY_PAUSE;
        q->hold = q->pause; q->seen = 0; q->most = 0;
        return -1;
    }
    if (late) { q->seen = 0; q->most = 0; }
    if (q->hold) { --q->hold; return 0; }
    if (q->step >= most) return 0;
    if (load > q->most) q->most = load;
    if (++q->seen < QUALITY_WINDOW) return 0;
    const int room = q->most < (uint32_t)fields * (QUALITY_FIELD / 16 * 7);     /* (twice as much is 7/8 of it) */
    q->seen = 0; q->most = 0;
    if (!room) return 0;
    ++q->step; q->since = 0;
    return 1;
}

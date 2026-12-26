/*
 * logic/files_best.c - RECORDS in the Mission Simulator.
 *
 * The simulator belongs to an account, not to one of its six files, and has no
 * record of missions: the original keeps the page dark there. Here it shows the
 * best of all six. They are in memory while a file is chosen at the title
 * (o1_profile_unpack has their layout), are put together then, and lie in the
 * pilot's own record only as long as the page is open.
 */
#include "logic/files_best.h"
#include "logic/port.h"

#define K_CARDS 0x800DDA48u         /* (the title's) */
enum { MISSIONS = 60, FILES = 6, PILOT = 2396, SIMULATOR = 0x10 };
enum { AT_TIME = 584, AT_RATING = 944, AT_TARGETS = 1264, AT_DAMAGE = 1504, AT_TICKS = 1744 };
enum { TIMES = 2 * MISSIONS, RATINGS = MISSIONS, COUNTS = 4 * MISSIONS };

typedef struct { u8 time[TIMES], rating[RATINGS], targets[COUNTS], damage[COUNTS], ticks[4]; } Record;
static Record s_best, s_own;
static bool s_have, s_shown;

/* a file's 384 bytes: per mission the time it was cleared in, two ratings to a
 * byte, targets destroyed and damage taken; its ticks in all */
void files_best_take(void)
{
    enum { F_TIME = 4, F_RATING = 124, F_TARGETS = 154, F_DAMAGE = 214, F_TICKS = 276 };
    memset(&s_best, 0, sizeof s_best);
    s_have = false;
    const u32 there = o1_save_flags(), cards = mem_r32(K_CARDS);
    u32 ticks = 0;
    for (u32 file = 0; file < FILES; ++file) {
        const u32 from = mem_r32(cards + 764 + 4 * file);
        if (!(there >> file & 1u) || !from) continue;
        ticks += mem_r32(from + F_TICKS);
        for (u32 m = 0; m < MISSIONS; ++m) {
            const u8 rating = mem_r8(from + F_RATING + m / 2) >> 4 * (m & 1) & 15u;
            const u16 time = (u16)mem_r16(from + F_TIME + 2 * m);
            u16 best;
            memcpy(&best, s_best.time + 2 * m, 2);
            /* the best rating's; of two alike the quicker one's */
            if (!rating || rating < s_best.rating[m] || (rating == s_best.rating[m] && best && best <= time)) continue;
            const u32 targets = mem_r8(from + F_TARGETS + m), damage = mem_r8(from + F_DAMAGE + m);
            s_best.rating[m] = rating;
            memcpy(s_best.time + 2 * m, &time, 2);
            memcpy(s_best.targets + 4 * m, &targets, 4); memcpy(s_best.damage + 4 * m, &damage, 4);
            s_have = true;
        }
    }
    memcpy(s_best.ticks, &ticks, 4);
}

static void copy(Record *r, bool out)
{
    const u32 pilot = mem_r32(G_SCENE) + PILOT;
    const struct { u32 at; u8 *with; u32 size; } part[] = { { AT_TIME, r->time, TIMES }, { AT_RATING, r->rating, RATINGS }, { AT_TARGETS, r->targets, COUNTS },
                                                            { AT_DAMAGE, r->damage, COUNTS }, { AT_TICKS, r->ticks, 4 } };
    for (u32 k = 0; k < AC3_COUNT(part); ++k) {
        u8 *const there = mem_ptr(pilot + part[k].at, part[k].size);
        if (out) memcpy(part[k].with, there, part[k].size); else memcpy(there, part[k].with, part[k].size);
    }
}
bool files_best_there(void)
{
    if (s_shown || !s_have || !(mem_r32(mem_r32(G_SCENE) + 0x96C) & SIMULATOR)) return s_shown;
    copy(&s_own, true);
    copy(&s_best, false);
    return s_shown = true;
}
void files_best_away(void)
{
    if (s_shown) copy(&s_own, false);
    s_shown = false;
}

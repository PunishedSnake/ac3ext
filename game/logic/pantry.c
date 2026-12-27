/*
 * logic/pantry.c - what a page is going to show, read while nobody waits.
 *
 * The free hangar shows aircraft out of five packs, and those of another game
 * out of a file of their own (free_hangar.c, planes.c). The original has room
 * for one pack: for an aircraft of another maker it stops the music's stream,
 * reads the next pack and goes on. Here all five (0.6 MB) and that file (up to
 * 3 MB) are read into the memory the PS1 did not have, a little every tick from
 * the moment the hangar opens, by handles of their own, so that the streams
 * keep their place. Whatever is asked for before it is there comes the old
 * way. A mission gives the memory back.
 *
 * The record of the mission itself (0.3 to 0.7 MB) comes first of all, in the
 * story's hangar as well: the page for the wingmen has to know who they are
 * and what they can fly (wing_hangar.c), and the mission then begins without
 * a wait for the disc. The chosen aircraft's comes next.
 */
#include "logic/port.h"
#include "logic/planes.h"
#include "logic/wing_planes.h"
#include "platform/disc.h"

#include <malloc.h>
#include <stdlib.h>

enum { PACKS = 5, ONCE = 8 };           /* sectors at once: some 16 ms of a USB 1.1 drive */
typedef struct { u8 *at; u32 lba, sectors, in, bytes; bool failed; } Store;
static Store s_pack[PACKS], s_file, s_mission, s_aircraft;
static s32 s_record, s_aboard;          /* the game's numbers of s_mission and s_aircraft, 0: none is wanted */

static bool room(Store *s)
{
    const u32 bytes = s->sectors * DISC_USER_SECTOR;
    if (!s->at) s->at = memalign(64, bytes);
    if (!s->at) { disc_shelf_room(bytes + 128); s->at = memalign(64, bytes); }
    if (!s->at) s->failed = true;
    return s->at != NULL;
}
static bool whole(const Store *s) { return s->sectors && s->in == s->sectors; }

/* a little more of a record; false: there is nothing left to do */
static bool more(Store *s, u32 record)
{
    if (s->failed || whole(s)) return false;
    if (!s->sectors) {
        const u32 entry = kcd_entry(record);                            /* (loader.c, kcd_request_start) */
        s->bytes = 4 * (mem_r32(entry) & 0x7FFFFu);
        s->sectors = (s->bytes + DISC_USER_SECTOR - 1) / DISC_USER_SECTOR;
        s->lba = mem_r32(entry + 4);
    }
    if (!room(s)) return false;
    const u32 n = AC3_MIN(s->sectors - s->in, (u32)ONCE);
    const int got = disc_fetch(s->lba + s->in, n, s->at + s->in * DISC_USER_SECTOR);
    if (got < 0) s->failed = true;
    else if (got) s->in += n;
    return true;
}
/* the mission that will be flown from this hangar, and the aircraft that has been chosen */
static void want(Store *s, s32 *number, s32 record)
{
    if (record == *number) return;
    if (s->at) disc_fetch_end();        /* (the drive could still write there) */
    free(s->at);
    *s = (Store){ 0 };
    *number = record;
}
void pantry_mission(s32 record) { if (record > 0) want(&s_mission, &s_record, record); }
void pantry_aircraft(s32 record) { if (record > 0) want(&s_aircraft, &s_aboard, record); }

/* a little more of the first one that is not whole */
void pantry_tick(bool file)
{
    if (mem_r32(mem_r32(G_SCENE) + 68)) return;                         /* (the game itself is reading) */
    if (s_record && more(&s_mission, (u32)s_record)) return;
    if (s_aboard && more(&s_aircraft, (u32)s_aboard)) return;
    for (u32 k = 0; k < PACKS; ++k) if (more(&s_pack[k], (u32)mem_r16s(0x80109840u + 2 * k))) return;
    if (wing_planes_ahead() || !file) return;
    if (!planes() || s_file.failed || whole(&s_file)) return;
    if (!s_file.sectors) {
        const s32 size = disc_file_size("PLANES.BIN");
        if (size <= 0) { s_file.failed = true; return; }
        s_file.bytes = (u32)size;
        s_file.sectors = (s_file.bytes + DISC_USER_SECTOR - 1) / DISC_USER_SECTOR;
    }
    if (!room(&s_file)) return;
    const u32 n = AC3_MIN(s_file.sectors - s_file.in, (u32)ONCE);
    const u32 pos = s_file.in * DISC_USER_SECTOR;
    const int got = disc_fetch_bytes("PLANES.BIN", s_file.in, AC3_MIN(n * DISC_USER_SECTOR, s_file.bytes - pos), s_file.at + pos);
    if (got < 0) s_file.failed = true;
    else if (got) s_file.in += n;
}

/* where it is and how long; NULL: not here yet. failed: nor will it be */
const u8 *pantry_mission_at(u32 *bytes, bool *failed)
{
    *bytes = s_mission.bytes;
    *failed = !s_record || s_mission.failed;
    return whole(&s_mission) ? s_mission.at : NULL;
}
const u8 *pantry_pack_at(u32 group, u32 *bytes)
{
    const Store *const s = &s_pack[group < PACKS ? group : 0];
    *bytes = s->bytes;
    return group < PACKS && whole(s) ? s->at : NULL;
}
/* the mission's record to the game's memory; false: that one is not here */
bool pantry_mission_put(s32 record, u32 to)
{
    u8 *const at = record == s_record && whole(&s_mission) ? mem_ptr(to, s_mission.bytes) : NULL;
    if (!at) return false;
    memcpy(at, s_mission.at, s_mission.bytes);
    return true;
}
/* The aircraft's, which the game asks for once the mission is unpacked (it
 * outlives pantry_clear); it is gone then in any case. */
bool pantry_aircraft_put(s32 record, u32 to)
{
    u8 *const at = record == s_aboard && whole(&s_aircraft) ? mem_ptr(to, s_aircraft.bytes) : NULL;
    if (at) memcpy(at, s_aircraft.at, s_aircraft.bytes);
    want(&s_aircraft, &s_aboard, 0);
    return at != NULL;
}
/* the hangar's pack of a group to the game's memory; false: it is not here yet */
bool pantry_pack(u32 group, u32 to)
{
    const Store *const s = &s_pack[group < PACKS ? group : 0];
    u8 *const at = mem_ptr(to, s->bytes);
    if (group >= PACKS || !whole(s) || !at) return false;
    memcpy(at, s->at, s->bytes);
    return true;
}
/* a piece of PLANES.BIN */
bool pantry_planes(u8 *to, u32 at, u32 size)
{
    if (!s_file.at || at + size > AC3_MIN(s_file.in * DISC_USER_SECTOR, s_file.bytes)) return false;
    memcpy(to, s_file.at + at, size);
    return true;
}

#if defined(AC3_SCRIPTED) || defined(AC3_DEBUG)
/* a pack the game has read itself, as it came: the same? */
void pantry_check(u32 group, u32 at)
{
    extern void rt_log(const char *fmt, ...);
    u32 whole_ones = 0;
    for (u32 k = 0; k < PACKS; ++k) whole_ones += whole(&s_pack[k]);
    const Store *const s = &s_pack[group < PACKS ? group : 0];
    rt_log("pantry: %u packs, %u of %u sectors of the planes; pack %u %s\n", (unsigned)whole_ones, (unsigned)s_file.in, (unsigned)s_file.sectors, (unsigned)group,
           !whole(s) ? "is not here" : memcmp(mem_ptr(at, s->bytes), s->at, s->bytes) ? "DIFFERS" : "is the same");
}
#endif

/* a mission begins: it wants the memory */
void pantry_clear(void)
{
    disc_fetch_end();
    for (u32 k = 0; k < PACKS; ++k) { free(s_pack[k].at); s_pack[k] = (Store){ 0 }; }
    free(s_file.at);
    free(s_mission.at);
    s_file = s_mission = (Store){ 0 };
    s_record = 0;
}

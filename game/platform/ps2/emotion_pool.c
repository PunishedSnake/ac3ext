/* Emotion Pool: fixed descriptors and aligned linear suballocation.
 * Each region returns to the ordinary heap at the end of its lifetime.
 * There is no permanent reservation for a worst-case mission. */
#include "ac3/emotion_pool.h"
#include <stddef.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

typedef struct {
    void *base;
    uint32_t bytes, used, generation, era;
    uint16_t pins;
    uint8_t owner, retired;
} Region;
static Region regions[EP_SLOTS];
_Static_assert(EP_SLOTS == 64, "six handle bits select a region");
EpStats ep_stats;

static void owner_census(void)
{
    unsigned set = 0;
    for (unsigned j = 0; j < EP_OWNERS; ++j) if (ep_stats.live[j]) set |= 1u << j;
    ep_stats.owner_sets |= 1u << set;
}

/* A mission is an era. What an older one opened and nobody let go shows here:
 * the disc's shelves may, a map's own storage (EP_LAND, EP_MIP) should not. */
static uint32_t era;
void ep_next_era(void) { ++era; }
void ep_from_before(uint32_t bytes[EP_OWNERS])
{
    for (unsigned j = 0; j < EP_OWNERS; ++j) bytes[j] = 0;
    for (unsigned i = 0; i < EP_SLOTS; ++i)
        if (regions[i].base && regions[i].era != era) bytes[regions[i].owner] += regions[i].bytes;
}

static Region *resolve(EpHandle h)
{
    Region *r = &regions[h & 63u];
    return r->base && (h >> 6) == r->generation ? r : NULL;
}

void *ep_open(EpHandle *owner, unsigned tag, uint32_t bytes)
{
    if (!owner || *owner || tag >= EP_OWNERS || !bytes || bytes > (32u << 20)) {
        ++ep_stats.bad;
        return NULL;
    }
    unsigned i = 0;
    /* Never wrap a generation back to a previously issued handle. */
    while (i < EP_SLOTS && (regions[i].base || regions[i].generation == (UINT32_MAX >> 6))) ++i;
    if (i == EP_SLOTS) { ++ep_stats.exhausted; return NULL; }
    void *p = memalign(64, bytes);
    if (!p) { ++ep_stats.failed; return NULL; }
    Region *r = &regions[i];
    ++r->generation;
    r->base = p;
    r->bytes = bytes;
    r->used = 0;
    r->era = era;
    r->owner = (uint8_t)tag;
    r->retired = 0;
    r->pins = 0;
    *owner = (r->generation << 6) | i;
    ++ep_stats.allocations;
    ep_stats.live[tag] += bytes;
    {
        if (ep_stats.live[tag] > ep_stats.owner_peak[tag]) ep_stats.owner_peak[tag] = ep_stats.live[tag];
        if (bytes > ep_stats.largest_open) ep_stats.largest_open = bytes;
        owner_census();
    }
    ep_stats.bytes += bytes;
    if (ep_stats.bytes > ep_stats.peak) ep_stats.peak = ep_stats.bytes;
    if (++ep_stats.count > ep_stats.peak_count) ep_stats.peak_count = ep_stats.count;
    return p;
}

void *ep_take(EpHandle owner, uint32_t bytes, unsigned alignment)
{
    Region *r = resolve(owner);
    if (!r || r->retired || r->pins || !bytes || !alignment ||
        alignment > 64 || (alignment & (alignment - 1))) {
        ++ep_stats.bad;
        return NULL;
    }
    const uint32_t at = (r->used + alignment - 1) & ~(alignment - 1);
    if (at > r->bytes || bytes > r->bytes - at) { ++ep_stats.failed; return NULL; }
    r->used = at + bytes;
    return (uint8_t *)r->base + at;
}

static void reclaim(Region *r)
{
    ep_stats.live[r->owner] -= r->bytes;
    owner_census();
    ep_stats.bytes -= r->bytes;
    --ep_stats.count;
    free(r->base);
    r->base = NULL;
}

void *ep_pin(EpHandle h)
{
    Region *r = resolve(h);
    if (!r || r->retired || r->pins == UINT16_MAX) { ++ep_stats.bad; return NULL; }
    ++r->pins;
    return r->base;
}

int ep_unpin(EpHandle h)
{
    Region *r = resolve(h);
    if (!r || !r->pins) { ++ep_stats.bad; return 0; }
    if (!--r->pins && r->retired) {
        --ep_stats.pending;
        reclaim(r);
    }
    return 1;
}

int ep_release(EpHandle *owner)
{
    Region *r = owner ? resolve(*owner) : NULL;
    if (!r || r->retired) { ++ep_stats.bad; return 0; }
    *owner = 0;
    r->retired = 1;
    if (r->pins) ++ep_stats.pending;
    else reclaim(r);
    return 1;
}

void ep_group_release(EpHandle *handles, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
        if (handles[i]) ep_release(&handles[i]);
}

int ep_group(EpHandle *handles, void **parts, const uint32_t *sizes, unsigned count, unsigned tag)
{
    if (!handles || !parts || !sizes || !count || count > EP_SLOTS || tag >= EP_OWNERS) {
        ++ep_stats.bad;
        return 0;
    }
    uint32_t total = 0;
    for (unsigned i = 0; i < count; ++i) {
        if (handles[i] || !sizes[i] || sizes[i] > (32u << 20) - total) {
            ++ep_stats.bad;
            return 0;
        }
        total += (sizes[i] + 63u) & ~63u;
    }
    const int whole = ep_open(handles, tag, total) != NULL;
    if (!whole && count > 1) ++ep_stats.split;
    for (unsigned i = 0; i < count; ++i) {
        parts[i] = whole ? ep_take(handles[0], sizes[i], 64) :
                   count > 1 ? ep_open(&handles[i], tag, sizes[i]) : NULL;
        if (!parts[i]) {
            ep_group_release(handles, count);
            memset(parts, 0, count * sizeof *parts);
            return 0;
        }
    }
    return 1;
}

/* The denominator is EE heap capacity including allocations outside this
 * module. Two percentage points of hysteresis when recovering. */
void ep_sample(uint32_t available, uint32_t capacity)
{
    if (!capacity || capacity > (32u << 20) || available > capacity) {
        ++ep_stats.bad;
        return;
    }
    static const unsigned threshold[] = {25, 15, 8};
    unsigned level = ep_stats.pressure;
    while (level < EP_CRITICAL && available * 100 < capacity * threshold[level]) ++level;
    while (level && available * 100 >= capacity * (threshold[level-1] + 2)) --level;
    if (level != ep_stats.pressure) ++ep_stats.changes;
    ep_stats.pressure = level;
    ep_stats.available = available;
    ep_stats.capacity = capacity;
    if (!ep_stats.samples || available < ep_stats.minimum) ep_stats.minimum = available;
    ++ep_stats.samples;
}

uint32_t ep_shelf_limit(uint32_t maximum)
{
    switch (ep_stats.pressure) {
    case EP_ELEVATED: return maximum / 2;
    case EP_HIGH: return maximum / 4;
    case EP_CRITICAL: return 0;
    default: return maximum;
    }
}

int ep_tick(uint32_t field)
{
    static uint32_t last;
    if (ep_stats.samples && field - last < 60) return 0;
    last = field;
    return 1;
}

/* AB. */
/* Only clean image-area pixels. Exclusive ownership is transferred by
 * memcpy on the main thread. A draw, write, version change or layout
 * reset invalidates a victim before it can enter the primary cache. */
enum { VICTIMS=32, TILE_BYTES=8192 };
static struct {
    EpHandle owner;
    uint8_t *pixels;
    uint8_t slot[128], tile[VICTIMS];
    uint32_t version[VICTIMS], age[VICTIMS], now, last_reads;
    unsigned quiet, retry, idle;
} victims;

void ep_victim_drop(unsigned tile)
{
    if (tile>=128 || !victims.slot[tile]) return;
    victims.age[victims.slot[tile]-1]=0;
    victims.slot[tile]=0;
}

void ep_victim_save(unsigned tile, uint32_t version, const void *pixels, unsigned incoming)
{
    if (!victims.pixels || victims.quiet || tile>=128 || (tile&15)<5 || tile==incoming) return;
    ep_victim_drop(tile);
    unsigned best=VICTIMS;
    for (unsigned j=0; j<ep_stats.victim_limit; ++j) {
        if (!victims.age[j]) { best=j; break; }
        if (victims.tile[j]!=incoming && (best==VICTIMS || victims.age[j]<victims.age[best])) best=j;
    }
    if (best==VICTIMS) return;
    if (victims.age[best]) victims.slot[victims.tile[best]]=0;
    memcpy(victims.pixels+best*TILE_BYTES,pixels,TILE_BYTES);
    victims.slot[tile]=(uint8_t)(best+1);
    victims.tile[best]=(uint8_t)tile;
    victims.version[best]=version;
    if (!++victims.now) ++victims.now;
    victims.age[best]=victims.now;
    ++ep_stats.victim_saves;
}

int ep_victim_take(unsigned tile, uint32_t version, void *pixels)
{
    if (!victims.pixels || victims.quiet || tile>=128 || !victims.slot[tile]) return 0;
    const unsigned i=victims.slot[tile]-1;
    ep_victim_drop(tile);
    if (victims.version[i]!=version) return 0;
    memcpy(pixels,victims.pixels+i*TILE_BYTES,TILE_BYTES);
    ++ep_stats.victim_hits;
    return 1;
}

void ep_victim_flight(void)
{
    victims.quiet=2; /* stop using the loan now, free at the next service boundary */
}

static void victim_service(void)
{
    const int demand=ep_stats.victim_reads!=victims.last_reads;
    victims.last_reads=ep_stats.victim_reads;
    /* Quiet menu screens can return the loan too. Do not resize live
     * victims or repeatedly attempt a failed allocation in one service. */
    if (demand) victims.idle=0;
    else if (victims.idle<4) ++victims.idle;
    const int off=victims.quiet ||
                  ep_stats.pressure!=EP_NORMAL || victims.idle>=4;
    if (victims.quiet) --victims.quiet;
    if (victims.pixels && off) {
        victims.pixels=NULL;
        ep_stats.victim_limit=0;
        if (victims.idle>=4) ++ep_stats.victim_idle;
        ep_release(&victims.owner);
        ++ep_stats.victim_frees;
    }
    if (off || victims.pixels || !demand || (victims.retry && --victims.retry)) return;
    unsigned limit=VICTIMS;
    /* Leave a quarter of the heap plus room for alignment/metadata. */
    const uint32_t reserve=ep_stats.capacity/4+4096;
    while (limit>=8 && ep_stats.available<reserve+limit*TILE_BYTES) limit/=2;
    if (limit<8) return;
    victims.pixels=ep_open(&victims.owner,EP_WORK,limit*TILE_BYTES);
    if (!victims.pixels) { victims.retry=10; ++ep_stats.victim_fail; return; }
    ep_stats.victim_limit=limit;
    memset(victims.slot,0,sizeof victims.slot);
    memset(victims.age,0,sizeof victims.age);
    ++ep_stats.victim_loans;
}

void ep_victim_reset(void)
{
    memset(victims.slot,0,sizeof victims.slot);
    memset(victims.age,0,sizeof victims.age);
}

/* A tile had to come back from the GS: what the loan is taken for. */
void ep_victim_read(void) { ++ep_stats.victim_reads; }

void ep_service(uint32_t available, uint32_t capacity)
{
    const uint32_t samples = ep_stats.samples;
    ep_sample(available, capacity);
    if (samples == ep_stats.samples) return;
    victim_service();
    if (ep_stats.pressure < EP_HIGH) return;
    /* One recoverable record per sample. No global collection, compaction
     * or touching the render list. Owners choose what is safe to discard. */
    uint32_t n = disc_trim_record();
    if (!n) n = texpack_trim_one();
    if (n) {
        ++ep_stats.trimmed;
        ep_stats.trim_bytes += n;
    }
}

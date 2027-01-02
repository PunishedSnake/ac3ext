/*
 * logic/planes.c - aircraft of another game of the player's that he can fly:
 * for now those of his Ace Combat 2 (docs/AIRCRAFT_IMPORT.md, "Flying them").
 *
 * The game knows 36 aircraft by number, and asks tables of that length for a
 * great many things: which pack, which sounds, how it stands on a carrier. A
 * plane of ours therefore takes the place of one of them, the one it is most
 * like, and brings its own of what makes it another: model, textures and the
 * silhouette of the damage display in the pack's place; its performance; its
 * guns and weapons; its card in the hangar. Whoever asks for the number of the
 * player's aircraft gets the game's; whoever asks here gets the plane.
 */
#include "logic/planes.h"
#include "logic/free_flight.h"
#include "logic/skins.h"
#include "logic/tls_card.h"

#define K_VARIANTS 0x80111A54u          /* 12 bytes an aircraft: how many guns, weapons, the usual ones, the lists */

_Static_assert(sizeof(Plane) == 640, "planes.py");
FILE *storage_open_mode(const char *name, const char *mode);
void rt_log(const char *fmt, ...);

static Plane *s_planes;
static u32 s_count, s_record;           /* s_record: where the flown one's performance and wingtips lie, in the game's memory */
static s32 s_flown;                     /* its number, or 0 */
static bool s_looked;
void planes_retry(void) { if (!s_count) s_looked = false; }

static bool part_valid(u32 at, u32 bytes, u32 first, u32 end)
{
    return bytes && at >= first && at < end && bytes <= end - at;
}

static bool plane_valid(const Plane *p, u32 first, u32 end)
{
    const u8 *c = p->choice;
    if (!p->like || p->like >= PLANE_FIRST || !c[0] || c[0] > 4 || !c[1] || c[1] > 4 ||
        c[2] >= 6 || c[3] >= 9 || !memchr(p->model, 0, sizeof p->model) ||
        !memchr(p->name, 0, sizeof p->name) || !memchr(p->whole, 0, sizeof p->whole)) return false;
    for (u32 i = 0; i < c[0]; ++i) if (c[4 + i] >= 6) return false;
    for (u32 i = 0; i < c[1]; ++i) if (c[8 + i] >= 9) return false;
    return p->model_size <= 0x4000 && p->flight_size <= 27000 &&
        part_valid(p->hangar_at, p->hangar_size, first, end) &&
        part_valid(p->model_at, p->model_size, first, end) &&
        part_valid(p->pictures_at, p->pictures_size, first, end) &&
        part_valid(p->flight_at, p->flight_size, first, end);
}

u32 planes(void)
{
    if (s_looked) return s_count;
    s_looked = true;
    FILE *const f = storage_open_mode("PLANES.BIN", "rb");
    u32 head[4];
    if (!f) return 0;
    if (fread(head, 4, 4, f) == 4 && head[0] == 0x50334341u && head[1] == 1 &&
        head[2] && head[2] <= IMPORT_LIMIT && head[3] <= 0x7fffffffu &&
        !fseek(f, 0, SEEK_END) && ftell(f) == (long)head[3] && !fseek(f, sizeof head, SEEK_SET) &&
        (s_planes = malloc(head[2] * sizeof *s_planes))) {
        u32 n = 0;
        if (fread(s_planes, sizeof *s_planes, head[2], f) == head[2])
            while (n < head[2] && plane_valid(&s_planes[n], sizeof head + head[2] * sizeof *s_planes, head[3])) ++n;
        if (n == head[2]) s_count = n;
        else { free(s_planes); s_planes = NULL; }
    }
    fclose(f);
    rt_log("planes: PLANES.BIN has %u\n", (unsigned)s_count);
    return s_count;
}
const Plane *plane(s32 id) { return id >= PLANE_FIRST && (u32)(id - PLANE_FIRST) < planes() ? &s_planes[id - PLANE_FIRST] : NULL; }

s32 plane_next(s32 now, s32 by, bool (*ok)(s32))
{
    const s32 last = skins_last();
    for (s32 k = 0; k <= last; ++k) {
        now += by;
        if (now > last) now = FF_AIRCRAFT_FIRST;
        if (now < FF_AIRCRAFT_FIRST) now = last;
        if (free_flight_aircraft_ok(now) && (!ok || ok(now))) break;
    }
    return now;
}
u32 plane_board(s32 id)
{
    const Plane *const p = plane(id);
    skin_wear(id);                      /* (an ace's: one of the game's own, painted) */
    id = skin_base(id);
    s_flown = p ? id : 0;
    s_record = 0;
    if (p) rt_log("planes: %s flies as aircraft %u\n", p->whole, (unsigned)p->like);
    return p ? p->like : id > 0 && id < PLANE_FIRST ? (u32)id : 1u;
}
/* (as the hangar puts them down: o2_selector_commit_variants) */
void plane_arm(void)
{
    static const u8 k_air[9] = { 0, 1, 2, 1, 4, 10, 7, 1, 6 }, k_ground[9] = { 0, 1, 2, 3, 4, 10, 7, 5, 6 };
    const Plane *const p = plane_flown();
    const u32 scene = mem_r32(G_SCENE);
    if (!p || p->choice[3] >= sizeof k_air) return;
    mem_w8(scene + 0x3A9, p->choice[2] + 1u);
    mem_w8(scene + 0x3AA, k_air[p->choice[3]]);
    mem_w8(scene + 0x3AB, k_ground[p->choice[3]]);
}
const Plane *plane_flown(void) { return s_flown ? plane(s_flown) : NULL; }
s32 plane_boarded(void) { return s_flown ? s_flown : skin_worn() ? skin_worn() : mem_r16s(mem_r32(G_SCENE) + SC_AIRCRAFT); }

static s32 stock_id(s32 id)
{
    const s32 base = skin_base(id);
    return base > 0 && base < PLANE_FIRST ? base : 0;
}

const char *plane_model(s32 id) { const Plane *const p = plane(id); return p ? p->model : k_aircraft[stock_id(id)].model; }
const char *plane_name(s32 id) { const Plane *const p = plane(id); return p ? p->name : skin(id) ? skin(id)->name : k_aircraft[stock_id(id)].name; }
const char *plane_maker(s32 id) { return plane(id) ? "ACE COMBAT 2" : k_makers[k_aircraft[stock_id(id)].maker]; }

/* `size` bytes of the file at `at` into the game's memory */
bool plane_read(u32 guest, u32 at, u32 size)
{
    if (!guest || !size) return false;
    u8 *const to = mem_ptr(guest, size);
    if (to && pantry_planes(to, at, size)) return true;
    FILE *const f = to ? storage_open_mode("PLANES.BIN", "rb") : NULL;
    const bool ok = f && !fseek(f, (long)at, SEEK_SET) && fread(to, 1, size, f) == size;
    if (f) fclose(f);
    if (!ok) rt_log("planes: PLANES.BIN cannot be read at %u\n", (unsigned)at);
    return ok;
}

/* ---- the hangar ---- */

/* The cards of the weapons are pictures of two bits, two on each other in one
 * of four: the plasma beam's is the fourth of the upper ones. The TLS has that
 * weapon's place, and its card there while an aircraft with one is shown. */
static void card_put(bool ours)
{
    enum { X = 768 + 36, Y = 10, W = 12, H = 88 };
    static u32 s_was[H][3];             /* the game's, two bits a dot */
    const u32 room = mem_alloc(2 * W * H + 8), at = room + 8;
    if (!room) return;
    const u16 rect[4] = { X, Y, W, H };
    for (u32 k = 0; k < 4; ++k) mem_w16(room + 2 * k, rect[k]);
    psx_store_image(room, at);
    bool there = true;
    u32 now[H][3];
    for (u32 y = 0; y < H; ++y) for (u32 w = 0; w < 3; ++w) {
        u32 bits = 0;
        for (u32 i = 0; i < 16; ++i) bits |= (mem_r16(at + 2 * (W * y + 4 * w + i / 4)) >> (4 * (i & 3) + 2) & 3u) << 2 * i;
        now[y][w] = bits;
        there = there && bits == k_tls_card[y][w];
    }
    if (there != ours) {
        if (ours) memcpy(s_was, now, sizeof s_was);
        for (u32 y = 0; y < H; ++y) for (u32 x = 0; x < W; ++x) {
            const u32 bits = (ours ? k_tls_card[y][x / 4] : s_was[y][x / 4]) >> 8 * (x & 3);
            u32 v = mem_r16(at + 2 * (W * y + x)) & 0x3333u;
            for (u32 i = 0; i < 4; ++i) v |= (bits >> 2 * i & 3u) << (4 * i + 2);
            mem_w16(at + 2 * (W * y + x), v);
        }
        psx_load_image(room, at);
    }
    heap_set(room);
}

bool plane_shown(s32 id)
{
    const Plane *const p = plane(id);
    card_put(p && p->tls);
    if (!p) return false;
    const u32 room = mem_alloc(p->hangar_size + 64);
    if (!room) return false;
    const bool ok = plane_read(room, p->hangar_at, p->hangar_size);
    if (ok) ld_upload_tims(ld_relocate_dir(room), mem_r32s(room));
    heap_set(room);
    return ok;
}

u32 plane_choice(u32 aircraft, u32 k)
{
    const Plane *const p = plane_flown();
    if (aircraft >= PLANE_FIRST || k >= sizeof p->choice) return 0;
    const u32 value = p && aircraft == p->like ? p->choice[k] : mem_r8(K_VARIANTS + 12 * aircraft + k);
    if (k < 2) return AC3_MIN(value, 4u);
    const bool gun = k == 2 || (k >= 4 && k < 8);
    return value < (gun ? 6u : 9u) ? value : 0;
}

/* ---- the flight ---- */

void plane_pictures(u32 room)
{
    const Plane *const p = plane_flown();
    if (p && plane_read(room, p->pictures_at, p->pictures_size)) ld_upload_tims(ld_relocate_dir(room), mem_r32s(room));
}
u32 plane_models(u32 at)
{
    const Plane *const p = plane_flown();
    if (p && plane_read(at, p->flight_at, p->flight_size)) return at + ((p->flight_size + 3) & ~3u);
    s_flown = 0;                        /* (cannot be read: the game's own it is) */
    return 0;
}
/* its definition, and behind it what the game has in its program */
u32 plane_definition(u32 at)
{
    const Plane *const p = plane_flown();
    if (!p) return 0;
    s_record = at + sizeof p->def;
    memcpy(mem_ptr(at, sizeof p->def), p->def, sizeof p->def);
    memcpy(mem_ptr(s_record, sizeof p->flying), p->flying, sizeof p->flying);
    memcpy(mem_ptr(s_record + sizeof p->flying, sizeof p->tips), p->tips, sizeof p->tips);
    return s_record + sizeof p->flying + sizeof p->tips;
}
u32 plane_flying(void) { return plane_flown() ? s_record : 0; }
u32 plane_tips(u32 e) { return plane_flown() && s_record && e == slot(0) ? s_record + sizeof((Plane *)0)->flying : 0; }

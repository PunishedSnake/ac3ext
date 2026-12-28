/* Exercise four stamp sizes with the live roster, including final CLUT and
 * atlas packing. Test both ordinary and turned atlas patches. */
#include "logic/paint.c"
#include "logic/aces.h"
#include <assert.h>
#include <stdio.h>

enum { W = 160, H = 96 };
static Texel skin[H * W];
static u8 is[H * W], page[PAINTED_PAGE], rim[H * W], edge[H * W];
static u16 clut[16];
static Job job;

static u16 sample(const Sheet *s, u32 view, s32 a, s32 b)
{
    const s32 x = s->x[view] + (s->turned[view] ? b : a), y = s->y[view] + (s->turned[view] ? a : b);
    const u8 c = page[128 * y + x / 2] >> (4 * (x & 1)) & 15;
    assert(c && clut[c]);
    return clut[c];
}

static void check_wings(const Ace *a, const WingMark *mark, s32 size, bool dump)
{
    Sheet s = { .low = { -48, -12, -80 }, .high = { 48, 12, 80 },
        .wide = { W }, .tall = { H }, .x = { PAD }, .y = { PAD }, .scale = { 1 },
        .out_wide = { W }, .out_tall = { H }, .rim = { rim }, .edge = { edge }, .turned = { size == 7 } };
    memset(skin, 0, sizeof skin);
    for (s32 j = 0; j < H; ++j) {
        const s32 span = j < H / 2 ? j : H - j - 1;
        const s32 start = size < 23 ? 97 : 92 - span, chord = size == 7 ? 8 : size == 11 ? 12 : size == 17 ? 18 : 32 + span;
        for (s32 i = 0; i < chord; ++i) {
            const s32 k = j * W + start + i;
            skin[k].on = PAINTED;
            skin[k].shade = i % 9 == 0;
            edge[k] = (u8)(i + 1);
            rim[k] = (u8)(3 * (i < chord / 2 ? i + 1 : chord - i));
        }
    }
    const WingPlace p = wing_place(skin, W, H);
    assert(p.size == size);
    read_layers(&job, a->paint.layers);
    memset(clut, 0, sizeof clut);
    picture(&job, (Markings){ .local = mark }, &s, TOP, skin, is, page, clut);
    u32 inks = 0;
    for (s32 y = 0; y < size; ++y) for (s32 x = 0; x < size; ++x) {
        const u8 c = wing_pixel(mark, size, x, y);
        if (!c) continue;
        inks |= 1u << (c - 1);
        const u16 expected = to_555(mark->ink[c - 1], 1);
        assert(sample(&s, TOP, p.along + y, p.across + x) == expected);
        assert(sample(&s, TOP, p.along + y, H - p.across - size + x) == expected);
    }
    assert(inks);
    if (dump) {
        printf("%s %d", mark->name, size);
        for (s32 y = 0; y < size; ++y) for (s32 x = 0; x < size; ++x)
            printf(" %04x", sample(&s, TOP, p.along + y, H - p.across - size + x));
        puts("");
    }
}

/* Each projected view is solid except in the rejection tests below. Compare
 * every packed texel to the intended location, including the clear mask. */
static void check_guest(const GuestLayout *g, u32 view)
{
    Sheet s = { .low = { -48, -12, -80 }, .high = { 48, 12, 80 } };
    const bool top = view == TOP;
    s.wide[view] = W; s.tall[view] = H;
    s.x[view] = s.y[view] = PAD;
    s.scale[view] = 1;
    s.turned[view] = view == RIGHT || top;
    const u32 id = top ? g->wing : view == LEFT || view == RIGHT ? g->fin : 0;
    const Insignia *badge = &k_badges[id];
    memset(skin, 0, sizeof skin);
    for (u32 k = 0; k < H * W; ++k) skin[k].on = top ? PAINTED : FIN;
    read_layers(&job, "all 808080");
    memset(clut, 0, sizeof clut);
    picture(&job, (Markings){ .guest = g }, &s, view, skin, is, page, clut);
    const s32 n = !id ? 0 : top ? (id == BADGE_ERUSEA ? 5 : 7) : id == BADGE_STRIKES ? 15 : 9;
    const s32 a = W * (top ? g->chord : g->aft) / 100 - n / 2;
    const s32 b = H * (top ? g->across : g->down) / 100 - n / 2;
    u32 count = 0;
    for (s32 j = 0; j < H; ++j) for (s32 i = 0; i < W; ++i) {
        const s32 x = top ? j - (g->pair && j >= H / 2 ? H - b - n : b) : view == RIGHT ? n - 1 - (i - a) : i - a;
        const s32 y = top ? i - a : j - b;
        const u8 c = x >= 0 && x < n && y >= 0 && y < n ? badge_pixel(badge, n, x, y) : 0;
        count += !!c;
        assert(sample(&s, view, i, j) == to_555(c ? badge->ink[c - 1] : 0x808080, 1));
    }
    assert((count != 0) == (id != 0));
    if (!id) return;
    for (u32 k = 0; k < H * W; ++k) skin[k].on = k % 2 ? KEPT : GLASS;
    assert(!badge_place(g, view, skin, W, H).size);
    for (u32 k = 0; k < H * W; ++k) skin[k].on = top ? FIN : PAINTED;
    assert(!badge_place(g, view, skin, W, H).size);
    if (top && g->pair) {
        for (u32 k = 0; k < H * W / 2; ++k) skin[k].on = PAINTED;
        assert(!badge_place(g, view, skin, W, H).size);
    }
}

static void check_tail(void)
{
    s_sheet.low = (P3){ -50, 0, -100 };
    s_sheet.high = (P3){ 50, 40, 100 };
    const Surface s = { .flight = true };
    Polygon p = { .corners = 3, .normal = { 1, 0, 0 },
        .at = { { 20, 8, -60 }, { 20, 29, -70 }, { 20, 29, -40 } } };
    assert(player_material(&s, 16, &p, false) == PAINTED);
    assert(player_material(&s, 16, &p, true) == FIN);
    p.normal = (P3){ 0, -1, 0 };
    assert(player_material(&s, 16, &p, true) == PAINTED);
}

int main(int argc, char **argv)
{
    /* The game fills this table at paint load, before evaluating camouflage. */
    for (u32 k = 0; k < 256; ++k) s_cos[k] = cosf((float)k * 6.2831853f / 256);
    u32 guests = 0, locals = 0, seen = 0;
    for (u32 k = 0; k < aces(); ++k) {
        const Ace *const a = ace(k);
        read_layers(&job, a->paint.layers);
        const Markings marks = markings_for(a->paint.whose, a->plane);
        assert(!custom_mark(&job, TOP) && !custom_mark(&job, LEFT));
        if (ace_guest(k)) {
            const GuestLayout *g = marks.guest;
            assert(g && !marks.local && !strcmp(g->name, a->name));
            if (!strcmp(a->name, "ZOE") || !strcmp(a->name, "HUGIN") || !strcmp(a->name, "SELENE"))
                assert(!g->fin && !g->wing);
            else if (!strcmp(a->name, "PASTERNAK")) assert(!g->fin && g->wing == BADGE_STRIGON && !g->pair);
            else assert(g->fin);
            if (g->pair) assert(g->wing == BADGE_ERUSEA || g->wing == BADGE_USTIO);
            for (u32 v = 0; v < VIEWS; ++v) check_guest(g, v);
            ++guests;
        } else {
            const u32 maker = a->plane <= 9 ? 0 : a->plane <= 17 ? 1 : a->plane <= 25 ? 2 : 3;
            assert(!marks.guest && marks.local == &k_factory_marks[maker]);
            const bool show = argc == 2 && !(seen & (1u << maker));
            seen |= 1u << maker;
            check_wings(a, marks.local, 23, show);
            check_wings(a, marks.local, 17, show);
            check_wings(a, marks.local, 11, show);
            check_wings(a, marks.local, 7, show);
            ++locals;
        }
        job.layer[0].shape = MARK;
        job.layer[0].views = 1 << LEFT;
        job.layer[0].on = OFF_FIN;
        assert(!custom_mark(&job, LEFT));
        job.layer[0].on = ON_FIN;
        assert(custom_mark(&job, LEFT) && !custom_mark(&job, TOP));
        job.layer[0].views = 1 << TOP;
        assert(custom_mark(&job, TOP) && !custom_mark(&job, LEFT));
    }
    check_tail();
    assert(locals == 47);
    assert(guests == 15 && guests == AC3_COUNT(k_guests));
    /* One bad texel on either wing must disqualify an exact fit. */
    memset(skin, 0, sizeof skin);
    for (s32 j = 15; j < 22; ++j) for (s32 i = 96; i < 103; ++i)
        skin[j * W + i].on = skin[(H - j - 1) * W + i].on = PAINTED;
    assert(wing_place(skin, W, H).size == 7);
    for (u8 bad = 0; bad <= GLASS; ++bad) if (bad != PAINTED) {
        skin[(H - 19) * W + 99].on = bad;
        assert(!wing_place(skin, W, H).size);
    }
    (void)argv;
    return 0;
}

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

static u16 sample(const Sheet *s, s32 a, s32 b)
{
    const s32 x = s->x[TOP] + (s->turned[TOP] ? b : a), y = s->y[TOP] + (s->turned[TOP] ? a : b);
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
    picture(&job, mark, &s, TOP, skin, is, page, clut);
    u32 inks = 0;
    for (s32 y = 0; y < size; ++y) for (s32 x = 0; x < size; ++x) {
        const u8 c = wing_pixel(mark, size, x, y);
        if (!c) continue;
        inks |= 1u << (c - 1);
        const u16 expected = to_555(mark->ink[c - 1], 1);
        assert(sample(&s, p.along + y, p.across + x) == expected);
        assert(sample(&s, p.along + y, H - p.across - size + x) == expected);
    }
    assert(inks);
    if (dump) {
        printf("%s %d", mark->name, size);
        for (s32 y = 0; y < size; ++y) for (s32 x = 0; x < size; ++x)
            printf(" %04x", sample(&s, p.along + y, H - p.across - size + x));
        puts("");
    }
}

int main(int argc, char **argv)
{
    /* The game fills this table at paint load, before evaluating camouflage. */
    for (u32 k = 0; k < 256; ++k) s_cos[k] = cosf((float)k * 6.2831853f / 256);
    u32 guests = 0, locals = 0, seen = 0;
    for (u32 k = 0; k < aces(); ++k) {
        const Ace *const a = ace(k);
        read_layers(&job, a->paint.layers);
        const WingMark *const mark = wing_mark(&job, a->paint.whose, a->plane);
        assert(mark);
        bool show = argc == 2;
        if (ace_guest(k)) {
            assert(!strcmp(a->name, mark->name));
            ++guests;
        } else {
            const u32 maker = a->plane <= 9 ? 0 : a->plane <= 17 ? 1 : a->plane <= 25 ? 2 : 3;
            assert(mark == &k_factory_marks[maker]);
            show = show && !(seen & (1u << maker));
            seen |= 1u << maker;
            ++locals;
        }
        for (u32 i = 0; i < 3; ++i) for (u32 j = 0; j < i; ++j)
            assert(to_555(mark->ink[i], 1) != to_555(mark->ink[j], 1));
        check_wings(a, mark, 23, show);
        check_wings(a, mark, 17, show);
        check_wings(a, mark, 11, show);
        check_wings(a, mark, 7, show);
        job.layer[0].shape = MARK;
        job.layer[0].views = 1 << LEFT;
        assert(wing_mark(&job, a->paint.whose, a->plane) == mark);
        job.layer[0].views = 1 << TOP;
        assert(!wing_mark(&job, a->paint.whose, a->plane));
    }
    assert(locals == 47);
    assert(guests == 15 && guests == AC3_COUNT(k_wing_marks));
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

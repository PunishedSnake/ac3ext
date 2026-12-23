/*
 * flight_compare/pictures.h - whole pictures: both games run on from a RAM
 * image (the tick, the camera, every draw pass, the frame's end) with the
 * same buttons, and each picture is compared. Part of driver.c.
 */
static struct psx_pad s_pad;
static void poll_pad(u32 field, struct psx_pad pads[2]) { (void)field; pads[0] = s_pad; }
static void press(int picture, u32 s)
{
    static const u8 stick[4] = { 0x00, 0x80, 0x80, 0xFF };
    u32 r = s * 2654435761u;
    r ^= r >> 15; r *= 2246822519u; r ^= r >> 13;
    s_pad = (struct psx_pad){ .connected = 1, .type = 0x73, .lx = stick[r & 3], .ly = stick[(r >> 2) & 3], .rx = 0x80, .ry = 0x80 };
    if (r & 0x10) s_pad.buttons |= PAD_CROSS;
    if (r & 0x20) s_pad.buttons |= PAD_CIRCLE;
    if ((r & 0xC0) == 0xC0) s_pad.buttons |= PAD_SQUARE;
    if ((r & 0x300) == 0x300) s_pad.buttons |= PAD_TRIANGLE;
    s_pad.buttons |= r & 0x400 ? PAD_R1 : r & 0x800 ? PAD_L1 : 0;
    if ((r & 0x3000) == 0x3000) s_pad.buttons |= PAD_R2;
    if ((r & 0xC000) == 0xC000) s_pad.buttons |= PAD_L2;
    if ((r & 0xF0000) == 0xF0000 && picture % 12 < 2) s_pad.buttons |= PAD_START;
    if ((r & 0xF00000) == 0xF00000 && picture % 12 < 2) s_pad.buttons |= PAD_SELECT;
    if (picture % 2 && (r & 0x1000000)) s_pad.buttons &= (u16)~(PAD_CIRCLE | PAD_CROSS);
}

/* the environment as other missions have it, both games the same: the sky's
 * kind, clouds, weather, the sun, view filters, animated palettes */
static void fuzz(u8 *image, u32 s)
{
    Game g = { .ram = image };
    u8 *byte(u32 a) { return image + (a & 0x1FFFFF); }
    void half(u32 a, u32 v) { const u16 h = (u16)v; memcpy(byte(a), &h, 2); }
    s_seed = s * 77777u + 5;
    for (int i = 0; i < 5; ++i) rnd();
    const u32 world = rd(&g, 0x800BCE54u), scene = rd(&g, 0x800BCE60u), map = rd(&g, world + 580), sky = rd(&g, world + 616);
    const u32 kind = getenv("SKY") ? (u32)atoi(getenv("SKY")) : 1 + rnd() % 4;
    half(map + 2, (rd(&g, map) >> 16 & ~7u) | kind | (rnd() & 0x740));
    *byte(map + 110) = rnd() & 1;
    *byte(map + 111) = (u8)(rnd() % 6);
    half(map + 108, rnd() & 1 ? (rnd() & 1 ? 0x100 : 0) | rnd() % 3 : 0);
    if (rnd() & 1) wr(&g, map + 112, 0x3A000000u | (rnd() * 0x101 & 0xFFFFFF));
    *byte(sky + 28) = (u8)rnd(); *byte(sky + 29) = (u8)(1 + rnd() % 200); *byte(sky + 27) = rnd() & 1;
    if (rnd() & 1) half(sky + 30, rnd() % 4200);
    *byte(sky + 4) ^= rnd() & 1;
    wr(&g, world, rd(&g, world) | (rnd() & 4) | (rnd() & 3 ? 0 : 8));
    half(scene + 942, rnd() & 7);
    if (rnd() & 1) *byte(scene + 933) = 1;
    if (rnd() & 1) {
        wr(&g, map + 116, 1 + rnd() % 4);
        for (u32 i = 0; i < 48; i += 4) wr(&g, map + 120 + i, rnd() << 16 | (rnd() & 0x7F));
    }
    /* the HUD: the map, the landing aid and its kind, a message on its way,
     * the sign in the corner, the speaker's picture, alerts, a clock that
     * runs down, bombs, the view through the cockpit */
    if (rnd() & 1) { wr(&g, scene + 296, rd(&g, scene + 296) | 0x8000); *byte(scene + 2394) = 0; }
    if (rnd() & 1) { wr(&g, world + 4, rd(&g, world + 4) | 0x800); *byte(0x800B1FC4u + 4 * rd(&g, 0x800BCEA8u)) = (u8)(rnd() % 7); }
    if (rnd() & 1) { *byte(0x800BCFD4u) = (u8)(1 + rnd() % 3); half(0x800BCFD6u, rnd() % 200); }
    if (rnd() & 1) { *byte(0x800C7172u) = 2; *byte(0x800C7173u) = (u8)(rnd() % 32); *byte(0x800C7176u) = (u8)(rnd() % 44); *byte(0x800C7177u) = (u8)(rnd() % 42); }
    if (rnd() & 1) wr(&g, 0x800C6ECCu, rnd() & 3);
    if (rnd() & 1) { half(0x800C6D64u, 1); wr(&g, 0x800C6D60u, rnd() % 4000); }
    if (rnd() & 1) *byte(scene + 938) = (u8)(rnd() % 10);
    if (rnd() & 1) half(scene + 908, (u32 const[]){ 18, 37, 30, 25 }[rnd() & 3]);
    if (rnd() & 1) wr(&g, rd(&g, 0x800BCE54u) + 8, 1);
    if (rnd() & 1) {
        const u32 ms = rd(&g, 0x800BCFECu);
        wr(&g, ms + 272, 6); wr(&g, ms + 276, 40); wr(&g, ms + 284, 3);
        for (u32 i = 0; i < 6; ++i) { wr(&g, ms + 8 + 8 * i, (1 + rnd() % 3) | (rnd() % 20) << 8 | (rnd() % 8) << 16); wr(&g, ms + 12 + 8 * i, (rnd() % 200) << 16 | rnd() % 300); }
    }
    const u32 cam = rd(&g, 0x800BD098u);
    if (rnd() & 1) { wr(&g, cam + 28, rnd() % 150); wr(&g, cam + 4, rnd() % 7); wr(&g, cam + 32, rnd() % 7); }
    if (rnd() & 1) half(rd(&g, 0x800BCE5Cu) ? rd(&g, rd(&g, 0x800BCE5Cu)) + 78 : 0x800BCFF0u, rnd() % 200);
}

/* what the game itself remembers must not depend on how it draws: RAM but
 * for the tables, the packets, the cursor and the stack. A packet template
 * ends its chain in the draw list where it led on in the table. */
static int ram_differs(const char *name, int picture)
{
    static u8 skip[RAM / 4];
    const Game *a = &game[0], *b = &game[1];
    const u32 world = rd(a, 0x800BCE54u);
    int ranges = 0;
    memset(skip, 0, sizeof skip);
    void leave(u32 at, u32 n) { for (u32 i = 0; i < n; i += 4) skip[((at & 0x1FFFFC) + i) / 4 % (RAM / 4)] = 1; }
    for (u32 k = 0; k < 2; ++k) { leave(rd(a, world + 24 + 4 * k), 4 * 4096); leave(rd(a, world + 32 + 4 * k), 0x1B800); }
    leave(world + 20, 4);
    leave(0x801F0000u, 0x10000);
    if (s_between) leave(rd(a, 0x800BCE60u) + 72, 8);       /* (the root counter as the frame ends: a field on) */
    /* the HUD's packet templates, two of each, and how many are in use (builds before its records) */
    static const struct { u32 at, own, size; } hud[] = { { 0x800BD060u, 8, 0x424 }, { 0x800BD074u, 0x28, 0x9D4 }, { 0x800BCFA8u, 0x1C, 0x1080 }, { 0x800BCFB8u, 0x18, 0x1558 },
                                                         { 0x800BCFC4u, 0x10, 0x278 }, { 0x800BCFE0u, 0x14, 0x1450 }, { 0x800BCFECu, 8, 0x788 } };
    for (u32 i = 0; i < 7; ++i) {
        const u32 own = rd(a, hud[i].at);
        leave(hud[i].at + 4, i ? 4 : 0);
        leave(own + 8, hud[i].own - 8);
        for (u32 k = 0; k < 2; ++k) leave(rd(a, own + 4 * k), hud[i].size);
    }
    leave(rd(a, 0x800BCFECu) + 264, 8); leave(0x800BCFE8u, 4);
    leave(0x800BD2B0u, 0x2040);                             /* the screen's own: its table, its few packets */
    for (u32 k = 0; k < 3; ++k) leave(0x800BD0ECu + 92 * k, 64);   /* (the DRAWENVs' packets) */
    for (u32 i = 0; i < RAM; i += 4) {
        const u32 x = rd(a, i), y = rd(b, i);
        if (skip[i / 4] || x == y || x == UNTOUCHED || y == UNTOUCHED) continue;
        if ((x ^ y) >> 24 == 0 && (y & 0xFFFFFF) == 0xFFFFFF) continue;     /* (a chain's end) */
        if (ranges++ < 4) printf("  %s after %d pictures: RAM %08X is %08X in A, %08X in B\n", name, picture, 0x80000000u + i, x, y);
    }
    return ranges;
}

/* The projection is not in the game's RAM (logic/geom.h; the PS1's
 * coprocessor held it): set when the mission begins and when the view
 * changes, a RAM image does not hold it. Without this the
 * focal length was 0 and all geometry one point, until (in missions whose
 * HUD has the compass) hud_compass had set it again (mission_init). */
static void projection(Game *g)
{
    u32 *through = view_of(g);
    memset(through, 0, 31 * sizeof(u32));
    through[29] = 0x155; through[30] = 0x100;               /* (init_geom) */
    const u32 view = rd(g, rd(g, 0x800BCE54u) + 40), w = rd(g, view + 40);
    const s16 h = (s16)rd(g, view + 36);
    ((void (*)(s32))sym(g, "set_geom_screen"))(h);
    ((void (*)(s32, s32, s32))sym(g, "depth_cue"))((s16)w, (s16)(w >> 16), h);
}

static int pictures(int count, u32 seed, int images, char **image)
{
    long total = 0, kinds[P_TILE + 1] = { 0 }, done = 0;
    int bad = 0;
    for (int f = 0; f < images; ++f) {
        static u8 start[RAM];
        FILE *file = fopen(image[f], "rb");
        if (!file || fread(start, 1, RAM, file) != RAM) die("%s: not a 2 MB image", image[f]);
        fclose(file);
        if (getenv("FUZZ")) fuzz(start, seed + 31u * (u32)f);
        u32 phase[2];
        for (int k = 0; k < 2; ++k) {
            game_is(k);
            tables_begin();
            memcpy(cur->ram, start, RAM);
            memset(cur->scratch, 0, 1024);
            cur->machine_init();
            cur->machine->poll_input = poll_pad;
            memset(cur->ac3, 0, sizeof *cur->ac3);
            cur->ac3->sp = 0x801FFFF0u - 0x18;          /* (boot.c) */
            projection(cur);
            press(0, seed);
            phase[k] = cur->frame_begin();
        }
        int p = 0, stop = 0;
        for (; p < count && !stop; ++p) {
            const u32 s = seed * 7919u + (u32)p / 12;
            for (int k = 0; k < 2 && !stop; ++k) {
                game_is(k);
                cur->n = 0; s_from = 0;
                press(p, s);
                if (sigsetjmp(s_crash, 1)) {
                    printf("%s: signal %d in %s at picture %d, phase %08X\n", image[f], s_signal, cur->name, p, phase[k]);
                    stop = 1; bad += k;                 /* (A itself: the image led nowhere) */
                    break;
                }
                if (!cur->phase_run(phase[k])) { stop = 1; break; }
                phase[k] = cur->main_loop_step(cur->ac3->phase_result);
                if (cur->next_picture) cur->next_picture();
            }
            if (stop) break;
            if (s_between) {                            /* the game itself must not know of them */
                if (buffer_of(&game[0]) == buffer_of(&game[1]) && ram_differs(image[f], p)) { ++bad; break; }
                const bool end = s_kept && *(int *)dlsym(game[1].lib, "g_tail_drew");       /* (drawn after the picture between) */
                if ((s_no_match || end) && phase[0] == phase[1]) { ++s_skipped; continue; }
            }
            const int at = first_difference();
            if (at >= 0 || phase[0] != phase[1]) {
                printf("%s: picture %d differs (phases %08X %08X)\n", image[f], p, phase[0], phase[1]);
                if (at >= 0) show_difference(at);
                ++bad;
                break;
            }
            total += game[0].n;
            ++done;
            for (int i = 0; i < game[0].n; ++i) ++kinds[game[0].prim[i].cls];
        }
        if (!stop && p == count && !s_between) bad += ram_differs(image[f], p) != 0;
    }
    printf("%ld pictures, %ld primitives", done, total);
    if (s_between) printf(" (%u pictures between, %u ticks without a comparison)", s_pairs, s_skipped);
    for (int c = P_POLY; c <= P_TILE; ++c) printf("%s %ld %ss", c == P_POLY ? ":" : ",", kinds[c], class_name[c]);
    printf("; %d differ", bad);
    if (s_fractions || s_depths) printf(", %ld places in the pixel and %ld depths do", s_fractions, s_depths);
    printf(" (at most %u records, %u words, %u items)", peak_recs, peak_words, peak_items);
    printf("\n");
    return bad;
}

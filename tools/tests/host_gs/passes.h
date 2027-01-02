/* host_gs/passes.h - EDGE SMOOTHING on the host (flight_passes.py): is every
 * pass of a world the first one again?
 *
 * The chains VIF1 gets are taken apart as VIF, GIF, GS and VU1's memory would:
 * every register, every UNPACK, every image transfer. Each thing drawn (an
 * XYZ2 of the EE's, an MSCAL of VU1's) is hashed with all it depends on: the
 * registers of its context, the palette loaded, what the texture's place in
 * GS memory holds, VU1's memory as far as this pass filled it. The passes'
 * * places are switched off (g_samples_test), so their hashes must be the
 * first pass's, one for one. Where the renderer says a picture cannot be
 * repeated, there are no passes: that is counted. */
typedef struct { uint64_t h, reg[0x50], clut; uint32_t what; } Event;    /* (the registers: for the report) */
enum { EVENTS = 1 << 16, CHAINS = 64 };
static Event s_ev[EVENTS];
static struct { const void *at; uint32_t from, to; } s_chain[CHAINS];
static uint32_t s_evs, s_chains, s_passes, s_pictures_again, s_events_checked, s_pass_errors;

static uint64_t s_gs[128], s_mem_hash[16384], s_clut_hash;
static uint32_t s_vumem[1024][4], s_vu_stamp[1024], s_vu_now = 1;
#define MIX(h, v) ((h) = ((h) ^ (uint64_t)(v)) * 0x9E3779B97F4A7C15ull, (h) ^= (h) >> 29)

/* GS memory, by the base it was written with: 32 bytes a cell */
enum { CELLS = 1 << 20 };
static struct { uint64_t key, h; } *s_cell;
static uint64_t *cell(uint32_t base, uint32_t row, uint32_t col)
{
    const uint64_t key = 1ull << 63 | (uint64_t)base << 32 | row << 12 | col;
    uint32_t at = (uint32_t)((key * 0x9E3779B97F4A7C15ull) >> 44);
    while (s_cell[at].key && s_cell[at].key != key) at = (at + 1) & (CELLS - 1);
    s_cell[at].key = key;
    return &s_cell[at].h;
}
static struct { uint32_t left, base, row, col, bytes, rows; uint8_t line[8192]; uint32_t have; } s_image;
static uint32_t psm_bits(uint32_t psm) { return psm == 0x14 ? 4 : psm == 0x13 ? 8 : psm == 2 || psm == 0x0A ? 16 : 32; }
static void image_start(uint32_t qw)
{
    const uint64_t b = s_gs[0x50], p = s_gs[0x51], r = s_gs[0x52];
    const uint32_t bits = psm_bits((uint32_t)(b >> 56) & 63), x = (uint32_t)(p >> 32) & 2047, w = (uint32_t)r & 4095;
    s_image.base = (uint32_t)(b >> 32) & 0x3FFF; s_image.row = (uint32_t)(p >> 48) & 2047; s_image.col = x * bits / 8 / 32;
    s_image.bytes = w * bits / 8; s_image.rows = (uint32_t)(r >> 32) & 4095; s_image.left = 16 * qw; s_image.have = 0;
}
static void image_data(const uint8_t *d, uint32_t n)
{
    for (; n && s_image.left; ) {
        uint32_t k = s_image.bytes - s_image.have;
        if (k > n) k = n;
        memcpy(s_image.line + s_image.have, d, k);
        s_image.have += k; d += k; n -= k;
        s_image.left -= k < s_image.left ? k : s_image.left;
        if (s_image.have < s_image.bytes) continue;
        for (uint32_t c = 0; c < s_image.bytes; c += 32) {
            uint64_t h = c + 1;
            for (uint32_t i = 0; i < 32 && c + i < s_image.bytes; ++i) MIX(h, s_image.line[c + i]);
            uint64_t *at = cell(s_image.base, s_image.row, s_image.col + c / 32), key = s_image.row * 4096ull + s_image.col + c / 32;
            uint64_t was = *at, now = h;
            MIX(was, key); MIX(now, key);
            s_mem_hash[s_image.base] ^= (*at ? was : 0) ^ now;
            *at = h;
        }
        s_image.have = 0; ++s_image.row;
        if (!--s_image.rows) { s_image.left = 0; }
    }
}

static void event(uint64_t h, uint32_t what)
{
    if (s_evs == EVENTS) { puts("too many events in a picture"); exit(2); }
    Event *const e = &s_ev[s_evs++];
    e->h = h; e->what = what; e->clut = s_clut_hash;
    memcpy(e->reg, s_gs, sizeof e->reg);
}
static void tell(const Event *a, const Event *b)
{
    for (uint32_t r = 0; r < 0x50; ++r) if (a->reg[r] != b->reg[r]) printf("    register %02X: %016llX, %016llX\n", r, (unsigned long long)a->reg[r], (unsigned long long)b->reg[r]);
    if (a->clut != b->clut) puts("    another palette");
    printf("    (PRIM %03X, XYOFFSET %llX, FRAME %llX, SCISSOR %llX, XYZ %llX)\n", (unsigned)a->reg[0], (unsigned long long)a->reg[0x18 + (a->reg[0] >> 9 & 1)], (unsigned long long)a->reg[0x4C + (a->reg[0] >> 9 & 1)], (unsigned long long)a->reg[0x40 + (a->reg[0] >> 9 & 1)], (unsigned long long)a->reg[5]);
}
static int s_screen;                    /* context 1's texture is the sample's own picture so far: another place for each, the same picture */
static uint64_t registers(int ctx, int textured, int blended)
{
    static const uint8_t k_always[] = { 0x18, 0x40, 0x47, 0x4C, 0x4E }, k_texture[] = { 0x06, 0x08, 0x14 };
    uint64_t h = 1;
    MIX(h, s_gs[0x00]);
    const int depth_alone = !(~s_gs[0x4C + ctx] >> 32) || (s_gs[0x47 + ctx] & 0x300F) == 0x2001;      /* (or nothing passes the alpha test, and what fails writes depth) */
    if (!depth_alone) { MIX(h, s_gs[0x45]); MIX(h, s_gs[0x4A + ctx]); }      /* (dithering, the mask bit: not where the colour is masked off, as the depths' clear) */
    for (unsigned i = textured && s_screen && !ctx; i < sizeof k_always; ++i) MIX(h, s_gs[k_always[i] + ctx]);      /* (the offset finds the row in the sample's own picture) */
    if (blended) { MIX(h, s_gs[0x42 + ctx]); MIX(h, s_gs[0x46]); MIX(h, s_gs[0x49]); }
    if (textured) {
        const int screen = s_screen && !ctx;
        for (unsigned i = screen ? 2 : 0; i < sizeof k_texture; ++i) MIX(h, s_gs[k_texture[i] + ctx]);
        MIX(h, s_gs[0x3B]);
        if (!screen) { MIX(h, s_clut_hash); MIX(h, s_mem_hash[s_gs[0x06 + ctx] & 0x3FFF]); }
        const uint64_t mip = s_gs[0x34 + ctx];
        if ((s_gs[0x14 + ctx] >> 2) & 7) {              /* (its smaller levels) */
            MIX(h, mip);
            for (int l = 0; l < 3; ++l) MIX(h, s_mem_hash[mip >> 20 * l & 0x3FFF]);
        }
    }
    return h;
}
static void gs_write(uint32_t reg, uint64_t v)
{
    if (reg >= 128) return;
    s_gs[reg] = v;
    if (reg == 0x06) s_screen = 0;
    if (reg == 0x06 || reg == 0x07) {                   /* TEX0: its palette is loaded now */
        const uint32_t cld = (uint32_t)(v >> 61), cbp = (uint32_t)(v >> 37) & 0x3FFF, psm = (uint32_t)(v >> 20) & 63;
        if (cld && (psm == 0x13 || psm == 0x14 || psm == 0x1B)) {
            const uint64_t t = s_gs[0x1C];
            const uint32_t cou = (uint32_t)(t >> 6) & 63, cov = (uint32_t)(t >> 12) & 1023;
            s_clut_hash = 7;
            for (uint32_t k = 0; k < (psm == 0x13 ? 16u : 1u); ++k) MIX(s_clut_hash, *cell(cbp, cov, cou + k));
        }
    }
    if (reg == 0x05 || reg == 0x04 || reg == 0x0D || reg == 0x0C) {
        const uint64_t prim = s_gs[0];
        uint64_t h = registers((int)(prim >> 9) & 1, (int)(prim >> 4) & 1, (int)(prim >> 6) & 1);
        MIX(h, v);
        if (!(s_screen && (prim & 0x210) == 0x10)) MIX(h, s_gs[1]);      /* (the picture's copy is a decal: no colour of its own) */
        if (prim >> 4 & 1) MIX(h, s_gs[prim >> 8 & 1 ? 3 : 2]);
        event(h, reg);
    }
}
static struct { uint32_t loop, reg, nreg, flg; uint64_t regs; } s_gif;
static void gif_qword(const uint64_t *q)
{
    if (s_gif.flg == 2 && s_gif.loop) { image_data((const uint8_t *)q, 16); --s_gif.loop; return; }
    if (!s_gif.loop) {
        const uint64_t tag = q[0];
        s_gif.loop = tag & 0x7FFF; s_gif.flg = (tag >> 58) & 3; s_gif.nreg = tag >> 60 ? (uint32_t)(tag >> 60) : 16; s_gif.regs = q[1]; s_gif.reg = 0;
        if (tag >> 46 & 1) gs_write(0, tag >> 47 & 0x7FF);
        if (s_gif.flg == 2) image_start(s_gif.loop);
        return;
    }
    if (s_gif.flg == 1) {                               /* REGLIST: two registers a quadword, the last one's other half unused */
        for (uint32_t k = 0; k < 2 && s_gif.loop; ++k) {
            gs_write(s_gif.regs >> 4 * s_gif.reg & 15, q[k]);
            if (++s_gif.reg == s_gif.nreg) { s_gif.reg = 0; --s_gif.loop; }
        }
        return;
    }
    const uint32_t reg = s_gif.regs >> 4 * s_gif.reg & 15;
    if (reg == 0x0E) gs_write((uint32_t)q[1] & 0xFF, q[0]);
    else if (reg == 4 || reg == 5) gs_write(reg, (q[0] & 0xFFFF) | (q[0] >> 32 & 0xFFFF) << 16 | (q[1] & 0xFFFFFFFF) << 32);
    else if (reg == 1) gs_write(1, (q[0] & 255) | (q[0] >> 32 & 255) << 8 | (q[1] & 255) << 16 | (q[1] >> 32 & 255) << 24);
    else gs_write(reg, q[0]);
    if (++s_gif.reg == s_gif.nreg) { s_gif.reg = 0; --s_gif.loop; }
}

/* ---- VIF1 ---- */
static struct { uint32_t cl, wl, code, need, have, addr, num, at; uint32_t data[65536 * 4 + 64]; } s_vif = { .cl = 1, .wl = 1 };
static void unpack(void)
{
    const uint32_t code = s_vif.code, vn = code >> 26 & 3, vl = code >> 24 & 3, num = (code >> 16 & 255) ? (code >> 16 & 255) : 256;
    const uint32_t bytes = (32u >> vl) / 8 * (vn + 1), addr = code & 0x3FF;
    const uint8_t *d = (const uint8_t *)s_vif.data;
    for (uint32_t i = 0; i < num; ++i) {                /* (what is stored, not how it is widened) */
        const uint32_t at = (addr + (s_vif.cl >= s_vif.wl ? i / s_vif.wl * s_vif.cl + i % s_vif.wl : i)) & 1023;
        uint32_t v[4] = { code & 0xFF00C000u, 0, 0, 0 };
        uint8_t *to = (uint8_t *)v;
        for (uint32_t b = 0; b < bytes; ++b) to[b % 16] ^= d[i * bytes + b];
        memcpy(s_vumem[at], v, 16);
        s_vu_stamp[at] = s_vu_now;
    }
}
static void vif_run(void)
{
    const uint32_t code = s_vif.code, cmd = code >> 24 & 0x7F;
    if (cmd >= 0x60) unpack();
    else if (cmd == 0x50 || cmd == 0x51) for (uint32_t i = 0; i < s_vif.need; i += 4) gif_qword((const uint64_t *)(const void *)&s_vif.data[i]);
    else if (cmd == 0x01) { s_vif.cl = code & 255; s_vif.wl = code >> 8 & 255; }
    else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17) {
        uint64_t h = registers(1, (code & 0xFFFF) != 1024 && (code & 0xFFFF) != 1152, 1);      /* (the far mesh and the far land have no texture) */
        MIX(h, code);
        for (uint32_t i = 0; i < 1024; ++i)
            if (s_vu_stamp[i] == s_vu_now) { MIX(h, *(uint64_t *)&s_vumem[i][0]); MIX(h, *(uint64_t *)&s_vumem[i][2]); }
        event(h, 0x100 + (code & 0xFFFF));
    }
}
static void vif_words(const uint32_t *w, uint32_t n)
{
    for (uint32_t i = 0; i < n; ) {
        if (!s_vif.need) {
            const uint32_t code = s_vif.code = w[i++], cmd = code >> 24 & 0x7F, num = code >> 16 & 255;
            s_vif.have = 0;
            if (cmd >= 0x60) s_vif.need = ((32u >> (cmd & 3)) * ((cmd >> 2 & 3) + 1) * (num ? num : 256) + 31) / 32;
            else if (cmd == 0x50 || cmd == 0x51) s_vif.need = 4 * ((code & 0xFFFF) ? code & 0xFFFF : 65536);
            else if (cmd == 0x4A) s_vif.need = 2 * (num ? num : 256);
            else if (cmd == 0x20) s_vif.need = 1;
            else if (cmd == 0x30 || cmd == 0x31) s_vif.need = 4;
            else vif_run();
            continue;
        }
        uint32_t k = s_vif.need - s_vif.have;
        if (k > n - i) k = n - i;
        memcpy(s_vif.data + s_vif.have, w + i, 4 * k);
        s_vif.have += k; i += k;
        if (s_vif.have == s_vif.need) { vif_run(); s_vif.need = 0; }
    }
}

extern int host_side_packet(const void *at), host_place(const void *at);
extern uint32_t g_samples_pictures, g_samples_spoiled[5];
/* What the EE gives the GS itself is read again for every sample (world_direct_again):
 * the same has to come out each time, or a piece leans on what came before it. */
static uint32_t s_pieces, s_piece_errors, s_piece_from, s_piece_things;
static int s_piece;                     /* the sample that is next, 0: none */
static int s_piece_nowhere;             /* (a world that is drawn once: its other samples are not to be seen) */
static void piece(const void *at, uint32_t qwc)
{
    const int s = host_place(at);
    if (s == 8) return;
    if (s == 0) { s_piece_from = s_evs; s_piece = 0; }
    else if (s > 0) { s_piece = s; if (s == 1) s_piece_things = s_evs - s_piece_from; }
    if (s >= 0) s_piece_nowhere = s > 0 && qwc < 8 && !((const uint64_t *)at)[2];
}
static void piece_read(void)
{
    if (!s_piece) return;
    const uint32_t a = s_piece_from, b = a + s_piece_things, n = s_evs - b;
    if (s_piece_nowhere) { s_evs = b; s_piece = 0; return; }
    ++s_pieces;
    uint32_t d = 0;
    while (d < n && d < s_piece_things && s_ev[a + d].h == s_ev[b + d].h) ++d;
    if (n != s_piece_things || d < n) {
        if (s_piece_errors++ < 6) {
            printf("a piece of %u things and %u, sample %d: the first difference at %u\n", s_piece_things, n, s_piece, d);
            if (d < n && d < s_piece_things) tell(&s_ev[a + d], &s_ev[b + d]);
        }
    }
    s_evs = b;
    s_piece = 0;
}
static uint32_t s_side_before;
/* the chains since the last short packet are a pass; the one before it: as many, before that
 * packet. Others there: a new world's first pass, with nothing to compare it with. */
static void passes_chain(const uint64_t *c, int n)
{
    const uint32_t from = s_evs;
    for (int i = 0; i < n; ++i) {
        const uint64_t tag = c[2 * i];
        const u32 id = (u32)(tag >> 28) & 7, qwc = tag & 0xFFFF;
        vif_words((const u32 *)&c[2 * i + 1], 2);
        if (id == 1 || id == 7) { vif_words((const u32 *)&c[2 * i + 2], 4 * qwc); i += (int)qwc; if (id == 7) break; }
        else if (id == 3) {
            const void *const at = (const void *)(uintptr_t)(u32)(tag >> 32);
            const int again = s_piece;
            piece(at, qwc);
            vif_words(at, 4 * qwc);
            if (host_place(at) == 8) s_screen = 1;
            else if (again) piece_read();
        }
        else { printf("a DMA tag of kind %u\n", id); exit(2); }
    }
    if (s_chains == CHAINS) { puts("too many chains in a picture"); exit(2); }
    s_chain[s_chains].at = c; s_chain[s_chains].from = from; s_chain[s_chains].to = s_evs; ++s_chains;
    if (!host_side_packet(c)) return;
    if (s_side_before) {                                /* chains s_side_before .. here: again those before that side packet */
        const uint32_t k = s_chains - 1 - s_side_before;
        uint32_t first = s_side_before > k ? s_side_before - 1 - k : s_side_before;
        for (uint32_t i = 0; i < k; ++i) if (s_chain[first + i].at != s_chain[s_side_before + i].at) { first = s_side_before; break; }
        const uint32_t a = s_chain[first].from, an = s_chain[first + k - 1].to - a, b = s_chain[s_side_before].from, bn = s_chain[s_chains - 2].to - b;
        ++s_passes;
        s_events_checked += bn;
        uint32_t d = 0;
        while (d < an && d < bn && s_ev[a + d].h == s_ev[b + d].h) ++d;
        if (an != bn || d < an) {
            uint32_t count = 0;
            for (uint32_t i = d; i < an && i < bn; ++i) count += s_ev[a + i].h != s_ev[b + i].h;
            if (s_pass_errors++ < 8) printf("a pass of %u and %u: the first difference at %u (%X), %u in all\n", an, bn, d, d < an ? s_ev[a + d].what : 0, count);
            if (s_pass_errors < 4 && d < an && d < bn) tell(&s_ev[a + d], &s_ev[b + d]);
        }
    }
    s_side_before = s_chains;
    ++s_vu_now;
}
static void passes_picture(void) { s_evs = s_chains = s_side_before = 0; ++s_vu_now; }
static void passes_report(int pictures)
{
    printf("%d pictures, %u with passes, %u passes and %u things drawn compared, %u passes differ; %u pieces read again, %u of them differ; once only for a texture %u, a palette %u, the image %u, size %u, a look at the picture %u\n",
           pictures, g_samples_pictures, s_passes, s_events_checked, s_pass_errors, s_pieces, s_piece_errors, g_samples_spoiled[0], g_samples_spoiled[1], g_samples_spoiled[2], g_samples_spoiled[3], g_samples_spoiled[4]);
}

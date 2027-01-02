/*
 * gs/gs_check.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Two guards against the kind of bug that shows as a grey plane or a
 * corrupt picture long after its cause:
 *
 *  - gs_map_check (every build, at start-up): the GS memory map of each
 *    video mode -- targets, Z, staging, palettes, texture slots and the PS1
 *    VRAM image -- in order, without overlap and inside the 4 MB.
 *  - gs_packet_check (test builds): walks each VIF1 stream before it is
 *    sent, through the GIF packets of its DIRECT segments, and reports
 *    register writes the GS would misread: TEX0 with a bad format, width
 *    or block, a scissor outside the frame being drawn, a TEST with the Z
 *    test off (ZTE 0, which the GS does not support). Reported as
 *    "gs check:" lines, which tools/tests/golden_frames.py counts.
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */

/* ---- the memory map ---- */
static void gs_map_check_one(const char *name, const GsMap *m)
{
    const int target = (640 * m->hmax * 2 + 8191) / 8192;   /* pages of a 640-wide CT16 target (Z16 the same) */
    const int stage = stage_w(m) * stage_h(m) * 2 / 8192;
    struct { const char *what; int from, to; } r[] = {
        { "target 0", 0, m->fbp1 }, { "target 1", m->fbp1, m->zbuf }, { "Z buffer", m->zbuf, m->stage_blk / 32 },
        { "staging", m->stage_blk / 32, m->clut_blk / 32 }, { "palettes", m->clut_blk / 32, m->texc0 / 32 },
        { "textures", m->texc0 / 32, m->texc0 / 32 + m->slots * TEXC_SLOT_BLKS / 32 }, { "VRAM image", IMG_PAGE, 512 },
    };
    const int need[] = { target, target, target, stage, 64 * 256 * 2 / 8192, m->slots * TEXC_SLOT_BLKS / 32, 88 };
    for (unsigned i = 0; i < sizeof r / sizeof r[0]; i++) {
        if (r[i].to - r[i].from < need[i] || (i && r[i].from < r[i - 1].to) || r[i].to > 512)
            rt_fatal("gs: %s map: %s at pages %d..%d needs %d pages (after %d, within 512)",
                     name, r[i].what, r[i].from, r[i].to, need[i], i ? r[i - 1].to : 0);
    }
    if (m->samples && (m->samples < m->zbuf + target || m->samples + target > m->stage_blk / 32)) rt_fatal("gs: %s map: the passes' buffer at page %d", name, m->samples);
    if (m->stage_shift && (!m->samples || m->samples + POST_PAGES > m->stage_blk / 32))
        rt_fatal("gs: %s map: no post scratch inside W", name);
    if (m->slots > TEXC_SLOTS_MAX) rt_fatal("gs: %s map: %d texture slots, at most %d", name, m->slots, TEXC_SLOTS_MAX);
}

static void gs_map_check(void)
{
    gs_map_check_one("480-line", &k_map480);
    gs_map_check_one("480-line, smoothed", &k_map480s);
    gs_map_check_one("480-line, smoothed, tiled staging", &k_map480m);
    gs_map_check_one("1080i", &k_map1080);
}

#ifdef AC3_TEST_SCRIPT
/* ---- the packets ---- */
static uint32_t s_chk_reports, s_chk_fbw[2] = { 10, 10 }, s_chk_right[2];
static uint32_t s_chk_fpsm[2] = { 2, 2 }, s_chk_zbuf[2] = { 2, 2 }, s_chk_ztest[2];   /* (FRAME PSM, ZBUF PSM | ZMSK << 8, TEST's Z bits) */

static void chk_report(const char *what, uint64_t reg, uint64_t val)
{
    if (s_chk_reports++ < 32)
        rt_log("gs check: %s (register %02x = %08x%08x)\n", what, (unsigned)reg, (unsigned)(val >> 32), (unsigned)val);
}

/* Frame and Z formats must come from the same group (GS User's Manual
 * 2.5.4): PSMCT32/24/16S with PSMZ32/24/16S, PSMCT16 with PSMZ16. Only
 * while Z is in use (tested other than ALWAYS, or written), and checked
 * when a vertex kicks a draw (between register writes the pair may pass
 * through any state). Context 2: everything draws through it. */
static void chk_zpair(int c, uint64_t reg, uint64_t val)
{
    const unsigned fp = s_chk_fpsm[c], zp = s_chk_zbuf[c] & 0xFF, zmsk = s_chk_zbuf[c] >> 8;
    const unsigned zte = s_chk_ztest[c] & 1, ztst = (s_chk_ztest[c] >> 1) & 3;
    if (!zte || (ztst == 1 && zmsk)) return;
    const int fg = fp == 2 ? 2 : 1, zg = zp == 2 ? 2 : 1;
    if (fg != zg) chk_report("FRAME and ZBUF formats from different groups", reg, val);
}

static void chk_ad(uint64_t reg, uint64_t val)
{
    switch (reg) {
    case 0x06: case 0x07: {   /* TEX0 */
        const unsigned tbp = val & 0x3FFF, tbw = (val >> 14) & 63, psm = (val >> 20) & 63;
        const unsigned tw = (val >> 26) & 15, th = (val >> 30) & 15, cpsm = (val >> 51) & 15;
        const int psm_ok = psm == 0 || psm == 1 || psm == 2 || psm == 0x0A || psm == 0x13 || psm == 0x14 ||
                           psm == 0x1B || psm == 0x24 || psm == 0x2C || psm == 0x30 || psm == 0x31 || psm == 0x32 || psm == 0x3A;
        if (!psm_ok) chk_report("TEX0: unknown pixel format", reg, val);
        else if (tbp >= 16383) chk_report("TEX0: texture base past the GS memory", reg, val);
        else if (!tbw) chk_report("TEX0: buffer width 0", reg, val);
        else if (tw > 10 || th > 10) chk_report("TEX0: texture larger than 1024", reg, val);
        else if ((psm == 0x13 || psm == 0x14 || psm == 0x1B || psm == 0x24 || psm == 0x2C) && cpsm != 0 && cpsm != 2 && cpsm != 0x0A)
            chk_report("TEX0: bad palette format", reg, val);
        break;
    }
    case 0x4C: case 0x4D:     /* FRAME: its width bounds the scissor */
        s_chk_fbw[reg & 1] = (unsigned)(val >> 16) & 63;
        s_chk_fpsm[reg & 1] = (unsigned)(val >> 24) & 63;
        break;
    case 0x4E: case 0x4F:     /* ZBUF */
        s_chk_zbuf[reg & 1] = ((unsigned)(val >> 24) & 15) | (unsigned)((val >> 32) & 1) << 8;
        break;
    case 0x04: case 0x05:     /* XYZF2, XYZ2: a vertex that may kick a draw */
        if (s_chk_right[1] >= s_chk_fbw[1] * 64u) chk_report("SCISSOR: wider than the frame that is drawn in", 0x41, s_chk_right[1]);
        chk_zpair(1, 0x4D, ((uint64_t)s_chk_zbuf[1] << 32) | s_chk_fpsm[1]);
        break;
    case 0x40: case 0x41: {   /* SCISSOR */
        const unsigned x0 = val & 0x7FF, x1 = (val >> 16) & 0x7FF, y0 = (val >> 32) & 0x7FF, y1 = (val >> 48) & 0x7FF;
        if (x0 > x1 || y0 > y1) chk_report("SCISSOR: empty or reversed", reg, val);
        s_chk_right[reg & 1] = x1;
        break;
    }
    case 0x47: case 0x48:     /* TEST */
        if (!((val >> 16) & 1)) chk_report("TEST: Z test off (ZTE 0)", reg, val);
        s_chk_ztest[reg == 0x48] = (unsigned)(val >> 16) & 7;
        break;
    }
}

/* the GIF packets of a DIRECT segment: n qwords */
static void chk_gif(const qword *q, int n)
{
    for (int i = 0; i < n; ) {
        const uint64_t tag = q[i].lo, regs = q[i].hi;
        const unsigned nloop = tag & 0x7FFF, flg = (tag >> 58) & 3, nreg = (tag >> 60) ? (unsigned)(tag >> 60) : 16;
        i++;
        if (flg == 0) {               /* PACKED */
            for (unsigned l = 0; l < nloop && i < n; l++)
                for (unsigned r = 0; r < nreg && i < n; r++, i++)
                    if (((regs >> (4 * r)) & 15) == 0x0E) chk_ad(q[i].hi & 0xFF, q[i].lo);
                    else if (((regs >> (4 * r)) & 15) == 0x04 || ((regs >> (4 * r)) & 15) == 0x05) chk_ad((regs >> (4 * r)) & 15, 0);
        } else if (flg == 1) i += (int)((nloop * nreg + 1) / 2);   /* REGLIST */
        else i += (int)nloop;                                        /* IMAGE */
    }
}

/* The chain (gs_core.c: CNT, REF, END tags) walked as the VIF sees it, in
 * place: each tag's two VIF codes (a qword NOP, NOP, code, code), then its
 * data. VIF codes are read and DIRECT segments checked; UNPACK and MPG data
 * are skipped, across segments too (a REF segment must be all such data). */
static int gs_vif_feed(const uint32_t *w, int nw, uint32_t *skip);
static void gs_packet_check(const qword *pkt, int n)
{
    uint32_t skip = 0;
    for (int i = 0; i < n; ) {
        const uint64_t tag = pkt[i].lo;
        const int qwc = (int)(tag & 0xFFFF), id = (int)((tag >> 28) & 7);
        const uint32_t codes[4] = { 0, 0, (uint32_t)pkt[i].hi, (uint32_t)(pkt[i].hi >> 32) };
        if (id == 3 && codes[3] >> 24 == 0x50) {            /* a DIRECT whose packet is read in place */
            if (skip || codes[2] >> 24 > 0x17 || (int)(codes[3] & 0xFFFF) != qwc) { chk_report("DMA: REF and its DIRECT differ", 0, (uint32_t)tag); return; }
            chk_gif((const qword *)(uintptr_t)(uint32_t)(tag >> 32), qwc);
            i += 1;
            continue;
        }
        if (!gs_vif_feed(codes, 4, &skip)) return;
        if (id == 1) {                                      /* CNT: the data follows the tag */
            if (i + 1 + qwc > n) { chk_report("DMA: CNT past the buffer's end", 0, (uint32_t)tag); return; }
            if (!gs_vif_feed((const uint32_t *)&pkt[i + 1], 4 * qwc, &skip)) return;
            i += 1 + qwc;
        } else if (id == 3) {                               /* REF: data read in place */
            if (skip < 4u * (uint32_t)qwc) { chk_report("DMA: REF data the VIF would read as codes", 0, (uint32_t)tag); return; }
            skip -= 4u * (uint32_t)qwc;
            i += 1;
        } else if (id == 7) { i += 1; if (i != n) chk_report("DMA: END before the buffer's end", 0, (uint32_t)i); break; }
        else { chk_report("DMA: unexpected tag", 0, (uint32_t)tag); return; }
    }
    if (skip) chk_report("VIF: UNPACK or MPG data past the stream's end", 0, skip);
}
/* nw words of the stream (a whole number of qwords), *skip words still to
 * pass over first; 0 after a report */
static int gs_vif_feed(const uint32_t *w, int nw, uint32_t *skip)
{
    int i = 0;
    if (*skip) {
        const uint32_t k = *skip < (uint32_t)nw ? *skip : (uint32_t)nw;
        i = (int)k; *skip -= k;
    }
    while (i < nw) {
        const uint32_t code = w[i++];
        const unsigned cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
        uint32_t data = 0;
        if (cmd >= 0x60) {                                  /* UNPACK: num elements of vn, vl */
            const unsigned vl = cmd & 3, vn = (cmd >> 2) & 3;
            const unsigned bits = (32u >> vl) * (vn + 1) * (num ? num : 256);
            data = (bits + 31) / 32;
        } else if (cmd == 0x50 || cmd == 0x51) {            /* DIRECT: from the next qword */
            i = (i + 3) & ~3;
            const int q = imm ? (int)imm : 65536;
            if (i + 4 * q > nw) { chk_report("VIF: DIRECT past its segment's end", 0, code); return 0; }
            chk_gif((const qword *)&w[i], q);
            i += 4 * q;
        } else if (cmd == 0x4A) {                           /* MPG: 64-bit instructions */
            i = (i + 1) & ~1;
            data = 2 * (num ? num : 256);
        } else if (cmd == 0x20) data = 1;                   /* STMASK */
        else if (cmd == 0x30 || cmd == 0x31) data = 4;      /* STROW, STCOL */
        else if (cmd > 0x17) { chk_report("VIF: unknown code", 0, code); return 0; }
        if (data) {
            const uint32_t here = (uint32_t)(nw - i) < data ? (uint32_t)(nw - i) : data;
            i += (int)here; *skip = data - here;
        }
    }
    return 1;
}
#endif

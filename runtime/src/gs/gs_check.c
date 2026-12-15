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
    const int stage = STAGE_W * STAGE_H * 2 / 8192;
    struct { const char *what; int from, to; } r[] = {
        { "target 0", 0, m->fbp1 }, { "target 1", m->fbp1, m->zbuf }, { "Z buffer", m->zbuf, m->stage_blk / 32 },
        { "staging", m->stage_blk / 32, m->clut_blk / 32 }, { "palettes", m->clut_blk / 32, m->texc0 / 32 },
        { "textures", m->texc0 / 32, m->texc0 / 32 + m->slots * TEXC_SLOT_BLKS / 32 }, { "VRAM image", IMG_PAGE, 512 },
    };
    const int need[] = { target, target, target, stage, CLUT_ROWS * 256 * 2 / 8192, m->slots * TEXC_SLOT_BLKS / 32, 88 };
    for (unsigned i = 0; i < sizeof r / sizeof r[0]; i++) {
        if (r[i].to - r[i].from < need[i] || (i && r[i].from < r[i - 1].to) || r[i].to > 512)
            rt_fatal("gs: %s map: %s at pages %d..%d needs %d pages (after %d, within 512)",
                     name, r[i].what, r[i].from, r[i].to, need[i], i ? r[i - 1].to : 0);
    }
    if (m->slots > TEXC_SLOTS_MAX) rt_fatal("gs: %s map: %d texture slots, at most %d", name, m->slots, TEXC_SLOTS_MAX);
}

static void gs_map_check(void)
{
    gs_map_check_one("480-line", &k_map480);
    gs_map_check_one("720p", &k_map720);
    gs_map_check_one("1080i", &k_map1080);
}

#ifdef AC3_TEST_SCRIPT
/* ---- the packets ---- */
static uint32_t s_chk_reports, s_chk_fbw[2] = { 10, 10 };

static void chk_report(const char *what, uint64_t reg, uint64_t val)
{
    if (s_chk_reports++ < 32)
        rt_log("gs check: %s (register %02x = %08x%08x)\n", what, (unsigned)reg, (unsigned)(val >> 32), (unsigned)val);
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
        break;
    case 0x40: case 0x41: {   /* SCISSOR */
        const unsigned x0 = val & 0x7FF, x1 = (val >> 16) & 0x7FF, y0 = (val >> 32) & 0x7FF, y1 = (val >> 48) & 0x7FF;
        if (x0 > x1 || y0 > y1) chk_report("SCISSOR: empty or reversed", reg, val);
        else if (x1 >= s_chk_fbw[reg & 1] * 64u) chk_report("SCISSOR: wider than the frame", reg, val);
        break;
    }
    case 0x47: case 0x48:     /* TEST */
        if (!((val >> 16) & 1)) chk_report("TEST: Z test off (ZTE 0)", reg, val);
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
        } else if (flg == 1) i += (int)((nloop * nreg + 1) / 2);   /* REGLIST */
        else i += (int)nloop;                                        /* IMAGE */
    }
}

/* the VIF1 stream of n qwords: VIF codes, UNPACK and MPG data skipped,
 * DIRECT segments checked */
static void gs_packet_check(const qword *pkt, int n)
{
    const uint32_t *w = (const uint32_t *)pkt;
    const int nw = n * 4;
    for (int i = 0; i < nw; ) {
        const uint32_t code = w[i++];
        const unsigned cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF, imm = code & 0xFFFF;
        if (cmd >= 0x60) {                                  /* UNPACK: num elements of vn, vl */
            const unsigned vl = cmd & 3, vn = (cmd >> 2) & 3;
            const unsigned bits = (32u >> vl) * (vn + 1) * (num ? num : 256);
            i += (int)((bits + 31) / 32);
        } else if (cmd == 0x50 || cmd == 0x51) {            /* DIRECT: from the next qword */
            i = (i + 3) & ~3;
            const int q = imm ? (int)imm : 65536;
            if (i + 4 * q > nw) { chk_report("VIF: DIRECT past the stream's end", 0, code); return; }
            chk_gif((const qword *)&w[i], q);
            i += 4 * q;
        } else if (cmd == 0x4A) {                           /* MPG: 64-bit instructions */
            i = (i + 1) & ~1;
            i += 2 * (int)(num ? num : 256);
        } else if (cmd == 0x20) i += 1;                     /* STMASK */
        else if (cmd == 0x30 || cmd == 0x31) i += 4;        /* STROW, STCOL */
        else if (cmd > 0x17) { chk_report("VIF: unknown code", 0, code); return; }
    }
}
#endif

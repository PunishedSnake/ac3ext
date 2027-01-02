/* host_gs/chain_cost.c - the whole chain behind the EE, on one clock.
 *
 *   chain_cost CHAIN PROGRAM=PLACE ... [--ee MS] [--no-gs] [--picture N]
 *
 * tools/tests/chain_cost.py builds and runs it. CHAIN is what host_gs/flight.c writes
 * (CHAIN_TO): every DMA tag of some ticks of a flight with its data. This feeds
 * it to a VIF1, runs the real microprograms on a VU1 (an interpreter of their
 * machine code, with the stalls the manual gives), hands what they kick to a
 * GIF and a GS (../harness/gs_cost.c's model), and keeps one clock for all.
 *
 * Times are in EE cycles (294.912 MHz). Modelled: a tag's fetch, one quadword a
 * bus cycle, an UNPACK's quadwords, the VU's four cycles from a result to its
 * use (by field), the divider, a kick that waits for the one before, FLUSH,
 * FLUSHE and DIRECT, a GS that takes its primitives no faster than it draws them.
 * Not modelled: the EE and the DMA controller in each other's way on the bus,
 * memory's pages, the GS's page breaks (given apart) and CLUT loads.
 */
#define main gs_cost_main
#include "../harness/gs_cost.c"
#undef main
#include <stdarg.h>

typedef union { float f[4]; uint32_t u[4]; int32_t i[4]; } Q;
static Q s_mem[1024], s_vf[32], s_acc;
static uint16_t s_vi[16];
static float s_q_now, s_q_next;
static uint64_t s_micro[2048];

/* ---- the parameters ---- */
static double P_BUS = 2.0;          /* cycles a quadword over the bus */
static double P_TAG = 16.0;         /* ... a DMA tag's fetch and the jump to its data */
/* --bands B --samples S: a plan, not the game. The kept world goes out once for each of B bands
 * of the screen, only what reaches the band, and every kick is given to the GS S times, each time
 * with another drawing offset and buffer: EDGE SMOOTHING without transforming anything twice. */
static int s_plan_bands, s_plan_samples = 1;
/* --seen: of what VU1 does for the kept world, how much ends in a pixel that is seen? */
static int s_seen;
static int s_free;                  /* no time passes: 1 a look at what reaches which band, 2 a run that is left out */
enum { RUNS = 20000, TAGS = 200000 };
static double s_run_cycles[RUNS + 1];
static uint8_t s_run_program[RUNS + 1];
static uint8_t s_run_draws[RUNS + 1];       /* 1: it draws, 2: some of it is seen */
static uint32_t s_run_mask[RUNS + 1], s_tag_mask[TAGS], s_tag_last[TAGS];
static int s_nrun, s_last_transform = -1, s_band = -1;
static uint32_t s_tag_first;
static int s_last_pc;                /* the program that runs, or ran last */

/* ---- what is counted ---- */
enum { PROGRAMS = 8 };
typedef struct { char name[24]; int place; double runs, busy, hazard, kick, divide; uint64_t instr; } Program;
static Program s_program[PROGRAMS];
static int s_programs;
typedef struct {
    double wall, dma, vif, vu, gs, vif_wait_vu, vif_wait_gs, vu_idle, ee_wait, kicks, direct_gs, qw, tags, calls;
} Part;
static Part s_sum;

/* ---- one clock ---- */
static double t_dma;                /* the DMA has delivered up to here */
static double t_vif;                /* the VIF has worked up to here */
static double t_vu_end;             /* the program that runs ends */
static double t_path1;              /* the kick under way ends */
static double t_path2;              /* the DIRECT under way ends */
static double t_gs;                 /* the GS has drawn what it was given */
static double s_gs_work;            /* ... and its clocks altogether */

static double max2(double a, double b) { return a > b ? a : b; }

/* a packet of n quadwords begins at `from`; when has the GIF taken it? The GS
 * keeps some primitives: the sender is free before the last is drawn. */
static double gif(int path, const uint8_t *d, size_t qw, double from)
{
    if (s_free) {
        const Cost all = s_all; Cost kind[KINDS]; const double now = s_now;
        memcpy(kind, s_kind, sizeof kind); transfer(path, d, qw * 16); memcpy(s_kind, kind, sizeof kind); s_all = all; s_now = now;
        return from;
    }
    const double before = s_now;
    for (int i = s_band >= 0 ? s_plan_samples : 1; i--;) transfer(path, d, qw * 16);
    if (s_band >= 0) qw = (qw + 5) * (size_t)s_plan_samples;    /* (between them a tag and four registers) */
    const double work = (s_now - before) * 2.0;             /* (147.456 MHz) */
    s_gs_work += work;
    const double start = max2(from, t_gs - 64.0);           /* (its queue) */
    t_gs = max2(t_gs, from) + work;
    return max2(start + (double)qw * 2.0, t_gs - 64.0);
}

/* ---- VU1 ---- */
static uint64_t s_ready[33][4];     /* when a field can be read (32: ACC) */
static uint64_t s_vi_ready[16];
static uint16_t s_vi_old[16];
static uint64_t s_vi_by[16];        /* the instruction that wrote it last, if an integer one */
static uint64_t s_q_at;             /* when the divider is done */
static struct { uint64_t at; uint32_t mac; } s_flags[8];
static unsigned s_nflags;
static uint64_t s_now_vu;           /* cycles since the program's start */
static double s_vu_start;
static uint64_t s_hazard, s_kick_wait, s_div_wait;

static void fail(const char *what, ...)
{
    va_list a; va_start(a, what); vfprintf(stderr, what, a); va_end(a); fputc('\n', stderr); exit(4);
}
static void need(int reg, unsigned mask, uint64_t *until)
{
    if (reg == 0) return;
    for (int k = 0; k < 4; ++k) if (mask >> (3 - k) & 1 && s_ready[reg][k] > *until) *until = s_ready[reg][k];
}
static void q_settle(uint64_t at) { if (s_q_at && at >= s_q_at) { s_q_now = s_q_next; s_q_at = 0; } }

typedef struct { int reg; unsigned mask; Q v; int set; } Write;

static void upper(uint32_t c, Write *w, int *fmac)
{
    const unsigned mask = c >> 21 & 15, op = c & 63, bc = c & 3;
    const int ft = c >> 16 & 31, fs = c >> 11 & 31, fd = c >> 6 & 31;
    const Q S = s_vf[fs], T = s_vf[ft];
    Q r = { { 0, 0, 0, 0 } };
    const unsigned special = (c >> 6 & 31) << 2 | bc;
    float y[4];
    *fmac = 1; w->set = 1; w->mask = mask; w->reg = fd;
    #define EACH for (int k = 0; k < 4; ++k)
    if (op < 0x1C) { EACH y[k] = T.f[bc]; }
    else if (op == 0x1C || (op >= 0x20 && op < 0x28 && !(op & 2))) { EACH y[k] = s_q_now; }
    else EACH y[k] = T.f[k];
    if (op < 0x3C) {
        switch (op < 0x1C ? op >> 2 : op) {
        case 0: EACH r.f[k] = S.f[k] + y[k]; break;
        case 1: EACH r.f[k] = S.f[k] - y[k]; break;
        case 2: EACH r.f[k] = s_acc.f[k] + S.f[k] * y[k]; break;
        case 3: EACH r.f[k] = s_acc.f[k] - S.f[k] * y[k]; break;
        case 4: EACH r.f[k] = S.f[k] > y[k] ? S.f[k] : y[k]; *fmac = 0; break;
        case 5: EACH r.f[k] = S.f[k] < y[k] ? S.f[k] : y[k]; *fmac = 0; break;
        case 6: case 0x1C: EACH r.f[k] = S.f[k] * y[k]; break;
        case 0x20: case 0x28: EACH r.f[k] = S.f[k] + y[k]; break;
        case 0x21: case 0x29: EACH r.f[k] = s_acc.f[k] + S.f[k] * y[k]; break;
        case 0x24: case 0x2C: EACH r.f[k] = S.f[k] - y[k]; break;
        case 0x2A: EACH r.f[k] = S.f[k] * y[k]; break;
        case 0x2B: EACH r.f[k] = S.f[k] > y[k] ? S.f[k] : y[k]; *fmac = 0; break;
        case 0x2D: EACH r.f[k] = s_acc.f[k] - S.f[k] * y[k]; break;
        case 0x2E: r.f[0] = s_acc.f[0] - S.f[1] * T.f[2]; r.f[1] = s_acc.f[1] - S.f[2] * T.f[0]; r.f[2] = s_acc.f[2] - S.f[0] * T.f[1]; break;
        case 0x2F: EACH r.f[k] = S.f[k] < y[k] ? S.f[k] : y[k]; *fmac = 0; break;
        default: fail("upper %08x", c);
        }
        w->v = r;
        return;
    }
    if (special == 0x2F || special == 0x30) { *fmac = 0; w->set = 0; return; }       /* NOP */
    if (special >= 0x10 && special < 0x18) {
        static const float k_scale[4] = { 1, 16, 4096, 32768 };
        *fmac = 0; w->reg = ft;
        if (special < 0x14) EACH r.f[k] = (float)S.i[k] / k_scale[bc];
        else EACH { const float v = S.f[k] * k_scale[bc]; r.i[k] = v >= 2147483520.0f ? 2147483647 : v <= -2147483648.0f ? (-2147483647 - 1) : (int32_t)v; }
        w->v = r;
        return;
    }
    w->reg = 32;
    EACH y[k] = special < 0x10 || (special >= 0x18 && special < 0x1C) ? T.f[bc] : special == 0x1C || (special >= 0x20 && special < 0x28) ? s_q_now : T.f[k];
    switch (special < 0x1C ? special >> 2 : special) {
    case 0: EACH r.f[k] = S.f[k] + y[k]; break;
    case 1: EACH r.f[k] = S.f[k] - y[k]; break;
    case 2: EACH r.f[k] = s_acc.f[k] + S.f[k] * y[k]; break;
    case 3: EACH r.f[k] = s_acc.f[k] - S.f[k] * y[k]; break;
    case 6: case 0x1C: case 0x2A: EACH r.f[k] = S.f[k] * y[k]; break;
    case 0x20: case 0x28: EACH r.f[k] = S.f[k] + y[k]; break;
    case 0x21: case 0x29: EACH r.f[k] = s_acc.f[k] + S.f[k] * y[k]; break;
    case 0x24: case 0x2C: EACH r.f[k] = S.f[k] - y[k]; break;
    case 0x2E: r.f[0] = S.f[1] * T.f[2]; r.f[1] = S.f[2] * T.f[0]; r.f[2] = S.f[0] * T.f[1]; w->mask = 14; break;
    default: fail("upper special %02x (%08x)", special, c);
    }
    w->v = r;
}

/* what an upper operation reads */
static void upper_needs(uint32_t c, uint64_t *until)
{
    const unsigned mask = c >> 21 & 15, op = c & 63, bc = c & 3, special = (c >> 6 & 31) << 2 | bc;
    const int ft = c >> 16 & 31, fs = c >> 11 & 31;
    if (op >= 0x3C) {
        if (special == 0x2F || special == 0x30) return;
        if (special >= 0x10 && special < 0x18) { need(fs, mask, until); return; }
        if (special == 0x2E) { need(fs, 14, until); need(ft, 14, until); return; }
        need(fs, mask, until);
        if (special < 0x10 || (special >= 0x18 && special < 0x1C)) need(ft, 8u >> bc, until);
        else if (special >= 0x28) need(ft, mask, until);
        return;
    }
    if (op == 0x2E) { need(fs, 14, until); need(ft, 14, until); return; }
    need(fs, mask, until);
    if (op < 0x1C) need(ft, 8u >> bc, until);
    else if (op >= 0x28) need(ft, mask, until);
}

/* ---- what only a console shows ----
 * PCSX2 hands a kick to the GS at once and runs a program in one go. On the
 * hardware PATH1 still reads the packet while the program goes on, and VIF1
 * unpacks while it runs. Counted here: words written over before PATH1 has
 * read them, and unpacked over words that the running program reads or writes
 * later. */
static double s_mem_read[1024], s_mem_written[1024], s_mem_sent[1024];      /* until when: a program reads it, writes it; PATH1 reads it */
typedef struct { uint64_t n; int pc, at, far; double by; } Risk;            /* (the first place, and by how many cycles at most) */
static Risk s_risk[3];
static const char *const k_risk[3] = { "written over in a kick", "unpacked over a kick", "unpacked over a running program" };
static void risk(int kind, int at, double by)
{
    Risk *const r = &s_risk[kind];
    if (!r->n++) { r->pc = s_last_pc; r->at = at; }
    if (by > r->by) { r->by = by; r->far = at; }
}
static float s_run_top, s_run_low;  /* the rows a run has drawn on */
static FILE *s_kicks_to;             /* --kicks: every packet kicked, as a count and its quadwords (vu_compare.py) */
static void kick(unsigned at)
{
    /* its quadwords, up to the tag that ends it */
    static uint8_t packet[1024 * 16];
    size_t n = 0;
    for (;;) {
        const Q t = s_mem[(at + n) & 1023];
        uint64_t lo; memcpy(&lo, &t, 8);
        const unsigned loops = lo & 0x7FFF, flag = (unsigned)(lo >> 58) & 3, regs = (unsigned)(lo >> 60) ? (unsigned)(lo >> 60) : 16;
        const size_t body = flag == 0 ? (size_t)loops * regs : flag == 1 ? ((size_t)loops * regs + 1) / 2 : loops;
        if (n + 1 + body > 1024) fail("a kick at %u without an end", at);
        for (size_t k = 0; k <= body; ++k) memcpy(packet + 16 * (n + k), &s_mem[(at + n + k) & 1023], 16);
        n += 1 + body;
        if (lo >> 15 & 1) break;
    }
    if (s_kicks_to && !s_free) { const uint32_t count = (uint32_t)n; fwrite(&count, 4, 1, s_kicks_to); fwrite(packet, 16, n, s_kicks_to); }
    s_top = 1e9f; s_low = -1e9f;
    if (s_free) gif(0, packet, n, 0);
    else {
        const double here = s_vu_start + (double)s_now_vu, from = max2(here, max2(t_path1, t_path2));
        /* (the program waits for the kick before, not for this one) */
        if (t_path1 > here) { const uint64_t wait = (uint64_t)ceil(t_path1 - here); s_kick_wait += wait; s_now_vu += wait; }
        t_path1 = gif(0, packet, n, from);
        for (size_t k = 0; k < n; ++k) s_mem_sent[(at + k) & 1023] = from + (t_path1 - from) * (double)(k + 1) / (double)n;
        ++s_sum.kicks;
    }
    if (s_top < s_run_top) s_run_top = s_top;
    if (s_low > s_run_low) s_run_low = s_low;
}

static uint64_t s_count;            /* instructions so far */
static double s_place[2048];        /* cycles spent at each instruction, its waits included */
static int s_bands[5] = { 0, 2, 3, 4, 8 };
static double s_band_cost[5];      /* the programs' cycles if a run is repeated in each band of the screen it reaches */
static void run(int pc, double start, Program *p)
{
    s_vu_start = start; s_now_vu = 0; s_hazard = s_kick_wait = s_div_wait = 0;
    memset(s_ready, 0, sizeof s_ready); memset(s_vi_ready, 0, sizeof s_vi_ready);
    memset(s_flags, 0, sizeof s_flags); s_nflags = 0;
    if (s_q_at) { s_q_now = s_q_next; s_q_at = 0; }
    const uint64_t first = s_count;
    s_run_top = 1e9f; s_run_low = -1e9f;
    int branch = -1, end = -1;
    for (;;) {
        const uint64_t ins = s_micro[pc & 2047];
        const uint32_t lo = (uint32_t)ins, up = (uint32_t)(ins >> 32);
        if (s_count - first > 4000000) fail("a program at %d does not end", pc);
        ++s_count;
        const uint64_t came = s_now_vu;
        /* ---- what it waits for ---- */
        uint64_t until = s_now_vu;
        upper_needs(up, &until);
        const unsigned lop = lo >> 25, lmask = lo >> 21 & 15;
        const int it = lo >> 16 & 31, is = lo >> 11 & 31, id = lo >> 6 & 31;
        const unsigned lsp = lop == 0x40 && (lo & 0x3C) == 0x3C ? (lo >> 6 & 31) << 2 | (lo & 3) : 0;
        #define VI(r) do { if (s_vi_ready[(r) & 15] > until) until = s_vi_ready[(r) & 15]; } while (0)
        if (!(up >> 31)) switch (lop) {
        case 0x00: VI(is); break;
        case 0x01: VI(it); need(is, lmask, &until); break;
        case 0x04: VI(is); break;
        case 0x05: VI(is); VI(it); break;
        case 0x08: case 0x09: VI(is); break;
        case 0x1A: VI(is); break;
        case 0x24: case 0x2C: case 0x2D: case 0x2E: case 0x2F: VI(is); break;
        case 0x28: case 0x29: VI(is); VI(it); break;
        case 0x40:
            if ((lo & 0x3C) != 0x3C) { VI(is); VI(it); break; }
            if (lsp == 0x30) need(is, lmask, &until);
            else if (lsp == 0x31) need(is, (lmask >> 1 | lmask << 3) & 15, &until);
            else if (lsp == 0x38) { need(is, 8u >> (lo >> 21 & 3), &until); need(it, 8u >> (lo >> 23 & 3), &until); }
            else if (lsp == 0x3C) need(is, 8u >> (lo >> 21 & 3), &until);
            else if (lsp == 0x6C) VI(is);
            break;
        default: break;
        }
        s_hazard += until - s_now_vu;
        s_now_vu = until;
        if (!(up >> 31) && lop == 0x40 && (lsp == 0x38 || lsp == 0x3B) && s_q_at > s_now_vu) { s_div_wait += s_q_at - s_now_vu; s_now_vu = s_q_at; }
        q_settle(s_now_vu);
        /* ---- it runs: both halves read what stood before ---- */
        Write wu = { 0 }, wl = { 0 };
        int fmac = 0, vi_to = -1, target = -1;
        uint16_t vi_v = 0;
        int vi_slow = 0;
        upper(up, &wu, &fmac);
        #define BR(r) (s_vi_by[(r) & 15] == s_count - 1 && s_count - 1 > first ? s_vi_old[(r) & 15] : s_vi[(r) & 15])
        const int imm11 = (int)((lo & 0x7FF) ^ 0x400) - 0x400;
        if (!(up >> 31)) switch (lop) {
        #define TOUCH(way, a) do { if (!s_free) s_mem_##way[(a) & 1023] = s_vu_start + (double)s_now_vu; } while (0)
        #define STORE(a) do { if (!s_free) { const double t = s_vu_start + (double)s_now_vu; TOUCH(written, a); if (s_mem_sent[(a) & 1023] > t) risk(0, (a) & 1023, s_mem_sent[(a) & 1023] - t); } } while (0)
        case 0x00: TOUCH(read, s_vi[is & 15] + imm11); wl.set = 1; wl.reg = it; wl.mask = lmask; wl.v = s_mem[(s_vi[is & 15] + imm11) & 1023]; break;
        case 0x01: { STORE(s_vi[it & 15] + imm11); Q *const m = &s_mem[(s_vi[it & 15] + imm11) & 1023]; for (int k = 0; k < 4; ++k) if (lmask >> (3 - k) & 1) m->u[k] = s_vf[is].u[k]; break; }
        case 0x04: { TOUCH(read, s_vi[is & 15] + imm11); const Q m = s_mem[(s_vi[is & 15] + imm11) & 1023]; vi_to = it & 15; for (int k = 0; k < 4; ++k) if (lmask >> (3 - k) & 1) { vi_v = (uint16_t)m.u[k]; break; } vi_slow = 1; break; }
        case 0x05: { STORE(s_vi[is & 15] + imm11); Q *const m = &s_mem[(s_vi[is & 15] + imm11) & 1023]; for (int k = 0; k < 4; ++k) if (lmask >> (3 - k) & 1) m->u[k] = s_vi[it & 15]; break; }
        case 0x08: vi_to = it & 15; vi_v = (uint16_t)(s_vi[is & 15] + ((lo >> 10 & 0x7800) | (lo & 0x7FF))); break;
        case 0x09: vi_to = it & 15; vi_v = (uint16_t)(s_vi[is & 15] - ((lo >> 10 & 0x7800) | (lo & 0x7FF))); break;
        case 0x1A: {                                        /* FMAND: the flags of four cycles ago */
            uint32_t mac = 0;
            for (unsigned k = 0; k < 8; ++k) { const unsigned j = (s_nflags - 1 - k) & 7; if (k < s_nflags && s_flags[j].at + 4 <= s_now_vu) { mac = s_flags[j].mac; break; } }
            vi_to = it & 15; vi_v = (uint16_t)(mac & s_vi[is & 15]); break; }
        case 0x20: target = pc + 1 + imm11; break;
        case 0x21: target = pc + 1 + imm11; vi_to = it & 15; vi_v = (uint16_t)(pc + 2); break;
        case 0x24: target = s_vi[is & 15]; break;
        case 0x28: if (BR(it) == BR(is)) target = pc + 1 + imm11; break;
        case 0x29: if (BR(it) != BR(is)) target = pc + 1 + imm11; break;
        case 0x2C: if ((int16_t)BR(is) < 0) target = pc + 1 + imm11; break;
        case 0x2D: if ((int16_t)BR(is) > 0) target = pc + 1 + imm11; break;
        case 0x2E: if ((int16_t)BR(is) <= 0) target = pc + 1 + imm11; break;
        case 0x2F: if ((int16_t)BR(is) >= 0) target = pc + 1 + imm11; break;
        case 0x40:
            switch (lo & 63) {
            case 0x30: vi_to = id & 15; vi_v = (uint16_t)(s_vi[is & 15] + s_vi[it & 15]); break;
            case 0x31: vi_to = id & 15; vi_v = (uint16_t)(s_vi[is & 15] - s_vi[it & 15]); break;
            case 0x32: vi_to = it & 15; vi_v = (uint16_t)(s_vi[is & 15] + ((id ^ 16) - 16)); break;
            case 0x34: vi_to = id & 15; vi_v = s_vi[is & 15] & s_vi[it & 15]; break;
            case 0x35: vi_to = id & 15; vi_v = s_vi[is & 15] | s_vi[it & 15]; break;
            default:
                switch (lsp) {
                case 0x30: if (it || is || lmask) { wl.set = 1; wl.reg = it; wl.mask = lmask; wl.v = s_vf[is]; } break;
                case 0x31: wl.set = 1; wl.reg = it; wl.mask = lmask; for (int k = 0; k < 4; ++k) wl.v.u[k] = s_vf[is].u[(k + 1) & 3]; break;
                case 0x38: s_q_next = s_vf[is].f[lo >> 21 & 3] / s_vf[it].f[lo >> 23 & 3]; s_q_at = s_now_vu + 7; break;
                case 0x3B: break;
                case 0x3C: vi_to = it & 15; vi_v = (uint16_t)s_vf[is].u[lo >> 21 & 3]; break;
                case 0x6C: kick(s_vi[is & 15]); break;
                default: fail("lower special %02x (%08x) at %d", lsp, lo, pc);
                }
            }
            break;
        default: fail("lower %02x (%08x) at %d", lop, lo, pc);
        }
        /* ---- results ---- */
        /* (both write one register: the hardware keeps the upper instruction's alone) */
        if (wl.set && wl.reg && !(wu.set && wu.reg == wl.reg)) for (int k = 0; k < 4; ++k) if (wl.mask >> (3 - k) & 1) { s_vf[wl.reg].u[k] = wl.v.u[k]; s_ready[wl.reg][k] = s_now_vu + 4; }
        if (wu.set) {
            if (wu.reg == 32) { for (int k = 0; k < 4; ++k) if (wu.mask >> (3 - k) & 1) s_acc.u[k] = wu.v.u[k]; }   /* (ACC at once) */
            else if (wu.reg) for (int k = 0; k < 4; ++k) if (wu.mask >> (3 - k) & 1) { s_vf[wu.reg].u[k] = wu.v.u[k]; s_ready[wu.reg][k] = s_now_vu + 4; }
            if (fmac) {
                uint32_t mac = 0;
                for (int k = 0; k < 4; ++k) if (wu.mask >> (3 - k) & 1) mac |= (wu.v.f[k] == 0.0f) << (3 - k) | (wu.v.u[k] >> 31) << (7 - k);
                s_flags[s_nflags & 7].at = s_now_vu; s_flags[s_nflags & 7].mac = mac; ++s_nflags;
            }
        }
        if (vi_to > 0) { s_vi_old[vi_to] = s_vi[vi_to]; s_vi[vi_to] = vi_v; s_vi_by[vi_to] = vi_slow ? 0 : s_count; if (vi_slow) s_vi_ready[vi_to] = s_now_vu + 4; }
        ++s_now_vu;
        if (!s_free) s_place[pc & 2047] += (double)(s_now_vu - came);
        if (end == 0) break;
        if (up >> 30 & 1) end = 1;
        if (end > 0) --end;
        ++pc;
        if (branch >= 0) { pc = branch; branch = -1; }
        if (target >= 0) branch = target;
    }
    if (s_free == 2) return;
    if (s_free) {
        uint32_t mask = 0;
        if (s_run_low >= s_run_top) for (int i = 0; i < s_plan_bands; ++i) if (s_run_low >= 480.0f / (float)s_plan_bands * (float)i && s_run_top < 480.0f / (float)s_plan_bands * (float)(i + 1)) mask |= 1u << i;
        if (s_nrun == RUNS) fail("too many runs");
        s_run_cycles[s_nrun] = (double)s_now_vu;
        s_run_program[s_nrun] = (uint8_t)(p - s_program);
        s_run_draws[s_nrun] = s_run_low >= s_run_top;
        s_run_mask[s_nrun++] = mask ? mask : 1;
        return;
    }
    for (int i = 1; i < 5; ++i) {
        const float rows = 480.0f / (float)s_bands[i];
        int bands = 1;                                      /* (a run that draws nothing: once, for want of its bounds) */
        if (s_run_low >= s_run_top) {
            int a = (int)floorf(s_run_top / rows), b = (int)floorf(s_run_low / rows);
            if (a < 0) a = 0;
            if (b > s_bands[i] - 1) b = s_bands[i] - 1;
            bands = b >= a ? b - a + 1 : 1;
        }
        s_band_cost[i] += (double)(s_now_vu - s_kick_wait) * bands;
    }
    s_band_cost[0] += (double)(s_now_vu - s_kick_wait);
    p->runs += 1; p->busy += (double)s_now_vu; p->hazard += (double)s_hazard; p->kick += (double)s_kick_wait; p->divide += (double)s_div_wait; p->instr += s_count - first;
}

/* ---- VIF1 ---- */
static unsigned s_cl = 1, s_wl = 1, s_mode, s_mask;
static uint32_t s_row[4], s_col[4];
static int s_base, s_offset, s_tops, s_dbf;

static const uint8_t *s_p, *s_pend;
static int words_left(size_t n) { return (size_t)(s_pend - s_p) >= 4 * n; }
static uint32_t word(void) { uint32_t v; if (!words_left(1)) fail("the chain ends inside a command"); memcpy(&v, s_p, 4); s_p += 4; return v; }

/* the time at which the byte the VIF reads next has come over the bus: the
 * tags' data come one after another (chain_feed) */
typedef struct { const uint8_t *from; double at; } Feed;
static Feed s_feed[200000];
static int s_nfeed, s_feed_at;
static double arrived(const uint8_t *p)
{
    while (s_feed_at + 1 < s_nfeed && s_feed[s_feed_at + 1].from <= p) ++s_feed_at;
    return s_feed[s_feed_at].at + (double)(p - s_feed[s_feed_at].from) / 16.0 * P_BUS;
}
static void vif_reads(const uint8_t *to) { const double t = arrived(to); if (s_free) return; if (t > t_vif) { s_sum.ee_wait += 0; t_vif = t; } }

static int left_out(void) { return s_free || (s_band >= 0 && !(s_tag_mask[s_tag_first + s_feed_at] >> s_band & 1)); }
static void wait_vu(void) { if (s_free) return;
    if (t_vu_end > t_vif) { s_sum.vif_wait_vu += t_vu_end - t_vif; t_vif = t_vu_end; } }
static void wait_gs(void) { if (s_free) return; const double t = max2(t_path1, t_path2); if (t > t_vif) { s_sum.vif_wait_gs += t - t_vif; t_vif = t; } }

static void unpack(uint32_t c)
{
    const unsigned cmd = c >> 24 & 0x7F, vn = cmd >> 2 & 3, vl = cmd & 3, masked = cmd >> 4 & 1, num = (c >> 16 & 255) ? (c >> 16 & 255) : 256;
    int at = (int)(c & 0x3FF) + (c >> 15 & 1 ? s_tops : 0);
    const int usn = c >> 14 & 1;
    const size_t bits = vl == 3 ? 16 : (size_t)(32 >> vl) * (vn + 1);
    const unsigned read = s_wl <= s_cl ? num : s_cl * (num / s_wl) + (num % s_wl < s_cl ? num % s_wl : s_cl);
    const size_t bytes = (read * bits / 8 + 3) & ~(size_t)3;
    if (!words_left(bytes / 4)) fail("an UNPACK longer than the chain");
    const uint8_t *d = s_p;
    unsigned got = 0, cycle = 0;
    for (unsigned k = 0; k < num; ++k) {
        Q v = { { 0, 0, 0, 0 } };
        if (s_wl <= s_cl || cycle < s_cl) {
            const uint8_t *e = d + got * bits / 8;
            uint32_t w[4] = { 0, 0, 0, 0 };
            if (vl == 3) { uint16_t x; memcpy(&x, e, 2); w[0] = (x & 31) << 3; w[1] = (x >> 5 & 31) << 3; w[2] = (x >> 10 & 31) << 3; w[3] = (x >> 15) << 7; }
            else for (unsigned j = 0; j <= vn; ++j) {
                if (vl == 0) memcpy(&w[j], e + 4 * j, 4);
                else if (vl == 1) { uint16_t x; memcpy(&x, e + 2 * j, 2); w[j] = usn ? x : (uint32_t)(int16_t)x; }
                else w[j] = usn ? e[j] : (uint32_t)(int8_t)e[j];
            }
            if (vn == 0) w[1] = w[2] = w[3] = w[0];
            else if (vn == 1) { w[2] = w[0]; w[3] = w[1]; }
            ++got;
            for (int j = 0; j < 4; ++j) { if (s_mode && vl != 3) { w[j] += s_row[j]; if (s_mode == 2) s_row[j] = w[j]; } v.u[j] = w[j]; }
        }
        Q *const m = &s_mem[at & 1023];
        if (!s_free) {
            const int a = at & 1023;
            if (s_mem_sent[a] > t_vif) risk(1, a, s_mem_sent[a] - t_vif);
            if (max2(s_mem_read[a], s_mem_written[a]) > t_vif) risk(2, a, max2(s_mem_read[a], s_mem_written[a]) - t_vif);
        }
        for (int j = 0; j < 4; ++j) {
            const unsigned how = masked ? s_mask >> (2 * j + 8 * (cycle < 3 ? cycle : 3)) & 3 : 0;
            if (how == 0) m->u[j] = v.u[j]; else if (how == 1) m->u[j] = s_row[j]; else if (how == 2) m->u[j] = s_col[cycle < 3 ? cycle : 3];
        }
        ++at; ++cycle;
        if (s_wl <= s_cl) { if (cycle == s_wl) { at += (int)(s_cl - s_wl); cycle = 0; } }
        else if (cycle == s_wl) cycle = 0;
    }
    s_p += bytes;
    vif_reads(s_p);
    if (left_out()) return;
    t_vif += 2.0; s_sum.vif += 2.0;
    /* a quadword written a bus cycle, if the bus was faster than that */
    const double came = (double)bytes / 16.0 * P_BUS, writes = (double)num * 2.0;
    if (writes > came) { t_vif += writes - came; s_sum.vif += writes - came; }
}

static Program *program_at(int pc)
{
    Program *best = &s_program[0];
    for (int i = 0; i < s_programs; ++i) if (s_program[i].place <= pc && s_program[i].place >= best->place) best = &s_program[i];
    return best;
}

static void start(int pc)
{
    Program *const p = program_at(pc);
    if (s_free) {
        const int again = !strcmp(p->name, "vu1_far.bin") && s_mem[4].u[2] == 1;
        const int me = s_nrun;
        for (int k = s_feed_at; k >= 0 && !s_tag_mask[s_tag_first + k]; --k) s_tag_mask[s_tag_first + k] = s_tag_last[s_tag_first + k] = (uint32_t)me + 1;
        s_tag_last[s_tag_first + s_feed_at] = (uint32_t)me + 1;
        s_tops = s_base + (s_dbf ? 0 : s_offset); s_dbf ^= 1;
        run(pc, t_vif, p);
        if (!again) s_last_transform = me;
        else if (s_last_transform >= 0) s_run_mask[s_last_transform] |= s_run_mask[me];     /* (its vertices) */
        return;
    }
    if (s_band >= 0 && !(s_run_mask[s_nrun++] >> s_band & 1)) {
        s_free = 2;                                         /* (not in this band: what it leaves in VU1, and no time) */
        s_tops = s_base + (s_dbf ? 0 : s_offset); s_dbf ^= 1;
        run(pc, t_vif, p);
        s_free = 0;
        return;
    }
    wait_vu();
    s_last_pc = pc;
    if (t_vif > t_vu_end) s_sum.vu_idle += t_vif - t_vu_end;
    s_tops = s_base + (s_dbf ? 0 : s_offset); s_dbf ^= 1;
    run(pc, t_vif, p);
    t_vu_end = t_vif + (double)s_now_vu;
    s_sum.vu += (double)s_now_vu;
    t_vif += 2.0;
    ++s_sum.calls;
}

static void chain(void)
{
    while (words_left(1)) {
        const uint32_t c = word();
        vif_reads(s_p);
        if (!left_out()) t_vif += 1.0;
        switch (c >> 24 & 0x7F) {
        case 0x00: case 0x06: case 0x07: break;
        case 0x01: s_cl = c & 255; s_wl = c >> 8 & 255; break;
        case 0x02: s_offset = c & 1023; s_dbf = 0; s_tops = s_base; break;
        case 0x03: s_base = c & 1023; break;
        case 0x04: break;
        case 0x05: s_mode = c & 3; break;
        case 0x10: wait_vu(); break;
        case 0x11: case 0x13: wait_vu(); wait_gs(); break;
        case 0x14: start((int)(c & 0xFFFF)); break;
        case 0x20: s_mask = word(); break;
        case 0x30: for (int k = 0; k < 4; ++k) s_row[k] = word(); break;
        case 0x31: for (int k = 0; k < 4; ++k) s_col[k] = word(); break;
        case 0x4A: {
            const unsigned n = (c >> 16 & 255) ? (c >> 16 & 255) : 256; wait_vu();
            for (unsigned k = 0; k < n; ++k) { const uint32_t a = word(), b = word(); s_micro[((c & 0xFFFF) + k) & 2047] = (uint64_t)b << 32 | a; }
            vif_reads(s_p);
            break; }
        case 0x50: case 0x51: {
            const size_t n = (c & 0xFFFF) ? (c & 0xFFFF) : 65536;
            if (!words_left(4 * n)) fail("a DIRECT longer than the chain");
            wait_gs();                                          /* (PATH1 goes first) */
            const double from = t_vif;
            const double ends = gif(1, s_p, n, t_vif);
            if (!s_free) { t_path2 = ends; s_sum.direct_gs += t_path2 - from; }
            s_p += 16 * n;
            vif_reads(s_p);
            if (!s_free && t_path2 > t_vif) { s_sum.vif_wait_gs += t_path2 - t_vif; t_vif = t_path2; }
            break; }
        default:
            if ((c >> 24 & 0x60) != 0x60) fail("VIF command %08x", c);
            unpack(c);
        }
    }
}

/* one chain: its tags' sizes and its words. band: -1 all of it */
static void send(const uint32_t *size, uint32_t tags, const uint8_t *room, uint32_t bytes, uint32_t first_tag)
{
    const double begin = t_vif;
    s_tag_first = first_tag;
    t_dma = begin; s_nfeed = s_feed_at = 0;
    uint32_t at = 0;
    for (uint32_t k = 0; k < tags; ++k) {
        const int out = s_band >= 0 && !(s_tag_mask[first_tag + k] >> s_band & 1);
        if (!out) { t_dma += P_TAG; ++s_sum.tags; s_sum.qw += size[k] / 16.0; }
        s_feed[s_nfeed++] = (Feed){ room + at, t_dma };
        if (!out) t_dma += (double)size[k] / 16.0 * P_BUS;
        at += size[k];
    }
    if (!s_free) s_sum.dma += t_dma - begin;
    s_p = room; s_pend = room + bytes;
    chain();
}
static void settle(void) { t_vif = t_vu_end = t_path1 = t_path2 = t_gs = max2(max2(t_vif, t_vu_end), max2(max2(t_path1, t_path2), t_gs)); }

/* who made the pixels that stay: a depth buffer of 640 x 480, and for each place the runs since the
 * last solid one. (A solid pixel ends what lay there, whether it writes depth or not.) */
enum { LAYERS = 6 };
static uint32_t s_deep[480][640];
static uint16_t s_whose[480][640][LAYERS];
static uint8_t s_layers[480][640];
static double s_seen_sum[4], s_seen_of[PROGRAMS][2];           /* (a program's cycles, and those for something seen) */
static void seen_triangle(const Vtx *v, const uint64_t *z, int x0, int y0, int x1, int y1)
{
    const double ax = v[1].x - v[0].x, ay = v[1].y - v[0].y, bx = v[2].x - v[0].x, by = v[2].y - v[0].y, whole = ax * by - bx * ay;
    if (fabs(whole) < 1e-9) return;
    const int keeps_depth = s_reg[0x4E + (s_prim >> 9 & 1)] >> 32 & 1, blended = s_prim >> 6 & 1;
    const int l = (int)ceilf(fminf(v[0].x, fminf(v[1].x, v[2].x))), r = (int)ceilf(fmaxf(v[0].x, fmaxf(v[1].x, v[2].x)));
    const int t = (int)ceilf(fminf(v[0].y, fminf(v[1].y, v[2].y))), b = (int)ceilf(fmaxf(v[0].y, fmaxf(v[1].y, v[2].y)));
    for (int y = t > y0 ? t : y0; y < b && y < y1 && y < 480; ++y) for (int x = l > x0 ? l : x0; x < r && x < x1 && x < 640; ++x) {
        const double px = x - v[0].x, py = y - v[0].y, j = (px * by - bx * py) / whole, k = (ax * py - px * ay) / whole;
        if (j < 0 || k < 0 || j + k > 1) continue;
        const double at = (double)z[0] + ((double)z[1] - (double)z[0]) * j + ((double)z[2] - (double)z[0]) * k;
        const uint32_t deep = at > 0 ? (uint32_t)at : 0;
        if (deep < s_deep[y][x]) continue;
        if (!keeps_depth) s_deep[y][x] = deep;
        uint16_t *const whose = s_whose[y][x];
        if (!blended) s_layers[y][x] = 0;
        else if (s_layers[y][x] == LAYERS) { memmove(whose, whose + 1, (LAYERS - 1) * sizeof *whose); --s_layers[y][x]; }
        whose[s_layers[y][x]++] = (uint16_t)s_nrun;
    }
}

/* the kept world of a picture, drawn as planned (s_plan_bands) */
typedef struct { uint32_t tags, bytes; uint32_t *size; uint8_t *room; } Kept;
static Kept s_kept[16];
static int s_nkept;
static void planned(void)
{
    const Part sum = s_sum; const double v = t_vif, u = t_vu_end, p1 = t_path1, p2 = t_path2, g = t_gs, work = s_gs_work;
    s_nrun = 0; s_last_transform = -1; s_free = 1;
    if (s_seen) { memset(s_deep, 0, sizeof s_deep); memset(s_layers, 0, sizeof s_layers); s_on_triangle = seen_triangle; }
    uint32_t first = 0;
    for (int i = 0; i < s_nkept; ++i) {
        memset(s_tag_mask + first, 0, s_kept[i].tags * sizeof *s_tag_mask);
        send(s_kept[i].size, s_kept[i].tags, s_kept[i].room, s_kept[i].bytes, first);
        first += s_kept[i].tags;
    }
    s_free = 0; s_sum = sum; t_vif = v; t_vu_end = u; t_path1 = p1; t_path2 = p2; t_gs = g; s_gs_work = work;
    if (s_seen) {
        s_on_triangle = NULL;
        for (int y = 0; y < 480; ++y) for (int x = 0; x < 640; ++x) for (int i = 0; i < s_layers[y][x]; ++i) s_run_draws[s_whose[y][x][i]] |= 2;
        for (int i = 0; i < s_nrun; ++i) { s_seen_of[s_run_program[i]][0] += s_run_cycles[i]; if (s_run_draws[i] & 2) s_seen_of[s_run_program[i]][1] += s_run_cycles[i]; }
        for (int i = 0; i < s_nrun; ++i) { s_seen_sum[0] += s_run_cycles[i]; s_seen_sum[s_run_draws[i] & 2 ? 3 : s_run_draws[i] ? 2 : 1] += s_run_cycles[i]; }
    }
    /* (a tag's data goes where the next run goes; what follows the last run, everywhere) */
    for (uint32_t k = 0; k < first; ++k) {
        uint32_t mask = s_tag_mask[k] ? 0 : ~0u;
        for (uint32_t r = s_tag_mask[k]; r && r <= s_tag_last[k]; ++r) mask |= s_run_mask[r - 1];
        s_tag_mask[k] = mask;
    }
    for (int b = 0; b < s_plan_bands; ++b) {
        s_band = b; s_nrun = 0; s_row0 = 480 * b / s_plan_bands; s_row1 = 480 * (b + 1) / s_plan_bands;
        uint32_t at = 0;
        for (int i = 0; i < s_nkept; ++i) { send(s_kept[i].size, s_kept[i].tags, s_kept[i].room, s_kept[i].bytes, at); at += s_kept[i].tags; settle(); }
    }
    s_band = -1; s_row0 = 0; s_row1 = 1 << 30;
    for (int i = 0; i < s_nkept; ++i) { free(s_kept[i].size); free(s_kept[i].room); }
    s_nkept = 0;
}

int main(int argc, char **argv)
{
    if (argc < 2) return 2;
    s_mem[949].u[0] = 951; s_mem[949].u[1] = 0xF00; s_mem[950].u[0] = 0x8000; s_mem[950].u[1] = 951;      /* (what boot leaves there: gs_samples.c, places_none) */
    FILE *f = fopen(argv[1], "rb");
    if (!f) return 2;
    for (int i = 2; i < argc; ++i) {
        if (!strncmp(argv[i], "--bus=", 6)) { P_BUS = atof(argv[i] + 6); continue; }
        if (!strncmp(argv[i], "--bands=", 8)) { s_plan_bands = atoi(argv[i] + 8); continue; }
        if (!strncmp(argv[i], "--kicks=", 8)) { s_kicks_to = fopen(argv[i] + 8, "wb"); if (!s_kicks_to) return 2; continue; }
        if (!strcmp(argv[i], "--seen")) { s_seen = 1; if (!s_plan_bands) s_plan_bands = 1; continue; }
        if (!strncmp(argv[i], "--samples=", 10)) { s_plan_samples = atoi(argv[i] + 10); continue; }
        char *eq = strrchr(argv[i], '=');
        if (!eq) return 2;
        *eq = 0;
        Program *const p = &s_program[s_programs++];
        FILE *const g = fopen(argv[i], "rb");
        if (!g) return 2;
        const char *base = strrchr(argv[i], '/');
        snprintf(p->name, sizeof p->name, "%s", base ? base + 1 : argv[i]);
        p->place = atoi(eq + 1);
        const size_t n = fread(&s_micro[p->place], 8, (size_t)(2048 - p->place), g);
        fclose(g);
        if (!n) return 2;
    }
    s_vf[0].f[3] = 1.0f;
    /* records: 'T' a tick begins; 'C' a chain: whose it is (host_chain_kind), its tags and bytes, then each tag's bytes, then the words */
    static uint8_t *room; static size_t have;
    uint32_t head[4];
    int ticks = 0, newest = -1;
    while (fread(head, 4, 4, f) == 4) {
        if (head[0] == 'T') { ++ticks; continue; }
        if (head[0] == 'A' || head[0] == 'B' || head[0] == 'P') { printf("moment %d what %d\n", ticks, head[0] == 'P'); continue; }
        if (head[0] != 'C') fail("not a chain's record");
        const uint32_t tags = head[2], bytes = head[3];
        static uint32_t size[200000];
        if (tags > 199999 || fread(size, 4, tags, f) != tags) fail("a chain of %u tags", tags);
        if (bytes > have) { have = bytes + 65536; room = realloc(room, have); }
        if (fread(room, 1, bytes, f) != bytes) fail("a chain cut off");
        const uint64_t tris = s_all.tris, pixels = s_all.pixels;
        const double vu = s_sum.vu, gs = s_gs_work;
        settle();
        const double begin = t_vif;
        if (s_plan_bands) {
            const int buffer = head[1] & 255, fresh = buffer < 5 && (newest < 0 || buffer == (newest + 1) % 5);
            if (fresh) newest = buffer;
            if (head[1] >> 8 & 1 && s_nkept < 16) {             /* (kept: until all of it is here) */
                Kept *const k = &s_kept[s_nkept++];
                k->tags = tags; k->bytes = bytes; k->size = malloc(4 * tags + 4); k->room = malloc(bytes + 16);
                memcpy(k->size, size, 4 * tags); memcpy(k->room, room, bytes);
                continue;
            }
            if (s_nkept) planned();
            if (!fresh && buffer < 5) continue;                 /* (the game's own second pass) */
        }
        send(size, tags, room, bytes, 0);
        settle();
        const double done = t_vif;
        s_sum.wall += done - begin;
        printf("chain %d kind %u ms %.4f tags %u qwords %u vu %.4f gs %.4f triangles %llu pixels %llu\n", ticks, head[1], (done - begin) / 294912.0, tags, bytes / 16,
               (s_sum.vu - vu) / 294912.0, (s_gs_work - gs) / 294912.0, (unsigned long long)(s_all.tris - tris), (unsigned long long)(s_all.pixels - pixels));
    }
    if (!ticks) return 3;
    const double ms = 1.0 / 294912.0 / ticks;
    printf("ticks %d wall %.3f dma %.3f vif %.3f vu %.3f gs %.3f vif_wait_vu %.3f vif_wait_gs %.3f vu_idle %.3f kicks %.0f calls %.0f tags %.0f qwords %.0f\n", ticks,
           s_sum.wall * ms, s_sum.dma * ms, s_sum.vif * ms, s_sum.vu * ms, s_gs_work * ms, s_sum.vif_wait_vu * ms, s_sum.vif_wait_gs * ms, s_sum.vu_idle * ms, s_sum.kicks / ticks, s_sum.calls / ticks, s_sum.tags / ticks, s_sum.qw / ticks);
    for (int i = 0; i < s_programs; ++i) {
        const Program *p = &s_program[i];
        if (p->runs) printf("program %s runs %.1f busy %.6f hazard %.6f kick %.6f divide %.6f instructions %.0f\n", p->name, p->runs / ticks, p->busy * ms, p->hazard * ms, p->kick * ms, p->divide * ms, (double)p->instr / ticks);
    }
    for (int i = 0; i < 3; ++i) printf("risk %s: %llu words, first with %s at %d, at most %.0f cycles (at %d)\n", k_risk[i], (unsigned long long)s_risk[i].n,
                                       s_risk[i].n ? program_at(s_risk[i].pc)->name : "-", s_risk[i].at, s_risk[i].by, s_risk[i].far);
    if (s_seen) for (int i = 0; i < s_programs; ++i) if (s_seen_of[i][0] > 0) printf("seenby %s %.3f of %.3f\n", s_program[i].name, s_seen_of[i][1] * ms, s_seen_of[i][0] * ms);
    if (s_seen) printf("seen all %.3f nothing %.3f hidden %.3f seen %.3f\n", s_seen_sum[0] * ms, s_seen_sum[1] * ms, s_seen_sum[2] * ms, s_seen_sum[3] * ms);
    printf("bands");
    for (int i = 0; i < 5; ++i) printf(" %d %.3f", s_bands[i], s_band_cost[i] * ms);
    printf("\n");
    if (getenv("PLACES")) for (int i = 0; i < 2048; ++i) if (s_place[i] > 0) printf("place %d %.5f\n", i, s_place[i] * ms);
    const double g = 1.0 / 147456.0 / ticks;
    for (int i = 0; i < KINDS; ++i)
        if (s_kind[i].clock)
            printf("gs %s ms %.3f pixels %.0f textured %.0f blended %.0f tris %.0f sprites %.0f cells %.0f setup %.0f\n", k_kind[i], (double)s_kind[i].clock * g, (double)s_kind[i].pixels / ticks,
                   (double)s_kind[i].tex_pixels / ticks, (double)s_kind[i].blend_pixels / ticks, (double)s_kind[i].tris / ticks, (double)s_kind[i].sprites / ticks, (double)s_kind[i].cells * g, (double)s_kind[i].setup * g);
    return 0;
}

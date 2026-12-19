/*
 * gs/gs_debug.c - the debug build's diagnostics (make DEBUG=1; never in a
 * release build: everything here is behind AC3_DEBUG).
 *
 * DEBUG.CFG in the game folder (key=value per line, all optional):
 *   frames=1      the frame log, DBGFRAMES.CSV: one line per shown frame
 *   zdump=1       with each VRAMDUMP.TXT dump: the Z buffer (ZBUF_<n>.BIN)
 *                 and the target being drawn into (WORK_<n>.BIN), both as
 *                 the 3D world ends (before the HUD)
 *   flush=256     frame-log lines held in memory between writes
 *   trace=<field> the draw trace, DBGTRACE.TXT: everything the backend is
 *                 asked to do over the two fields from the first present
 *                 at or past <field> (a frame at 30 fps): each primitive's
 *                 state (target, its pages, texture page or framebuffer
 *                 texture, blending, mask bits), copies, uploads, fills,
 *                 readbacks, Z clears, PRECISION 32-BIT takes and resolves
 *
 * DBGFRAMES.CSV, one line per present (a field shown: the game draws a
 * frame every other one at 30 fps; tools/tests/dbg_report.py adds each
 * present without drawing to the frame before it). Columns: field, fields
 * since the last present, EE cycles since it (in 1/100 ms), then
 * per frame: the zones (1/100 ms: draw, world, terrain, models, gpu-list,
 * g-walk, g-vuf, present), GS packets and qwords sent, texture bytes
 * loaded, missed vertical blanks, native polygons drawn, PRECISION 32-BIT
 * copies, readbacks and their bytes, the memory map
 * (16, 24 for a Z24 buffer, 32 for a 32-bit world) and texture slots.
 * tools/tests/dbg_report.py summarises it (frame-time percentiles).
 *
 * Dumps: a 16-byte header (magic "AC3Z" or "AC3W", width, height, the
 * GS pixel format, bytes per pixel) then the pixels as the GS stores them
 * after a linear readback in that format. tools/tests/dbg_view.py turns
 * them into PNGs (Z as a grey ramp, nearer brighter).
 *
 * Compiled as part of gs_backend.c; not built on its own.
 */
#ifdef AC3_DEBUG
#include "ac3/zone.h"
#include <stdarg.h>

static const void *gs_read_raw_b(uint64_t bitbltbuf, int ax, int ly, int tw, int th, int bpp);   /* gs_display.c */
uint32_t psx_field_count(void);
FILE *storage_open_mode(const char *name, const char *mode);

static struct { int loaded, frames, zdump, flush, trace; } s_dbg;

static void dbg_cfg(void)
{
    if (s_dbg.loaded) return;
    s_dbg.loaded = 1;
    s_dbg.flush = 256;
    FILE *f = storage_open_mode("DEBUG.CFG", "r");
    if (!f) return;
    char line[96];
    while (fgets(line, sizeof line, f)) {
        int v;
        if (sscanf(line, "frames=%d", &v) == 1) s_dbg.frames = v;
        else if (sscanf(line, "zdump=%d", &v) == 1) s_dbg.zdump = v;
        else if (sscanf(line, "trace=%d", &v) == 1) s_dbg.trace = v;
        else if (sscanf(line, "audit=%d", &v) == 1) { extern int g_dbg_audit_field; g_dbg_audit_field = v; }   /* (game/logic/frame.c) */
        else if (sscanf(line, "audit_frames=%d", &v) == 1) { extern int g_dbg_audit_frames; g_dbg_audit_frames = v; }
        else if (sscanf(line, "flush=%d", &v) == 1) s_dbg.flush = v < 16 ? 16 : v > 1024 ? 1024 : v;
    }
    fclose(f);
    rt_log("debug: frames %d, zdump %d, flush %d, trace %d\n", s_dbg.frames, s_dbg.zdump, s_dbg.flush, s_dbg.trace);
}

/* ---- the draw trace ---- */
static char s_tr_buf[384 * 1024];   /* (a debug build is near the 32 MB: 14 fields take ~150 KB) */
static int s_tr_len, s_tr_done, s_tr_end, s_tr_lines;

/* (the walk's own lines: gpu.c, gpu_hooks.c, as the trace draws) */
int dbg_walk_tracing(void) { return g_dbg_tracing; }
void dbg_walk_trace(const char *fmt, ...)
{
    if (!g_dbg_tracing || s_tr_len > (int)sizeof s_tr_buf - 256) return;
    s_tr_lines++;
    va_list ap;
    va_start(ap, fmt);
    s_tr_len += vsnprintf(s_tr_buf + s_tr_len, sizeof s_tr_buf - (size_t)s_tr_len, fmt, ap);
    va_end(ap);
    if (s_tr_len < (int)sizeof s_tr_buf - 1 && s_tr_buf[s_tr_len - 1] != '\n') s_tr_buf[s_tr_len++] = '\n';
}
static void dbg_trace(const char *fmt, ...)
{
    if (s_tr_len > (int)sizeof s_tr_buf - 256) return;
    s_tr_lines++;
    va_list ap;
    va_start(ap, fmt);
    s_tr_len += vsnprintf(s_tr_buf + s_tr_len, sizeof s_tr_buf - (size_t)s_tr_len, fmt, ap);
    va_end(ap);
    if (s_tr_len < (int)sizeof s_tr_buf - 1 && s_tr_buf[s_tr_len - 1] != '\n') s_tr_buf[s_tr_len++] = '\n';
}

/* at each present: the trace starts, or ends and is written */
static int getenv_trace_span(void) { return 14; }   /* (fields the trace covers: several frames, the dump among them) */
static void dbg_trace_present(void)
{
    if (!s_dbg.trace || s_tr_done) return;
    const uint32_t field = psx_field_count();
    if (!g_dbg_tracing) {
        if (field < (uint32_t)s_dbg.trace) return;
        g_dbg_tracing = 1;
        s_tr_end = (int)field + (getenv_trace_span() > 0 ? getenv_trace_span() : 2);
        dbg_trace("# present at field %u: the trace starts (map %d, owner %d)", (unsigned)field, s_map.w32 ? 32 : s_map.z24 ? 24 : 16, s_w_owner);
        return;
    }
    dbg_trace("# present at field %u", (unsigned)field);
    if ((int)field < s_tr_end) return;
    g_dbg_tracing = 0;
    s_tr_done = 1;
    FILE *f = storage_open_mode("DBGTRACE.TXT", "w");
    if (f) { fwrite(s_tr_buf, 1, (size_t)s_tr_len, f); fclose(f); }
    rt_log("debug: trace written, %d lines\n", s_tr_lines);
}

/* ---- the frame log ---- */
static char s_dbg_buf[64 * 1024];
static int s_dbg_len, s_dbg_lines, s_dbg_started;

static void dbg_flush(void)
{
    if (!s_dbg_len) return;
    FILE *f = storage_open_mode("DBGFRAMES.CSV", s_dbg_started ? "a" : "w");
    if (f) { fwrite(s_dbg_buf, 1, (size_t)s_dbg_len, f); fclose(f); }
    s_dbg_started = 1;
    s_dbg_len = s_dbg_lines = 0;
}

static inline uint32_t dbg_cs(uint64_t cycles) { return (uint32_t)(cycles * 100 / 294912); }   /* EE cycles -> 1/100 ms */

static void dbg_present(int hr)
{
    (void)hr;
    dbg_cfg();
    dbg_trace_present();
    if (!s_dbg.frames) return;
    static const int k_z[] = { Z_DRAW, Z_WORLD, Z_TERRAIN, Z_MODELS, Z_GPU_LIST, Z_G_WALK, Z_G_VUF, Z_PRESENT };
    static uint64_t last_z[8];
    static uint32_t last_field, last_count, last_packets, last_qw, last_tex, last_missed, last_native, last_wb, last_rd, last_rdb;
    uint32_t count;
    __asm__ volatile("mfc0 %0, $9" : "=r"(count));
    const uint32_t field = psx_field_count();
    if (!s_dbg_started && !s_dbg_len)
        s_dbg_len = snprintf(s_dbg_buf, sizeof s_dbg_buf,
                             "field,fields,frame_cs,draw_cs,world_cs,terrain_cs,models_cs,gpulist_cs,gwalk_cs,gvuf_cs,present_cs,"
                             "packets,qwords,tex_bytes,missed_vblanks,native_drawn,w_blits,reads,read_bytes,map,slots\n");
    int n = snprintf(s_dbg_buf + s_dbg_len, sizeof s_dbg_buf - (size_t)s_dbg_len, "%u,%u,%u",
                     (unsigned)field, (unsigned)(field - last_field), (unsigned)dbg_cs(count - last_count));
    for (unsigned i = 0; i < sizeof k_z / sizeof k_z[0]; i++) {
        const uint64_t z = g_zone_cycles[k_z[i]];
        n += snprintf(s_dbg_buf + s_dbg_len + n, sizeof s_dbg_buf - (size_t)(s_dbg_len + n), ",%u",
                      (unsigned)dbg_cs(z >= last_z[i] ? z - last_z[i] : z));   /* (pcprof.c clears them every 600 fields) */
        last_z[i] = z;
    }
#define DBG_D(cur, last) (unsigned)((cur) >= (last) ? (cur) - (last) : (cur))   /* (the stats are cleared now and then) */
    n += snprintf(s_dbg_buf + s_dbg_len + n, sizeof s_dbg_buf - (size_t)(s_dbg_len + n), ",%u,%u,%u,%u,%u,%u,%u,%u,%d,%d\n",
                  DBG_D(hw_stats.packets, last_packets), DBG_D(hw_stats.send_qwords, last_qw),
                  DBG_D(hw_stats.tex_bytes, last_tex), DBG_D(hw_stats.missed_vblanks, last_missed),
                  DBG_D(hw_stats.native_drawn, last_native), DBG_D(hw_stats.w_blits, last_wb),
                  DBG_D(hw_stats.reads, last_rd), DBG_D(hw_stats.read_bytes, last_rdb), s_map.w32 ? 32 : s_map.z24 ? 24 : 16, s_map.slots);
#undef DBG_D
    s_dbg_len += n;
    last_field = field; last_count = count;
    last_packets = hw_stats.packets; last_qw = hw_stats.send_qwords; last_tex = hw_stats.tex_bytes;
    last_missed = hw_stats.missed_vblanks; last_native = hw_stats.native_drawn;
    last_wb = hw_stats.w_blits; last_rd = hw_stats.reads; last_rdb = hw_stats.read_bytes;
    if (++s_dbg_lines >= s_dbg.flush || s_dbg_len > (int)sizeof s_dbg_buf - 512) dbg_flush();
}

/* ---- buffer dumps ---- */
/* w x h pixels of the buffer at page fbp (width fbw x 64) in GS format psm
 * (bpp bytes) into <name>, read back in bands */
static void dbg_dump_buffer(const char *name, const char magic[4], int fbp, int fbw, int psm, int bpp, int w, int h)
{
    FILE *f = storage_open_mode(name, "wb");
    if (!f) return;
    const uint16_t hdr[8] = { (uint16_t)(magic[0] | magic[1] << 8), (uint16_t)(magic[2] | magic[3] << 8),
                              (uint16_t)w, (uint16_t)h, (uint16_t)psm, (uint16_t)bpp, 0, 0 };
    fwrite(hdr, 2, 8, f);
    const int band_w = 160, band_h = bpp == 4 ? 64 : 128;   /* (within the readback buffer) */
    static uint8_t row[640 * 4 * 128];
    for (int y = 0; y < h; y += band_h) {
        const int bh = h - y < band_h ? h - y : band_h;
        for (int x = 0; x < w; x += band_w) {
            const int bw = w - x < band_w ? w - x : band_w;
            const uint8_t *src = gs_read_raw_b(GS_SET_BITBLTBUF(fbp * 32, fbw, psm, 0, 0, 0), x, y, bw, bh, bpp);
            for (int j = 0; j < bh; j++) memcpy(&row[(j * 640 + x) * bpp], src + (size_t)j * bw * bpp, (size_t)bw * bpp);
        }
        for (int j = 0; j < bh; j++) fwrite(&row[j * 640 * bpp], 1, (size_t)w * bpp, f);
    }
    fclose(f);
}

/* with each VRAMDUMP.TXT dump (gs_vram.c, gsb_debug_dump_vram): the log
 * written out */
static void dbg_dump(unsigned n)
{
    (void)n;
    dbg_cfg();
    if (s_dbg.frames) dbg_flush();
}

/* the 3D world is finished (gs_post.c), the HUD not drawn yet: Z holds the
 * frame's depths (each list walk clears it). The first world end at or past
 * each VRAMDUMP.TXT field, on an even game frame as the picture's dump
 * (gpu.c), so both come from one frame. */
static void dbg_zdump(unsigned n);
static void dbg_world_end(void)
{
    dbg_cfg();
    if (!s_dbg.zdump) return;
    static int loaded, n, next;
    static unsigned at[16], waited;
    if (!loaded) {
        loaded = 1;
        FILE *f = storage_open_mode("VRAMDUMP.TXT", "r");
        if (f) { unsigned v; while (n < 16 && fscanf(f, "%u", &v) == 1) at[n++] = v; fclose(f); }
    }
    extern int debug_dump_ready(void) __attribute__((weak));
    if (next < n && psx_field_count() >= at[next] && (!debug_dump_ready || debug_dump_ready() || ++waited > 4)) {
        waited = 0;
        dbg_zdump(at[next++]);
    }
}

static void dbg_zdump(unsigned n)
{
    if (s_hr_off) return;
    int t = s_hr[0].valid ? 0 : s_hr[1].valid ? 1 : -1;
    if (t < 0) return;
    const int w = sxp(s_hr[t].w), h = syp(s_hr[t].h);
    char name[32];
    /* Z: read in its own format (the GS reads Z formats back linear too);
     * Z24 as PSMZ32, the same layout in whole words (24-bit formats travel
     * packed, three bytes a pixel) */
    const int zp = zpsm();
    const int zfmt = zp == 1 ? 0x30 : zp == 0x0A ? 0x3A : 0x32, zbpp = zp == 1 ? 4 : 2;
    snprintf(name, sizeof name, "ZBUF_%u.BIN", n);
    dbg_dump_buffer(name, "AC3Z", ZBUF_FBP, target_fbw(), zfmt, zbpp, w, h);
    /* the world as it ends, before the HUD: the target being drawn into, in
     * its own format (W 32-bit; 16-bit ones as the GS stores them), so that
     * modes compare frame for frame */
    const int wt = s_hr_draw >= 0 ? s_hr_draw : s_hr_cur;
    if (wt >= 0 && s_hr[wt].valid) {
        const int fbp = s_hr[wt].fbp, psm = psm_at(fbp), wbpp = psm == GS_PSM_32 ? 4 : 2;
        snprintf(name, sizeof name, "WORK_%u.BIN", n);
        dbg_dump_buffer(name, "AC3W", fbp, target_fbw(), psm, wbpp, sxp(s_hr[wt].w), syp(s_hr[wt].h));
    }
    state_forget();
}
#else
static inline void dbg_dump(unsigned n) { (void)n; }
#endif

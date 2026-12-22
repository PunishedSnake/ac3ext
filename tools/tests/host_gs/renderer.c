/*
 * host_gs/renderer.c - the GS backend compiled for the host, driven as the
 * list walk drives it (run.py).
 */
#include "runtime/src/gs_backend.c"

extern uint16_t g_dump[512][1024];          /* the PS1's VRAM as it should be */
void host_maps(void);
void vif_band(void);
static RasterState s_rs;
static void present(uint32_t start);
#include "near_region.c"                    /* (gpu_hooks.c's waiting tiles) */
#include "texmodel.c"

static void present(uint32_t start)
{
    s_vsyncs = s_due + 1;                    /* (no field to wait for) */
    gsb_present(start, 0x01, 0);
}

void host_init(void)
{
    g_far_mmi_tags = 0;
    host_maps();
    gsb_init();
    g_gs_hires = 1; g_gs_z24 = 1; g_gs_mipmaps = 1; g_gs_imgcache = 0; g_gs_filter = 1; g_gs_dither = 1;
    present(0); present(256 << 10); present(0);
    vs_put(320, 0, 704, 512, &g_dump[0][320], 1024);
    for (int t = 0; t < 128; t++) s_tile_ver[t]++;
    s_rs = (RasterState){ .clip_x1 = 319, .clip_y1 = 239 };
}

/* what a profile counts */
static __attribute__((noinline)) void far_measured(const FarVuFrame *f, const FarVuTile *t, int n) { gsb_vu_far(&s_rs, f, t, n); __asm__(""); }
static __attribute__((noinline)) void flush_measured(NearList *nl, int e) { near_flush(nl, e); __asm__(""); }

void host_far(const FarVuFrame *f, const FarVuTile *t, int n, int measure)
{
    if (!n) return;
    gsb_z_frame();
    gsb_set_world_z(1);
    gsb_set_entry(4093);
    if (measure) far_measured(f, t, n);
    else gsb_vu_far(&s_rs, f, t, n);
    gsb_flush();
    vif_band();
}

/* the walk past the near tiles' entries: at each palette band's the tiles
 * waiting, the band's palettes copied in and four blinking colours */
int g_band_slot[20], g_nband;
void host_frame(int measure)
{
    NearList *nl = s_nears[0].lists >= s_nears[1].lists ? &s_nears[0] : &s_nears[1];
    static uint32_t frame;
    ++frame;
    gsb_z_frame();
    gsb_set_world_z(1);
    nl->next = 0;
    for (int b = 0; b <= g_nband; b++) {
        const int entry = b < g_nband ? g_band_slot[b] : 0;
        gsb_set_entry(entry);
        if (measure) flush_measured(nl, entry);
        else near_flush(nl, entry);
        gsb_flush();
        vif_band();
        if (b == 16) continue;
        t_copy(320 + 16 * (b & 3), 384 + 64 * (b >> 2 & 1), 320, 256, 16, 64);
        for (int k = 0; k < 4; k++) {
            const uint16_t colour = (uint16_t)(frame * 37 + (uint32_t)k);
            t_store(330, 256 + k, 1, 1, &colour);
        }
    }
    gsb_flush();
    gsb_set_world_z(0);
    present(0);
}

void host_stats(const char *w)
{
    extern unsigned long long sent_qw;
    printf("%s: table calls %u (%u tiles); groups %u tiles %u quads %u vertices %u; local joins %u; mats sent %u saved %u; mip asks %u missing %u builds %u/%u/%u pairs %u; packet qw %llu ref %u\n", w, hw_stats.table_calls, hw_stats.table_tiles,
           hw_stats.far_groups, hw_stats.far_tiles, hw_stats.far_quads, hw_stats.far_vertices, hw_stats.local_joins, hw_stats.material_sent, hw_stats.material_saved,
           hw_stats.mip_asks, hw_stats.mip_missing, hw_stats.mip_builds[0], hw_stats.mip_builds[1], hw_stats.mip_builds[2], hw_stats.mip_pairs, sent_qw, hw_stats.ref_qwords);
    memset(&hw_stats, 0, sizeof hw_stats); sent_qw = 0;
}

/* host_gs/flight_renderer.c - the GS backend for flight.c */
#define display_present display_present_waiting      /* (ours is below) */
#define gsb_acquire_picture acquire_picture_waiting
extern int g_far_mmi_tags __attribute__((weak));
#include "runtime/src/gs_backend.c"
#undef display_present
#undef gsb_acquire_picture
#ifndef GROUND_ARENA
#define GROUND_ARENA 4u                         /* (an older tree: nothing asks for it) */
#endif
void (*g_on_moment)(int);                   /* 'A', 'B': the lists of a picture begin, in the first arena or the second, 'P': it is time to show one (chain_cost.py) */
void gsb_acquire_picture(uint32_t bit) { if (g_on_moment) g_on_moment(bit == 1 ? 'A' : bit == 2 ? 'B' : bit == GROUND_ARENA ? 'C' : 'D'); acquire_picture_waiting(bit); }

int host_gs_start(void)
{
    if (&g_far_mmi_tags) g_far_mmi_tags = 0;            /* (until 1 January 2027: its C) */
    return gsb_init();
}
void display_present(uint32_t start, uint32_t mode, int off)
{
    if (g_on_moment) g_on_moment('P');
    s_vsyncs = s_due + 1;                    /* (no field to wait for) */
    gsb_present(start, mode, off);
}
int host_side_packet(const void *at) { return (const char *)at >= (const char *)s_average && (const char *)at < (const char *)s_average + sizeof s_average; }
/* the sample whose place lies there, 8: a sample's picture as a texture, or -1 */
int host_place(const void *at)
{
    for (int k = 0; k < 2; ++k) for (int v = 0; v < VIEWS; ++v) for (int s = 0; s < 4; ++s) {
        if (at == (const void *)&s_places[k][v][1 + s_world.place * s]) return s;
        if (at == (const void *)&s_places[k][v][SCREENS + SCREEN_QW * s]) return 8;
    }
    return -1;
}
/* of a chain that is sent: the packet buffer it lies in, or 255 (a pass's short packet); + 256: a part of the kept world */
int host_chain_kind(const void *at)
{
    for (int i = 0; i < PKTS; ++i) if (at == (const void *)s_pkt_memory[i]) return i | (s_world.state > 0) << 8;
    return 255;
}
int host_chain_arenas(void) { return (int)(s_ref_pending | (s_world.state > 0 ? s_world.arenas : 0)); }   /* (of the chain being sent: gsb_flush) */
void host_vram(const uint16_t *vram)
{
    vs_put(320, 0, 704, 512, vram + 320, 1024);
    for (int t = 0; t < 128; t++) s_tile_ver[t]++;
}

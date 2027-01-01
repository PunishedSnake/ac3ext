/* host_gs/flight_renderer.c - the GS backend for flight.c */
#define display_present display_present_waiting      /* (ours is below) */
extern int g_far_mmi_tags __attribute__((weak));
#include "runtime/src/gs_backend.c"
#undef display_present

int host_gs_start(void)
{
    if (&g_far_mmi_tags) g_far_mmi_tags = 0;            /* (until 1 January 2027: its C) */
    return gsb_init();
}
void display_present(uint32_t start, uint32_t mode, int off)
{
    s_vsyncs = s_due + 1;                    /* (no field to wait for) */
    gsb_present(start, mode, off);
}
int host_side_packet(const void *at) { return (const char *)at >= (const char *)s_side && (const char *)at < (const char *)s_side + sizeof s_side; }
/* of a chain that is sent: the packet buffer it lies in, or 255 (a pass's short packet); + 256: a part of the kept world */
int host_chain_kind(const void *at)
{
    for (int i = 0; i < PKTS; ++i) if (at == (const void *)s_pkt_memory[i]) return i | (s_world.state > 0) << 8;
    return 255;
}
void host_vram(const uint16_t *vram)
{
    vs_put(320, 0, 704, 512, vram + 320, 1024);
    for (int t = 0; t < 128; t++) s_tile_ver[t]++;
}

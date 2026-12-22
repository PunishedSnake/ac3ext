/* host_gs/flight_renderer.c - the GS backend for flight.c */
#include "runtime/src/gs_backend.c"

int host_gs_start(void)
{
    g_far_mmi_tags = 0;                      /* (its C) */
    return gsb_init();
}
int display_paces(void) { return 1; }
void display_present(uint32_t start, uint32_t mode, int off)
{
    s_vsyncs = s_due + 1;                    /* (no field to wait for) */
    gsb_present(start, mode, off);
}
void host_vram(const uint16_t *vram)
{
    vs_put(320, 0, 704, 512, vram + 320, 1024);
    for (int t = 0; t < 128; t++) s_tile_ver[t]++;
}

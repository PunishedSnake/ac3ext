/*
 * gs/gs_fade.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Depth fades: explicit (far terrain), the terrain cut, per-vertex bands.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* ---- fades ----
 * Explicit (far terrain from the GPU front end) or by depth for the game's
 * own terrain tiles (the GTE keeps each terrain vertex's SZ): a tile whose
 * centre just crossed the cut has its nearest corner about FADE_REACH in
 * front of it, so polygons are gone from there on and fully drawn
 * FADE_LENGTH nearer, and tiles appear gradually instead of as squares. */
#define FADE_REACH  1500
#define FADE_VERTEX 255     /* fade marker: per-vertex alpha instead of FIX */
#define FADE_LENGTH 6000
__attribute__((weak)) int gte_poly_notes_given(int notes, const uint8_t *frac, const uint16_t *own, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z)
{
    (void)notes; (void)frac; (void)own; (void)xy; (void)fx; (void)fy;
    for (int i = 0; i < n; i++) z[i] = -1;
    *zmax = -1;
    return 0;
}
__attribute__((weak)) int gte_poly_notes(uint32_t cmd_addr, const uint32_t *xy, int n, int *fx, int *fy, int *zmax, int *z)
{
    (void)cmd_addr; (void)xy; (void)fx; (void)fy;
    for (int i = 0; i < n; i++) z[i] = -1;
    *zmax = -1;
    return 0;
}
static int s_fade, s_tfade_end;
void gsb_set_fade(int alpha) { s_fade = alpha; }
static int s_band[3][2];
int gsb_terrain_band_start(void) { return s_band[1][1] > s_band[1][0] ? s_band[1][0] : 0; }
void gsb_set_fade_band(int band, int start, int end)
{
    if (band > 0 && band < 3) { s_band[band][0] = start; s_band[band][1] = end; }
}
void gsb_set_terrain_fade(int cut)
{
    s_tfade_end = cut ? cut - FADE_REACH : 0;
    gsb_set_fade_band(1, cut ? s_tfade_end - FADE_LENGTH : 0, s_tfade_end);
}

/* 0 = opaque, -1 = invisible, else alpha 1..127, for a terrain polygon whose
 * farthest vertex has depth zmax */
static int terrain_fade_z(int zmax)
{
    if (zmax <= s_tfade_end - FADE_LENGTH) return 0;
    if (zmax >= s_tfade_end) return -1;
    int a = (s_tfade_end - zmax) * 128 / FADE_LENGTH;
    return a < 1 ? 1 : a > 127 ? 0 : a;
}


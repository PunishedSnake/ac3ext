/*
 * gs/gs_fade.c - part of the GS backend (runtime/src/gs_backend.c).
 *
 * Depth fades: explicit (far terrain), the terrain cut, per-vertex bands.
 *
 * Compiled as part of gs_backend.c (one translation unit: the parts share
 * the backend's private state); not built on its own.
 */
/* ---- fades ----
 * The game's own terrain ends at a cut: a tile whose centre just crossed it
 * has its nearest corner about FADE_REACH in front of it, so polygons are
 * gone from there on and fully drawn FADE_LENGTH nearer, and tiles appear
 * gradually instead of as squares. */
#define FADE_REACH  1500
#define FADE_VERTEX 255     /* fade marker: per-vertex alpha instead of FIX */
#define FADE_LENGTH 6000
static int s_band[2];                   /* where NativePoly.band 1 fades: from, to (depth) */
int gsb_terrain_band_start(void) { return s_band[1] > s_band[0] ? s_band[0] : 0; }
void gsb_set_terrain_fade(int cut)
{
    s_band[1] = cut ? cut - FADE_REACH : 0;
    s_band[0] = cut ? s_band[1] - FADE_LENGTH : 0;
}


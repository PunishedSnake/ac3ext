#ifndef AC3_GS_DEPTH_H
#define AC3_GS_DEPTH_H
#include "gs_backend.h"
#include "ac3/layers.h"
/* ---- depth: what goes into the Z buffer for a view depth SZ (the GTE's
 * unit; models are scaled into it, the far land too) ----
 *     Z = min(Z_A + Z_B / SZ, Z_C / SZ), at most 65535
 * 1/SZ is the one depth quantity that is linear across the screen, so the
 * GS's straight interpolation of Z over a polygon is exact: with SZ itself a
 * polygon's middle sat off its true depth (a wing 70 to 130 away by 9 units,
 * more than the aircraft is thick). One such curve over all distances leaves
 * a 16-bit buffer nothing far away, so there are two, which meet at Z_MEET:
 *   past it (the ground, what stands on it): three quarters of the codes, a
 *     step of 0.04 SZ at 2,048 and 9 at 30,000;
 *   nearer (the player's aircraft is 70 to 130 away): the rest, a step of
 *     0.02 SZ at 100 and 2 at 1,000. Nearer than Z_FRONT is all one depth.
 * Over a polygon that reaches across Z_MEET the GS's line lies behind the
 * truth, by hundreds of SZ for one from the camera's feet to a tile's far
 * edge: a bridge's deck gave way to the water under it. The ground's
 * polygons are therefore cut there (vu1_clip.vsm, near_vu_tile); the EE's
 * (models, effects) are small and are not.
 * The VU1 ground programs compute the same min from Q (gs_vu1_far.c, c9 and
 * c11) and stop a little short of the front (Z_GROUND), so that ground at the
 * camera's feet covers nothing drawn by the EE. Depth offsets between layers:
 *   far land (band 2, the far rings)   3% farther than the game's tiles
 *   depthless world primitives         slot x 7.5 - 32 SZ */
#define Z_MEET   2048.0f
#define Z_FRONT  32.0f
#define Z_SPLIT  49152.0f                      /* the depth at Z_MEET */
#define Z_C      (Z_SPLIT * Z_MEET)
#define Z_B      ((65535.0f - Z_SPLIT) / (1.0f / Z_FRONT - 1.0f / Z_MEET))
#define Z_A      (Z_SPLIT - Z_B / Z_MEET)
#define Z_GROUND 65519.0f
#define Z_FAR_F   1.03f
#define Z_ENTRY_F 0.9375f
#define Z_ENTRY_NEAR 32.0f
/* depths that come 2^n times as large (models: NativePoly.zs, GsPoly.zs) */
static const float k_zshift[16] = { 1.0f, 1.0f / 2, 1.0f / 4, 1.0f / 8, 1.0f / 16, 1.0f / 32, 1.0f / 64, 1.0f / 128, 1.0f / 256,
                                    1.0f / 512, 1.0f / 1024, 1.0f / 2048, 1.0f / 4096, 1.0f / 8192, 1.0f / 16384, 1.0f / 32768 };
static inline uint32_t zval_sz(float sz)
{
    if (sz <= Z_FRONT) return 65535;
    const float q = 1.0f / sz, near = Z_A + Z_B * q, far = Z_C * q;
    const float z = near < far ? near : far;
    return z >= 65535.0f ? 65535u : z <= 1.0f ? 1u : (uint32_t)z;
}

/* A model's corner: vz 2^(zs & 15) times the terrain's depth. What stands on
 * the ground (ZS_STANDS) is nearer by two of the buffer's steps and by what
 * rounding its corners to whole numbers can cost. */
static inline uint32_t zval_model(uint32_t vz, uint32_t zs)
{
    const float sz = (float)vz * k_zshift[zs & 15];
    if (!(zs & ZS_STANDS)) return zval_sz(sz);
    const uint32_t z = zval_sz(sz - 1.0f - sz * (1.0f / 1024)) + 2;
    return z < 65535 ? z : 65535;
}

/* Clip the same Z plane the GS would interpolate. Keep q for ST separate.
 * Legacy mode reconstructed a fresh depth from 1/vz, losing ZS_STANDS. */
static inline float cut_z_in(uint32_t vz, uint32_t zs, int same_plane)
{
    return same_plane ? (float)zval_model(vz, zs) : 1.0f / (float)vz;
}
static inline uint32_t cut_z_out(float depth, uint32_t zs, int same_plane)
{
    return same_plane ? (uint32_t)depth : zval_sz(1.0f / depth * k_zshift[zs & 15]);
}
#endif

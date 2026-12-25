#!/usr/bin/env python3
"""Make the pictures the clouds are put together from (runtime/src/gs/cloud_puffs.h).

    python3 tools/cloud_puffs.py [PREVIEW.png]

Seven lumps of cloud, 64 x 64 texels each. Every one is a ball of noise that light
falls into from above: what a ray through it gathers is how bright a texel is, what
does not come through how much of it there is. Four bits of each in a byte; the
palette makes a grey and an alpha of them (gs_clouds.c). The eighth place has the
palette in its last quarter, and a full texel in the others. Needs numpy; Pillow for
the preview. Nothing here is the game's.
"""
import os
import sys

import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIZE, FINE = 64, 2                      # texels, and samples to one each way
KINDS = 7
THICK = 5.5                             # how soon a ray ends in it


def noise(rng, n, cells):
    """one octave: smooth noise on a cube of n samples a side"""
    g = rng.random((cells + 1,) * 3)
    t = np.linspace(0, cells, n, endpoint=False)
    i, f = t.astype(int), t - t.astype(int)
    f = f * f * (3 - 2 * f)
    for axis in range(3):
        shape = [1, 1, 1]
        shape[axis] = n
        w = f.reshape(shape)
        g = np.take(g, i, axis) * (1 - w) + np.take(g, i + 1, axis) * w
    return g


def lump(seed):
    rng = np.random.default_rng(seed)
    n = SIZE * FINE
    y, x, z = np.meshgrid(*[np.linspace(-1, 1, n)] * 3, indexing='ij')          # y down
    body = sum(noise(rng, n, c) * a for c, a in ((3, .5), (6, .27), (12, .15), (24, .08)))
    # billows: ridged noise gives the round heads of a cumulus
    heads = 1 - np.abs(2 * noise(rng, n, 5) - 1) * .6 - np.abs(2 * noise(rng, n, 10) - 1) * .4
    under = np.where(y > 0, y * 1.22, y)                                         # flatter below
    r = np.sqrt((x * 1.04) ** 2 + (under * 1.1) ** 2 + z ** 2)
    inside = .66 - r * .92 + (body - .5) * 1.75 + (heads - .62) * .8
    dense = np.clip(inside * 1.9, 0, 1) * np.clip((1 - r) * 4, 0, 1)
    step = 2 / n
    above = np.cumsum(dense, 0) * step                                          # what the light went through
    near = np.cumsum(dense, 2) * step
    light = .52 + .36 * np.exp(-above * 3.0) + .12 * np.exp(-near * 6)
    a = 1 - np.exp(-dense * step * THICK)
    seen = np.exp(-(near - dense * step) * THICK)
    alpha = (a * seen).sum(2)
    bright = (a * seen * light).sum(2) / np.maximum(alpha, 1e-6)
    small = lambda v: v.reshape(SIZE, FINE, SIZE, FINE).mean((1, 3))
    whole = small(alpha)
    bright = small(bright * alpha) / np.maximum(whole, 1e-6)
    # to nothing at the picture's edge
    e = np.linspace(-1, 1, SIZE)
    edge = np.clip((1 - np.sqrt(e[None] ** 2 + e[:, None] ** 2)) * 7, 0, 1)
    return whole * edge, bright


def spread(bright, alpha):
    """where there is nothing, the brightness of what is beside it (the filter mixes it in)"""
    have = alpha > .03
    v = np.where(have, bright, 0)
    w = have.astype(float)
    out = v.copy()
    for _ in range(SIZE):
        if (w > 0).all():
            break
        s, c = np.zeros_like(v), np.zeros_like(w)
        for dy, dx in ((0, 1), (0, -1), (1, 0), (-1, 0)):
            s += np.roll(np.roll(out * (w > 0), dy, 0), dx, 1)
            c += np.roll(np.roll((w > 0) * 1.0, dy, 0), dx, 1)
        new = (w == 0) & (c > 0)
        out[new] = s[new] / c[new]
        w[new] = 1
    return out


def bytes_of(alpha, bright):
    rng = np.random.default_rng(1)
    grain = rng.random(alpha.shape) - .5
    a = np.clip(np.round(alpha * 15 + grain * .8 * (alpha > .02)), 0, 15).astype(int)
    b = np.clip(np.round((bright - .3) / .7 * 15 + grain.T * .7), 0, 15).astype(int)
    return b << 4 | a


def main():
    page = np.full((2 * SIZE, 4 * SIZE), 0xFF)
    for k in range(KINDS):
        alpha, bright = lump(100 + k)
        page[k // 4 * SIZE:, k % 4 * SIZE:][:SIZE, :SIZE] = bytes_of(alpha, spread(bright, alpha))
    with open(os.path.join(ROOT, 'runtime/src/gs/cloud_puffs.h'), 'w') as f:
        f.write('/* Seven lumps of cloud, 64 x 64 bytes each in a page of 256 x 128: four bits of light, four of how\n'
                ' * much there is. Made by tools/cloud_puffs.py. */\n'
                'static const uint8_t k_cloud_puffs[32768] __attribute__((aligned(16))) = {\n')
        flat = page.reshape(-1)
        for i in range(0, len(flat), 64):
            f.write(','.join(str(v) for v in flat[i:i + 64]) + ',\n')
        f.write('};\n')
    if len(sys.argv) > 1:
        from PIL import Image
        light, alpha = (page >> 4) / 15 * .7 + .3, (page & 15) / 15
        sky = np.linspace(110, 150, 128)[:, None]
        im = sky * (1 - alpha) + 235 * light * alpha
        Image.fromarray(np.clip(im, 0, 255).astype(np.uint8)).resize((1024, 512), Image.BILINEAR).save(sys.argv[1])


if __name__ == '__main__':
    main()

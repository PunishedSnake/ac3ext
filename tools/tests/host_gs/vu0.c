#else
/* host_gs/vu0.c - flight_cost.py puts this in place of gte_native.c's host
 * functions, which call the exact GTE: what VU0 does for three vertices, in
 * float, at something like its cost. */
static __attribute__((noinline)) void vu0_group(CPUState *cpu, const uint32_t g[5], uint16_t frac[3])
{
    const int32_t in[3][3] = { { (int16_t)g[0], (int16_t)(g[0] >> 16), (int16_t)g[3] }, { (int16_t)g[1], (int16_t)(g[1] >> 16), (int16_t)(g[3] >> 16) },
                               { (int16_t)g[2], (int16_t)(g[2] >> 16), (int16_t)g[4] } };
    const int32_t r[9] = { lo16(C(0)), hi16(C(0)), lo16(C(1)), hi16(C(1)), lo16(C(2)), hi16(C(2)), lo16(C(3)), hi16(C(3)), lo16(C(4)) };
    const float h = (float)(uint16_t)C(26), k = 1.0f / 4096.0f, squeeze = (float)gte_x_squeeze / 65536.0f;
    float q = 0;
    for (int i = 0; i < 3; i++) {
        const float x = (float)(r[0] * in[i][0] + r[1] * in[i][1] + r[2] * in[i][2]) * k + (float)(int32_t)C(5);
        const float y = (float)(r[3] * in[i][0] + r[4] * in[i][1] + r[5] * in[i][2]) * k + (float)(int32_t)C(6);
        const float z = (float)(r[6] * in[i][0] + r[7] * in[i][1] + r[8] * in[i][2]) * k + (float)(int32_t)C(7);
        const int32_t sz = z < 0 ? 0 : z > 65535.0f ? 65535 : (int32_t)z;
        q = h < 2 * z ? h / z : 2.0f;
        float sx = x * q * squeeze + (float)(int32_t)C(24) / 65536.0f, sy = y * q + (float)(int32_t)C(25) / 65536.0f;
        sx = sx < -1024 ? -1024 : sx > 1023 ? 1023 : sx;
        sy = sy < -1024 ? -1024 : sy > 1023 ? 1023 : sy;
        const int32_t x16 = (int32_t)((sx + 2048.0f) * 16.0f) - 32768, y16 = (int32_t)((sy + 2048.0f) * 16.0f) - 32768;
        D(12 + i) = (uint32_t)(y16 >> 4) << 16 | ((uint32_t)(x16 >> 4) & 0xFFFF);
        D(17 + i) = (uint32_t)sz;
        frac[i] = (uint16_t)(0x100 | (x16 & 15) | (y16 & 15) << 4);
        if (gte_note_on) subpx_note(D(12 + i), (int64_t)x16 * 4096, (int64_t)y16 * 4096, (uint32_t)sz);
    }
    uint32_t cue = (uint32_t)(q * 65536.0f);
    if (cue > 0x1FFFF) cue = 0x1FFFF;
    const int64_t m0 = mul32((int16_t)C(27), fog_q(cue)) + (int32_t)C(28), ir0 = m0 >> 12;
    D(8) = (uint32_t)(ir0 < 0 ? 0 : ir0 > 0x1000 ? 0x1000 : ir0);
    D(24) = (uint32_t)(int32_t)m0;
}
void gte_rtpt_group_fast(const uint32_t g[5], uint32_t out[7], uint16_t frac[3])
{
    CPUState *cpu = &g_gte_regs;
    vu0_group(cpu, g, frac);
    for (int c = 0; c < 3; ++c) { out[c] = D(12 + c); out[3 + c] = D(17 + c); }
    out[6] = D(8);
}
void gte_project_stream_fast(const uint32_t *src, int32_t count, uint32_t *dst, uint16_t *frac, int max_slots)
{
    CPUState *cpu = &g_gte_regs;
    int slot = 0;
    do {
        if (slot + 3 > max_slots) break;
        vu0_group(cpu, src, &frac[slot]);
        for (int c = 0; c < 3; c++) { dst[4 * c] = D(12 + c); dst[4 * c + 1] = D(17 + c); dst[4 * c + 2] = D(8); }
        src += 5; dst += 12; slot += 3; count -= 3;
    } while (count > 0);
}

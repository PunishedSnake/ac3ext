/*
 * ports/exe_a/start.c - translated from upstream AC3-decomp engine/sim/game/ports/exe_a/start.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DISPLAY_PTR (0x800BCE48u)

#define K_DISPLAY_STATE (0x800BD220u)

#define K_SCENE_BLOCK (0x800BF2D0u)

#define K_EXIT_BLOCK (0x800C039Cu)

#define K_PRIMS_PTR (0x800BCE58u)

#define K_PRIMS_BLOCK (0x800BD2A8u)

#define K_HEAP_FLOOR (0x800CBFB8u)

#define K_BYE_BYE (0x80010000u)

#define K_DRAW0 (0x800BD0D0u)
#define K_DRAW1 (0x800BD12Cu)
#define K_DRAW_HI (0x800BD188u)

#define K_DISP0 (0x800BD1E4u)
#define K_DISP1 (0x800BD1F8u)
#define K_DISP_HI (0x800BD20Cu)

#define K_HI_RES_FLAG (0x800BD21Cu)

#define K_PADS_PTR (0x800BCB84u)

#define K_PAD_LABEL (0x800BCB7Cu)

#define K_BUTTONS_DIGITAL (0x800B01E0u)
#define K_BUTTONS_ANALOG (0x800B0220u)
#define K_BUTTONS_STICK (0x800B0260u)
#define K_BUTTONS_NEGCON (0x800B02A0u)

#define K_ANALOG2 (0x800B02E0u)
#define K_ANALOG4 (0x800B02F8u)
#define K_ANALOG8 (0x800B0310u)
#define K_ANALOG16 (0x800B0328u)

#define K_KCD (0x800BCBA8u)
#define K_REQ (0x800BCBBCu)

#define K_DEBUG_TEXT (0x800BCB98u)
#define K_DEBUG_COLOR (0x800BCE68u)

#define K_COMMON_ATTR (0x800C5800u)
#define K_REVERB_ATTR (0x800C65F0u)

#define K_RCNT1 (0xF2000001u)

/* 800257E8 */
void flow_globals_init(void)
{
    
    GUEST_FRAME(f, 40);
    mem_w32(K_DISPLAY_PTR, K_DISPLAY_STATE);
    mem_w32(G_SCENE, K_SCENE_BLOCK);
    mem_w32(G_EXIT, K_EXIT_BLOCK);
    void draw_env(u32 env, s32 y, s32 h) {
        mem_w32(FRAME_AT(f, 0x10), ((u32)(h)));
        set_def_draw_env(env, 0, y, 320, h);
    }
    void disp_env(u32 env, s32 y, s32 h) {
        mem_w32(FRAME_AT(f, 0x10), ((u32)(h)));
        set_def_disp_env(env, 0, y, 320, h);
    }
    draw_env(K_DRAW0, 0, 240);
    disp_env(K_DISP0, 256, 240);
    draw_env(K_DRAW1, 256, 240);
    disp_env(K_DISP1, 0, 240);
    draw_env(K_DRAW_HI, 0, 480);
    disp_env(K_DISP_HI, 0, 480);
    mem_w8(K_HI_RES_FLAG, 1);
    for (size_t _i1 = 0; _i1 < 3; ++_i1) { const u32 env = ((const u32[]){K_DRAW0, K_DRAW1, K_DRAW_HI})[_i1]; 
        mem_w8(env + 0x19, 4);
        mem_w8(env + 0x1A, 56);
        mem_w8(env + 0x1B, 72);
        mem_w8(env + 0x18, 0);
     }
    mem_w16(K_DISP0 + 8, 0xFFFE);
    mem_w16(K_DISP0 + 10, 0);
    const u32 d = mem_r32(K_DISPLAY_PTR);
    mem_w32(d, 0);
    mem_w32(d + 4, 0);
    mem_w32(d + 8, ((u32)(((s32)(mem_r16s(K_DISP0 + 8))))));
    mem_w32(d + 12, ((u32)(((s32)(mem_r16s(K_DISP0 + 10))))));
    mem_w32(K_PRIMS_PTR, K_PRIMS_BLOCK);
    mem_w8(d + 16, 0);
    mem_w32(d + 20, 0);
    mem_w8(d + 17, 0);
    mem_w8(d + 18, 0);

    const u32 s = mem_r32(G_SCENE);
    mem_w32(s, 0);
    mem_w32(s + 4, 0);
    mem_w32(s + 32, 0);
    mem_w32(s + 68, 0);
    mem_w32(s + 52, 0xFFFFFFFFu);
    mem_w32(s + 56, 0xFFFFFFFFu);
    mem_w32(s + 60, K_BYE_BYE);
    mem_w32(s + 64, K_HEAP_FLOOR);
    for (size_t _i2 = 0; _i2 < 4; ++_i2) { const u32 off = ((const u32[]){36u, 40u, 44u, 48u})[_i2]; mem_w32(s + off, 0); }
    for (size_t _i3 = 0; _i3 < 4; ++_i3) { const u32 off = ((const u32[]){908u, 910u, 912u, 914u})[_i3]; mem_w16(s + off, 1); }
    mem_w32(s + 916, 1);
    mem_w8(s + 920, 0xD0);
    mem_w8(s + 921, 0xD0);
    mem_w8(s + 922, 0);
    mem_w8(s + 924, 1);
    for (size_t _i4 = 0; _i4 < 7; ++_i4) { const u32 off = ((const u32[]){925u, 926u, 927u, 932u, 933u, 934u, 936u})[_i4]; mem_w8(s + off, 0); }
    mem_w32(s + 928, 0);
    for (size_t _i5 = 0; _i5 < 4; ++_i5) { const u32 off = ((const u32[]){935u, 937u, 938u, 939u})[_i5]; mem_w8(s + off, 1); }
    mem_w16(s + 940, 0);
    mem_w16(s + 942, 0);
    mem_w32(s + 944, 0);
    mem_w32(s + 948, 0);
    mem_w16(s + 2388, 0);
    mem_w8(s + 2398, 0);
    mem_w32(s + 2412, 0);
    mem_w32(s + 288, 0);
    for (size_t _i6 = 0; _i6 < 4; ++_i6) { const u32 off = ((const u32[]){344u, 345u, 346u, 347u})[_i6]; mem_w8(s + off, 0); }
    mem_w32(s + 72, 0);
    mem_w32(s + 76, 0);
    for (u32 off = 4152; off <= 4212; off += 4)
        if (off != 4156 && off != 4160 && off != 4164) mem_w32(s + off, 0);
    const u32 e = mem_r32(G_EXIT);
    mem_w32(e + 112, 1);
    mem_w32(e + 116, 0);
    scene_heap_reset(mem_r32(s + 64));
}

/* 800287BC */
void copy_halfwords_32(u32 dst, u32 src)
{
    
    for (u32 i = 0; i < 32; ++i) mem_w16(dst + 2 * i, mem_r16(src + 2 * i));
}

/* 800287E4 */
u32 copy_words_6(u32 dst, u32 src)
{
    
    const u32 a = mem_r32(src), b = mem_r32(src + 4), c = mem_r32(src + 8), d = mem_r32(src + 12);
    mem_w32(dst, a);
    mem_w32(dst + 4, b);
    mem_w32(dst + 8, c);
    mem_w32(dst + 12, d);
    const u32 e = mem_r32(src + 16), f = mem_r32(src + 20);
    mem_w32(dst + 16, e);
    mem_w32(dst + 20, f);
    mem_w32(dst + 20, f);
    return e;
}

/* 80028848 */
u32 input_config_default(u32 kind, u32 cfg)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(cfg + 88, 0);
    u32 buttons, analog;
    switch (kind) {
    case 1:
        copy_halfwords_32(cfg, K_BUTTONS_DIGITAL);
        mem_w16(cfg + 80, 0);
        mem_w32(cfg + 88, mem_r32(cfg + 88) | 0x18u);
        return mem_r32(cfg + 88);
    case 2: buttons = K_BUTTONS_ANALOG; analog = K_ANALOG2; break;
    case 4: buttons = K_BUTTONS_ANALOG; analog = K_ANALOG4; break;
    case 8: buttons = K_BUTTONS_STICK; analog = K_ANALOG8; break;
    case 16: buttons = K_BUTTONS_NEGCON; analog = K_ANALOG16; break;
    default:
        copy_halfwords_32(cfg, K_BUTTONS_DIGITAL);
        return 0;
    }
    copy_halfwords_32(cfg, buttons);
    copy_words_6(cfg + 64, analog);
    mem_w32(cfg + 88, mem_r32(cfg + 88) | 0x18u);
    return mem_r32(cfg + 88);
}

/* 80028BC0 */
void input_configs_default(u32 cfgs)
{
    
    GUEST_FRAME(f, 24);
    rumble_clear();
    if (!cfgs) return;
    for (u32 k = 0; k < 5; ++k) input_config_default(1u << k, cfgs + 92 * k);
}

/* 8002654C */
u32 pads_init(u32 bufs, u32 a, u32 b, u32 c)
{
    
    GUEST_FRAME(f, 24);
    const u32 block = mem_r32(K_PADS_PTR);
    for (u32 i = 0; i < 0xD0; ++i) mem_w8(block + i, 0);
    const u32 pads = mem_r32(K_PADS_PTR);
    mem_w32(pads + 0xC8, a);
    mem_w32(pads + 0xC4, b);
    mem_w32(pads + 0xCC, c);
    for (u32 k = 0; k < 8; ++k) {
        const u32 port = mem_r32(K_PADS_PTR) + 0x44 + 16 * k;
        mem_w32(port + 4, bufs + 26 * k);
        mem_w8(port, (k >= 4 ? 12u : 0u) + k);
    }
    pad_init_direct(mem_r32(K_PADS_PTR), mem_r32(K_PADS_PTR) + 0x22);
    pad_start_com_api();
    return psx_pad_enable_com(3);
}

/* 80025B00 */
void hw_init(void)
{
    
    GUEST_FRAME(f, 32);
    for (u32 i = 0; i < 8; ++i) mem_w8(FRAME_AT(f, 0x10) + i, mem_r8(K_PAD_LABEL + i));
    psx_reset_callback();
    set_video_mode(0);
    while (!psx_cd_init()) {}
    cd_set_debug(0);
    psx_vsync(3);
    psx_reset_graph(0);
    psx_set_disp_mask(1);
    init_geom(0x80025B78u);
    psx_spu_init();
    psx_init_card(0);
    psx_start_card();
    pads_init(mem_r32(G_SCENE) + 80, K_GP, 2, 3);
    psx_exit_critical_section();
}

/* 80025DDC */
u32 display_init(void)
{
    
    GUEST_FRAME(f, 24);
    set_geom_offset(0, 0);
    set_geom_screen(277);
    mem_w32(mem_r32(K_DISPLAY_PTR), 11);
    display_apply_requests();
    psx_set_rcnt(K_RCNT1, 7680, 0x2000);
    return psx_start_rcnt(K_RCNT1);
}

/* 80025E38 */
u32 volumes_init(void)
{
    
    GUEST_FRAME(f, 0x48);
    const u32 attr = FRAME_AT(f, 0x10), mix = FRAME_AT(f, 0x38);
    mem_w32(attr, 0x3C3);
    mem_w16(attr + 4, 0x3FFF);
    mem_w16(attr + 6, 0x3FFF);
    mem_w16(attr + 16, 0x7FFF);
    mem_w16(attr + 18, 0x7FFF);
    mem_w32(attr + 20, 1);
    mem_w32(attr + 24, 1);
    psx_spu_set_common_attr(attr);
    mem_w8(mix, 0xFF);
    mem_w8(mix + 1, 0);
    mem_w8(mix + 2, 0xFF);
    mem_w8(mix + 3, 0);
    return psx_cd_mix(mix);
}

/* 8002B034 */
s32 kcd_init(u32 clock)
{
    
    GUEST_FRAME(f, 24);
    const u32 k = mem_r32(K_KCD);
    mem_w32(k + 0x20, clock);
    mem_w32(k, 0);
    mem_w32(k + 4, 0);
    mem_w32(k + 0xC, 0);
    mem_w32(k + 8, 0);
    mem_w32(k + 0x24, 0);
    kcd_cd_volume(255, 0);
    for (;;) {
        const s32 r = kcd_read_index();
        if (r) return r;
        psx_vsync(0);
    }
}

/* 8002BCD8 */
void kcd_requests_init(void)
{
    
    GUEST_FRAME(f, 24);
    kcd_init(mem_r32(G_SCENE) + 32);
    const u32 q = mem_r32(K_REQ);
    mem_w32(q + 0x164, 0xFF);
    mem_w32(q, 0);
    mem_w32(q + 4, 0);
    mem_w32(q + 0x148, 0);
    mem_w32(q + 0x160, 0);
    mem_w32(q + 0x168, 1);
    mem_w32(q + 0x16C, 0);
    mem_w32(q + 0x178, 0);
}

/* 800275C8 */
void debug_text_reset(void)
{
    
    mem_w32(K_DEBUG_COLOR, 0x100010);
    const u32 b = mem_r32(K_DEBUG_TEXT);
    mem_w32(b + 0xE14, 0x56140000u);
    mem_w32(b + 0xE18, 0x56540000u);
    mem_w32(b, 0);
    mem_w32(b + 0xE1C, 0x56940000u);
    mem_w32(b + 0xE20, 0);
}

/* 80025EA0 */
void boot_record_load(void)
{
    
    GUEST_FRAME(f, 24);
    const u32 buf = mem_peek(ld_record_size(0));
    ld_request(0, buf, 0);
    cd_pending(0);
    const u32 dir = ld_relocate_dir(buf);
    snd_load_bank(mem_r32(dir + 16));
    const u32 tims = ld_relocate_dir(mem_r32(dir));
    ld_upload_tims(tims, mem_r32s(mem_r32(dir)));
    load_tim(mem_r32(dir + 4));
    load_tim(mem_r32(dir + 8));
    const u32 more = ld_relocate_dir(mem_r32(dir + 12));
    ld_upload_tims(more, mem_r32s(mem_r32(dir + 12)));
    debug_text_reset();
}

/* 8002E604 */
void voices_reset(void)
{
    
    for (u32 k = 0; k < 24; ++k) {
        const u32 v = G_VOICES + 20 * k;
        mem_w16(v, 255);
        mem_w8(v + 2, 0);
        mem_w8(v + 3, 0);
        mem_w8(v + 16, 0x80);
        mem_w8(v + 17, 0x80);
        mem_w16(v + 18, 0);
    }
}

/* 8002D79C */
void snd_volumes_set(u32 cd_mix)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(K_COMMON_ATTR, 0x3C3);
    mem_w16(K_COMMON_ATTR + 4, 0x3FFF);
    mem_w16(K_COMMON_ATTR + 6, 0x3FFF);
    mem_w32(K_COMMON_ATTR + 24, cd_mix ? 1u : 0u);
    mem_w32(K_COMMON_ATTR + 20, 0);
    const u32 vol = mem_r8(mem_r32(G_SCENE) + 921) >> 1;
    mem_w16(K_COMMON_ATTR + 18, vol);
    mem_w16(K_COMMON_ATTR + 16, vol);
    psx_spu_set_common_attr(K_COMMON_ATTR);
}

/* 8002D880 */
void snd_cd_mix(u32 on)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(K_COMMON_ATTR, 0x200);
    mem_w32(K_COMMON_ATTR + 24, on ? 1u : 0u);
    psx_spu_set_common_attr(K_COMMON_ATTR);
}

/* 8002DA20 */
u32 reverb_setup(void)
{
    
    GUEST_FRAME(f, 24);
    mem_w32(K_REVERB_ATTR, 1);
    mem_w32(K_REVERB_ATTR + 4, 3);
    mem_w16(K_REVERB_ATTR + 8, 6553);
    mem_w16(K_REVERB_ATTR + 10, 6553);
    return psx_spu_set_reverb_mode_param(K_REVERB_ATTR);
}

/* 8002D75C */
void sound_init(void)
{
    
    GUEST_FRAME(f, 24);
    voices_reset();
    snd_volumes_set(0);
    snd_delayed_reset();
    reverb_setup();
    sound_queue_reset();
}

/* 80025F68 */
void flow_init(void)
{
    
    GUEST_FRAME(f, 24);
    flow_globals_init();
    input_configs_default(mem_r32(G_SCENE) + 348);
    const u32 s = mem_r32(G_SCENE);
    mem_w32(s + 288, mem_r32(s + 288) | 1u);
    hw_init();
    display_init();
    volumes_init();
    kcd_requests_init();
    boot_record_load();
    sound_init();
    kcd_voice_reset();
    snd_cd_mix(1);
}

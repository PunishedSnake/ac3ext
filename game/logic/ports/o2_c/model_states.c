/*
 * ports/o2_c/model_states.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/model_states.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_SELECTION (0x80112E30u)
#define K_MENU (0x80112DC4u)
#define K_FRONT (0x80112DDCu)

#define K_RECORDS (0x800BCE50u)
#define K_OBJECTS (0x800BCE5Cu)
#define K_MODEL_TABLE (0x80112C08u)

#define K_PENDING (0x4001)
#define K_CHOICE (0x4003)
#define K_SAVED_ASSET (0x4004)

static void resetView(void)
{
    const u32 menu = mem_r32(K_MENU);
    mem_w32(menu + 0xFC, 0xFFF00000u);
    mem_w16(menu + 0x100, 0xC00); mem_w16(menu + 0x102, 0x2800); mem_w16(menu + 0x104, 0);
}

static void linkWorldOt(void)
{
    const u32 worldOt = mem_r32(mem_r32(G_WORLD) + 16), menuOt = mem_r32(mem_r32(K_MENU) + 8) + 12;
    display_link_table(menuOt, worldOt);
}

/* One model is read at a time: another one asked for meanwhile is read when
 * that one is there. (The original asked for each at once and into new memory;
 * whoever went through them fast had none left.) */
static bool s_another;
/* The end of a long name on the page that shows a model whole is a piece of its
 * own, and a short name has none: in its place were the options' buttons, or
 * the end of the last long name. */
static void long_name_clear(void)
{
    enum { WIDE = 15, HIGH = 20 };
    GUEST_FRAME(frame, 24);
    const u32 rect = FRAME_AT(frame, 16), nothing = mem_alloc(2 * WIDE * HIGH);
    for (u32 at = 0; at < 2 * WIDE * HIGH; at += 4) mem_w32(nothing + at, 0);
    mem_w16(rect, 878); mem_w16(rect + 2, 256); mem_w16(rect + 4, WIDE); mem_w16(rect + 6, HIGH);
    psx_load_image(rect, nothing);
    heap_set(nothing);
}
static bool model_coming(void) { return mem_r8(mem_r32(K_SELECTION) + K_PENDING) != 0; }

/* 80108334 */
u32 o2_catalogue_model_ready(void)
{
    
    GUEST_FRAME(frame, 32);
    if (!mem_r8(mem_r32(K_SELECTION) + K_PENDING)) return 0xFFFFFFFFu;
    if (mem_r32(mem_r32(G_SCENE) + 0x44) == 1) return 0;
    if (s_another) {
        s_another = false;
        heap_set(mem_r32(mem_r32(K_RECORDS) + 0x60));
        o2_selector_model_request();
        return 0xFFFFFFFFu;
    }
    if (o2_fade_state(2)) return 0xFFFFFFFFu;
    const u32 asset = mem_r32(mem_r32(K_RECORDS) + 0x60);
    const u32 root = ld_relocate_dir(asset), pack = ld_relocate_dir(mem_r32(root));
    long_name_clear();
    o2_upload_menu_palette(mem_r32(pack));
    ulz_decode(mem_r32(pack + 4), mem_r32(K_SELECTION));
    const u32 model = mem_r32(mem_r32(G_WORLD) + 0x250);
    mem_w32(model + 32, mem_r32(K_SELECTION));
    const u32 destination = mem_r32(mem_r32(mem_r32(G_WORLD) + 0x250) + 32);
    ld_relocate_words(destination, destination + 4, 6);
    resetView();
    mem_w8(mem_r32(K_SELECTION) + K_PENDING, 0);
    o2x_model_there(mem_r8(mem_r32(K_SELECTION) + 0x4000));
    o2_fade_set(2, 1, 0, 25); o2_fade_set(8, 1, 0, 25);
    heap_set(asset);
    return 1;
}

/* 80108B7C */
u32 o2_catalogue_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(K_SELECTION, mem_alloc(0x4008));
    mem_w8(mem_r32(K_SELECTION) + 0x4000, 0); mem_w8(mem_r32(K_SELECTION) + K_PENDING, 1);
    mem_w8(mem_r32(K_SELECTION) + 0x4002, 0); mem_w8(mem_r32(K_SELECTION) + K_CHOICE, 0);
    s_another = false;
    o2x_model_begin();
    if (o2_panel_scene_alloc()) return 0;
    o2_panel_camera_init(); o2_selector_model_request();
    o2_upload_pack_sized(mem_r32(mem_r32(K_MENU) + 0xA4), 0x10000);
    o2_upload_pack(mem_r32(mem_r32(mem_r32(K_MENU) + 24) + 24));        /* (the numbers' letters: KEY CONFIG's pictures lie over them, save_setup.c) */
    o2_entry_reset(2, 20); o2_group_set(2, 0x100000);
    for (size_t _i1 = 0; _i1 < 5; ++_i1) { const u32 entry = ((const u32[]){9u, 12u, 10u, 14u, 8u})[_i1]; o2_entry_reset(0, entry); }
    o2_group_set(0, 0x5701);
    mem_w8(mem_r32(K_FRONT) + 1, 1);
    o2_fade_set(2, 0, 0, 0); o2_flag(1, 0);
    const u32 objects = mem_r32(K_OBJECTS), first = mem_r32(objects), third = mem_r32(objects + 8);
    mem_w32(first, 0); mem_w32(third, 0); mem_w8(first + 4, 2); mem_w8(third + 4, 2);
    mem_w8(first + 5, mem_r8(first + 5) | 1);
    for (size_t _i2 = 0; _i2 < 2; ++_i2) { const u32 object = ((const u32[]){first, third})[_i2]; 
        mem_w32(object + 8, 0); mem_w32(object + 12, 0); mem_w32(object + 16, 0);
        mem_w16(object + 24, 0); mem_w16(object + 26, 0x1000); mem_w16(object + 28, 0x1000);
     }
    mem_w32(mem_r32(mem_r32(G_WORLD) + 0x28) + 0xC4, 1);
    return 1;
}

/* 80108D90 */
u32 o2_catalogue_load_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    if (o2_catalogue_model_ready() == 1) {
        mem_w8(mem_r32(K_FRONT) + 1, 2);
        for (size_t _i3 = 0; _i3 < 5; ++_i3) { const u32 fade = ((const u32[]){1u, 3u, 11u, 5u, 8u})[_i3]; o2_fade_set(fade, 1, 0, 25); }
    }
    const u32 objects = mem_r32(K_OBJECTS), background = mem_r32(objects + 8);
    mem_w32(background, mem_r32(background) | 0x1C000);
    mem_w32(mem_r32(objects), 0);
    for (size_t _i4 = 0; _i4 < 4; ++_i4) { const u32 flag = ((const u32[]){1u, 3u, 2u, 4u})[_i4]; o2_flag(flag, 0); }
    return mem_r32(mem_r32(0x80112DC0u) + 0x5C) + 4;
}

/* 801092BC */
u32 o2_catalogue_choice_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    if (mem_r32(mem_r32(G_SCENE) + 0x44) == 1 && model_coming()) return 2;       /* (its memory is still being read into) */
    if (!o2_fade_state(2)) {
        const u32 choice = mem_r8(mem_r32(K_SELECTION) + K_CHOICE);
        if (choice == 1) {
            mem_w8(mem_r32(K_FRONT) + 1, 4); o2_group_set(2, 0x200000); return mem_r32(K_MENU) + 8;
        }
        if (choice == 2) {
            o2_entry_enter(0, 1);
            mem_w8(mem_r32(K_FRONT), 0); mem_w8(mem_r32(K_FRONT) + 1, 0);
            return heap_set(mem_r32(K_SELECTION));
        }
        return 2;
    }
    draw_table_open(mem_r32(mem_r32(G_WORLD) + 16), 64); linkWorldOt();
    o2_selector_model_view(0);
    o2x_model_box();
    return o2_selector_model_draw(1);
}

/* 801093E8 */
u32 o2_catalogue_details_begin(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 selection = mem_r32(K_SELECTION), entry = K_MODEL_TABLE + 8 * mem_r8(selection + 0x4000);
    if (!mem_r16s(entry + 4)) {
        mem_w8(mem_r32(K_FRONT) + 1, 5);
        return o2_selector_texture_upload(0);
    }
    const u32 loading = mem_r32(mem_r32(G_SCENE) + 0x44);
    if (loading) return loading;
    const u32 records = mem_r32(K_RECORDS), asset = mem_r32(records + 0x60);
    mem_w32(selection + K_SAVED_ASSET, asset);
    const u32 directory = ld_relocate_dir(asset);
    heap_set(mem_r32(directory + 12));
    o2_upload_pack_sized(mem_r32(directory + 8), 0x10000);
    heap_set(mem_r32(directory + 8));
    const u32 models = mem_alloc(0x10000);
    ulz_decode(mem_r32(directory), models);
    mem_w32(records + 8, ld_relocate_dir(models));
    for (s32 index = 0; index < mem_r32s(models); ++index) {
        const u32 model = mem_r32(mem_r32(records + 8) + 4 * ((u32)(index)));
        ld_relocate_words(model, model + 4, 6);
    }
    mem_w32(records + 12, mem_r32(directory + 4));
    mem_w32(mem_r32(mem_r32(G_WORLD) + 0x250) + 12, mem_r32(mem_r32(K_RECORDS) + 8));
    const u32 objects = mem_r32(K_OBJECTS), first = mem_r32(objects);
    mem_w32(first, mem_r32(first) | 0x1C000); mem_w32(mem_r32(objects + 8), 0);
    mem_w8(mem_r32(K_FRONT) + 1, 5);
    return 5;
}

/* 80109588 */
u32 o2_catalogue_details_tick(void)
{
    
    GUEST_FRAME(frame, 24);
    draw_table_open(mem_r32(mem_r32(G_WORLD) + 16), 64); linkWorldOt();
    const u32 scene = mem_r32(G_SCENE);
    if ((mem_r32(scene + 0x12C) & 32) && !(mem_r32(scene + 0x128) & 0x5F)) {
        mem_w8(mem_r32(K_FRONT) + 1, 6); return 6;
    }
    o2_selector_model_view(1);
    return o2_selector_model_draw(0);
}

/* 80109660 */
u32 o2_catalogue_details_end(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_group_set(2, 0x100000);
    const u32 selection = mem_r32(K_SELECTION), entry = K_MODEL_TABLE + 8 * mem_r8(selection + 0x4000);
    if (mem_r16s(entry + 4)) {
        const u32 objects = mem_r32(K_OBJECTS), third = mem_r32(objects + 8);
        mem_w32(mem_r32(objects), 0); mem_w32(third, mem_r32(third) | 0x1C000);
        heap_set(mem_r32(selection + K_SAVED_ASSET)); resetView(); o2_selector_model_request();
        mem_w8(mem_r32(K_FRONT) + 1, 1); return 1;
    }
    o2_selector_texture_upload(1);          /* (grey again, as every other model is there) */
    for (size_t _i5 = 0; _i5 < 6; ++_i5) { const u32 fade = ((const u32[]){2u, 1u, 3u, 11u, 5u, 8u})[_i5]; o2_fade_set(fade, 1, 0, 25); }
    mem_w8(mem_r32(K_FRONT) + 1, 2); return 2;
}

/* 80108E88 */
u32 o2_catalogue_browse(void)
{
    
    GUEST_FRAME(frame, 32);
    u32 pressed(void) { return mem_r32(mem_r32(G_SCENE) + 0x12C); }
    u32 held(void) { return mem_r32(mem_r32(G_SCENE) + 0x128); }
    void hide(u32 fade) { o2_fade_set(fade, 3, 0xFFFFFFFFu, 0xFFFFFFFFu); }
    void hideView(void) { for (size_t _i6 = 0; _i6 < 6; ++_i6) { const u32 fade = ((const u32[]){2u, 8u, 1u, 3u, 11u, 5u})[_i6]; hide(fade); } }
    o2_flag(1, 0); o2_flag(2, (held() & 4) ? 1 : 0); o2_flag(3, (held() & 8) ? 1 : 0);
    o2_flag(4, mem_r16s(mem_r32(mem_r32(K_MENU) + 0x16C) + 0x6A) == 2 ? 1 : 0);
    /* (the original went from 0 to 48, one by one; there is no 48) */
    const u32 selected = mem_r32(K_SELECTION), id = mem_r8(selected + 0x4000), to = o2x_model_step(id, pressed());
    if (to != id) {
        mem_w8(selected + 0x4000, to);
        sound_play(61);
        if (model_coming()) s_another = true; else o2_selector_model_request();
        hide(2); hide(8);
    }
    if ((pressed() & 16) && !(held() & 0x2F) && !model_coming()) {
        const u32 entry = K_MODEL_TABLE + 8 * mem_r8(mem_r32(K_SELECTION) + 0x4000);
        const s32 detailRecord = mem_r16s(entry + 4);
        if (detailRecord) {
            const u32 record = mem_r32(K_RECORDS) + 0x60;
            mem_w32(record, ((u32)(detailRecord)));
            const u32 destination = mem_alloc(records_size(record, 1));
            mem_w32(mem_r32(G_SCENE) + 0x44, 1);
            request_records(mem_r32(K_RECORDS) + 0x60, 1, destination, 0x8009B904u);
        }
        mem_w8(mem_r32(K_FRONT) + 1, 3); hideView();
        mem_w8(mem_r32(K_SELECTION) + K_CHOICE, 1);
    }
    o2_catalogue_model_ready();
    draw_table_open(mem_r32(mem_r32(G_WORLD) + 16), 64); linkWorldOt();
    o2_selector_model_view(0); o2_selector_model_draw(1);
    o2x_model_box();
    o2x_model_text(mem_r8(selected + 0x4000));
    if (!(pressed() & 32)) return 0;
    const u32 excluded = held() & 0x5F;
    if (excluded) return excluded;
    mem_w8(mem_r32(K_FRONT) + 1, 3);
    for (size_t _i7 = 0; _i7 < 6; ++_i7) { const u32 fade = ((const u32[]){8u, 2u, 1u, 3u, 11u, 5u})[_i7]; hide(fade); }
    mem_w8(mem_r32(K_SELECTION) + K_CHOICE, 2);
    return 2;
}

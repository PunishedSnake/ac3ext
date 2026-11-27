/*
 * ports/o2_a/archive_relocate.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/archive_relocate.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_LOADER (0x800BCE50u)
#define K_DIALOG (0x80112DDCu)

#define K_RECORD_SLOT (96)
#define K_ARCHIVE (40)
#define K_LOAD_STAGE (454)

#define K_IMAGES (468)
#define K_SECOND_IMAGES (472)
#define K_PALETTES (476)

static bool load_pending(void)
{ return mem_r32(mem_r32(G_SCENE) + 68) == 1; }

/* 800CE4D0 */
void o2_frontend_archive_replace(void)
{
    
    GUEST_FRAME(frame, 24);
    heap_set(mem_r32(mem_r32(mem_r32(K_MENU) + 36)));
    const u32 loader = mem_r32(K_LOADER);
    mem_w32(loader + K_RECORD_SLOT, 115);
    const u32 buffer = mem_alloc(records_size(loader + K_RECORD_SLOT, 1));
    mem_w32(mem_r32(G_SCENE) + 68, 1);
    request_records(mem_r32(K_LOADER) + K_RECORD_SLOT, 1, buffer, 0x8009B904u);
}

/* 800CEA6C */
void o2_frontend_images_relocate(void)
{
    
    GUEST_FRAME(frame, 32);
    if (load_pending()) return;
    const u32 archive = mem_r32(mem_r32(K_LOADER) + K_RECORD_SLOT);
    mem_w32(mem_r32(K_MENU) + K_ARCHIVE, archive);
    const u32 entries = ld_relocate_dir(archive);
    const u32 images = ld_relocate_dir(mem_r32(entries));
    mem_w32(mem_r32(K_MENU) + K_IMAGES, images);
    const u32 palettes = ld_relocate_dir(mem_r32(entries + 4));
    const u32 menu = mem_r32(K_MENU);
    mem_w32(menu + K_PALETTES, palettes); mem_w16(menu + K_LOAD_STAGE, 3);
}

/* 800CE7EC */
void o2_frontend_images_upload(void)
{
    
    GUEST_FRAME(frame, 32);
    if (load_pending()) return;
    const u32 archive = mem_r32(mem_r32(K_LOADER) + K_RECORD_SLOT);
    mem_w32(mem_r32(K_MENU) + K_ARCHIVE, archive);
    const u32 entries = ld_relocate_dir(archive);
    o2_upload_pack(mem_r32(entries + 8));
    heap_set(mem_r32(entries + 8));
    const u32 images = ld_relocate_dir(mem_r32(entries));
    mem_w32(mem_r32(K_MENU) + K_IMAGES, images);
    const u32 palettes = ld_relocate_dir(mem_r32(entries + 4));
    const u32 menu = mem_r32(K_MENU);
    mem_w32(menu + K_PALETTES, palettes); mem_w16(menu + K_LOAD_STAGE, 3);
}

/* 800CE924 */
void o2_frontend_three_images_upload(void)
{
    
    GUEST_FRAME(frame, 32);
    if (load_pending()) return;
    const u32 archive = mem_r32(mem_r32(K_LOADER) + K_RECORD_SLOT);
    mem_w32(mem_r32(K_MENU) + K_ARCHIVE, archive);
    const u32 entries = ld_relocate_dir(archive);
    o2_upload_pack(mem_r32(entries + 12));
    heap_set(mem_r32(entries + 12));
    const u32 images = ld_relocate_dir(mem_r32(entries));
    mem_w32(mem_r32(K_MENU) + K_IMAGES, images);
    const u32 second = ld_relocate_dir(mem_r32(entries + 4));
    mem_w32(mem_r32(K_MENU) + K_SECOND_IMAGES, second);
    const u32 palettes = ld_relocate_dir(mem_r32(entries + 8));
    const u32 menu = mem_r32(K_MENU);
    mem_w32(menu + K_PALETTES, palettes); mem_w16(menu + K_LOAD_STAGE, 3);
}

/* 800DDFA4 */
void o2_dialog_archive_ready(void)
{
    
    GUEST_FRAME(frame, 32);
    o2_entry_reset(2, 22);
    o2_group_set(2, 0x400000);
    if (load_pending()) return;
    const u32 archive = mem_r32(mem_r32(K_LOADER) + K_RECORD_SLOT);
    mem_w32(mem_r32(K_MENU) + K_ARCHIVE, archive);
    const u32 entries = ld_relocate_dir(archive);
    o2_upload_pack(mem_r32(entries + 8));
    heap_set(mem_r32(entries + 8));
    const u32 images = ld_relocate_dir(mem_r32(entries));
    mem_w32(mem_r32(K_MENU) + K_IMAGES, images);
    const u32 palettes = ld_relocate_dir(mem_r32(entries + 4));
    mem_w32(mem_r32(K_MENU) + K_PALETTES, palettes);
    const u32 dialog = mem_r32(K_DIALOG);
    mem_w8(dialog + 1, mem_r8(dialog + 1) + 1);
}

/* 800CEB94 */
void o2_dialog_archive_install(void)
{
    
    GUEST_FRAME(frame, 24);
    if (load_pending()) return;
    if (!mem_r8(mem_r32(G_SCENE) + 2399)) {
        mem_w16(mem_r32(K_MENU) + K_LOAD_STAGE, 3);
        return;
    }
    const u32 entries = ld_relocate_dir(mem_r32(mem_r32(K_LOADER) + K_RECORD_SLOT));
    mem_w32(mem_r32(K_MENU) + 28, entries);
    const u32 scripts = ld_relocate_dir(mem_r32(entries + 4));
    o2_set_scripts(scripts, 2);
    const u32 menu = mem_r32(K_MENU), current = mem_r32(menu + 28);
    mem_w32(menu + 152, mem_r32(current + 8));
    const u32 saved = mem_r32(menu + 28);
    mem_w32(menu + 160, mem_r32(saved + 16));
    mem_w32(menu + 164, mem_r32(saved + 20));
    const u32 stage = mem_r16(menu + K_LOAD_STAGE), last = mem_r32(saved + 24);
    mem_w16(menu + K_LOAD_STAGE, stage + 1);
    mem_w32(menu + 168, last);
}

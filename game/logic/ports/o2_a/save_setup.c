/*
 * ports/o2_a/save_setup.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/save_setup.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/files_best.h"
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_DIALOG (0x80112DDCu)
#define K_SAVE (0x80112DD8u)

#define K_SUMMARY (0x80112DBCu)

/* 800DCE0C */
void o2_save_grid_setup(void)
{
    
    GUEST_FRAME(frame, 64);
    const u32 allocation = mem_alloc(0x23BC);
    mem_w32(K_SAVE, allocation); mem_w8(allocation + 0x23B8, 2);
    const u32 modeTarget = mem_r32(K_SAVE);
    mem_w16(allocation + 0x23B6, 0); mem_w8(modeTarget + 0x23B9, 0);
    o2_voice_script(0x8010A5ECu);
    const u32 save = mem_r32(K_SAVE);
    mem_w16(save + 0x23AC, 32);
    for (size_t _i1 = 0; _i1 < 4; ++_i1) { const u32 field = ((const u32[]){0x23A2u, 0x2398u, 0x23A4u, 0x239Au})[_i1]; mem_w16(save + field, 4); }
    mem_w16(save + 0x23AE, -48); mem_w16(save + 0x23B0, 56); mem_w16(save + 0x23B2, -24);
    mem_w16(save + 0x23AA, 8); mem_w16(save + 0x23A0, 8);
    for (size_t _i2 = 0; _i2 < 4; ++_i2) { const u32 field = ((const u32[]){0x23A6u, 0x239Cu, 0x23A8u, 0x239Eu})[_i2]; mem_w16(save + field, 12); }
    mem_w16(save + 0x23B4, 64);
    o2_entry_reset(2, 19); o2_group_set(2, 0x80000);
    o2_entry_reset(0, 14); o2_group_set(0, 0x4001);
    o2_upload_pack(mem_r32(mem_r32(K_MENU) + 168));
    /* and the letters its title and time are written with, as the page of
     * records has them put back: KEY CONFIG's pictures lie over them. (This
     * is the music player: the original has no way to it, and never missed them.) */
    o2_upload_pack(mem_r32(mem_r32(mem_r32(K_MENU) + 24) + 24));
    for (u32 i = 0; i < 5; ++i) voice_release(mem_r32(mem_r32(K_MENU) + 304 + 4 * i));
    const u32 dialog = mem_r32(K_DIALOG); mem_w8(dialog + 1, mem_r8(dialog + 1) + 1);
}

/* 800DC144 */
void o2_campaign_summary_setup(void)
{
    
    GUEST_FRAME(frame, 48);
    const u32 archive = mem_r32(mem_r32(0x800BCE50u) + 96), stats = mem_r32(G_SCENE) + 2396;
    mem_w32(mem_r32(K_MENU) + 40, archive);
    const u32 entries = ld_relocate_dir(archive);
    o2_upload_pack(mem_r32(entries + 4));
    o2_upload_pack(mem_r32(mem_r32(mem_r32(K_MENU) + 24) + 24));
    heap_set(mem_r32(entries + 4));
    mem_w32(mem_r32(K_MENU) + 476, ld_relocate_dir(mem_r32(entries)));
    mem_w32(K_SUMMARY, mem_alloc(64)); mem_w8(mem_r32(K_SUMMARY) + 60, 0);
    const bool of_files = files_best_there();           /* (the simulator has no record of its own) */
    for (u32 id = 0; id < 59; ++id) if (mem_r8(mem_r32(G_SCENE) + 3340 + id)) {
        u32 summary = mem_r32(K_SUMMARY); mem_w8(summary + mem_r8(summary + 60), id);
        summary = mem_r32(K_SUMMARY); mem_w8(summary + 60, mem_r8(summary + 60) + 1);
    }
    u32 summary = mem_r32(K_SUMMARY);
    if (!of_files || !mem_r8(summary + 60)) {                                    /* the mission to come */
        mem_w8(summary + mem_r8(summary + 60), mem_r8(mem_r32(G_SCENE) + 908));
        summary = mem_r32(K_SUMMARY); mem_w8(summary + 60, mem_r8(summary + 60) + 1);
    }
    mem_w8(mem_r32(K_SUMMARY) + 61, 0);
    for (u32 i = 0; i < 64; ++i) if (mem_r8(stats + 24 + i) == 1) {
        summary = mem_r32(K_SUMMARY); mem_w8(summary + 61, mem_r8(summary + 61) + 1);
    }
    mem_w8(mem_r32(K_SUMMARY) + 62, 0);
    for (u32 i = 0; i < 16; ++i) if (mem_r8(stats + 88 + i) == 1) {
        summary = mem_r32(K_SUMMARY); mem_w8(summary + 62, mem_r8(summary + 62) + 1);
    }
    summary = mem_r32(K_SUMMARY); mem_w8(summary + 63, mem_r8(summary + 60) - 1);
    summary = mem_r32(K_SUMMARY);
    const u32 image = o2_brief_kind(mem_r8(summary + mem_r8(summary + 63)));
    const u32 tim = mem_r32(mem_r32(mem_r32(K_MENU) + 476) + 4 * image);
    mem_w32(FRAME_AT(frame, 16), 1); o2_upload_tim_positioned(tim, 960, 256, 768, 1);
    const u32 dialog = mem_r32(K_DIALOG); mem_w8(dialog + 1, mem_r8(dialog + 1) + 1);
    o2_entry_reset(2, 17); o2_entry_reset(2, 18); o2_group_set(2, 0x60000);
    summary = mem_r32(K_SUMMARY);
    const u32 id = mem_r8(summary + mem_r8(summary + 63));
    o2_flag(50, mem_r8(mem_r32(G_SCENE) + 3340 + id));
    o2_flag(51, level_shown(mem_r8(mem_r32(G_SCENE) + 916)));
    o2_flag(53, mem_r8(mem_r32(G_SCENE) + 2397));
}

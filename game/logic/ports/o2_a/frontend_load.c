/*
 * ports/o2_a/frontend_load.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_a/frontend_load.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_MENU (0x80112DC4u)
#define K_LOADER (0x800BCE50u)

#define K_RECORD_SLOT (96)
#define K_LOAD_STAGE (454)
#define K_LOAD_BUFFER (264)

void o2_frontend_record_request(u32 record, bool retainBuffer)
{
    const u32 loader = mem_r32(K_LOADER);
    mem_w32(loader + K_RECORD_SLOT, record);
    const u32 buffer = mem_alloc(records_size(loader + K_RECORD_SLOT, 1));
    if (retainBuffer) mem_w32(mem_r32(K_MENU) + K_LOAD_BUFFER, buffer);
    mem_w32(mem_r32(G_SCENE) + 68, 1);
    request_records(mem_r32(K_LOADER) + K_RECORD_SLOT, 1, buffer, 0x8009B904u);
    const u32 menu = mem_r32(K_MENU);
    mem_w16(menu + K_LOAD_STAGE, mem_r16(menu + K_LOAD_STAGE) + 1);
}

/* 800CE75C */
void o2_frontend_archive_first(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_frontend_record_request(121, true);
}

/* 800CE894 */
void o2_frontend_archive_second(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_frontend_record_request(122, true);
}

/* 800CE9E4 */
void o2_frontend_archive_third(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_frontend_record_request(123, false);
}

/* 800D1418 */
void o2_frontend_archive_fourth(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_frontend_record_request(124, false);
}

/* 800D14D0 */
void o2_frontend_archive_fifth(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_frontend_record_request(125, false);
}

/* 800CEAFC */
void o2_dialog_load_base(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(0x80112DDCu, mem_alloc(324));
    o2_frontend_record_request(115, false);
}

/* 800CEC70 */
void o2_dialog_load_extra(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w32(0x80112DDCu, mem_alloc(324));
    o2_frontend_record_request(125, false);
}

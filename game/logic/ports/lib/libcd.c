/*
 * ports/lib/libcd.c - translated from upstream AC3-decomp engine/sim/game/ports/lib/libcd.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_CD_DEBUG (0x800B6264u)

#define K_CD_STATUS (0x800B6268u)

#define K_CD_STATUS2 (0x800B626Cu)

#define K_CD_SHELL_OPENS (0x800B6270u)

#define K_CD_MODE (0x800B6278u)

#define K_CD_LAST_COM (0x800B6279u)

#define K_SYNC_CALLBACK (0x800B625Cu)
#define K_READY_CALLBACK (0x800B6260u)

#define K_READ_CALLBACK (0x800B61C4u)

#define K_READ_MODE (0x800B61C8u)

#define K_COM_SYNCS (0x800B6320u)

#define K_COM_STATUS (0x800B6420u)

#define K_REG_INDEX (0x800B6520u)

#define K_REG_RESPONSE (0x800B6524u)

#define K_REG_ENABLE (0x800B6528u)

#define K_REG_FLAGS (0x800B652Cu)

#define K_SYNC_STATUS (0x800B6538u)

#define K_READY_STATUS (0x800B6539u)

#define K_END_STATUS (0x800B653Au)

#define K_SYNC_RESULT (0x800C7EC0u)
#define K_READY_RESULT (0x800C7EC8u)
#define K_END_RESULT (0x800C7ED0u)

#define K_STATUS_ERRORS (0x1Du)

#define K_STATUS_SHELL_OPEN (0x10u)

#define K_INTR_NONE (0)
#define K_INTR_ACK (1)
#define K_INTR_SYNC (2)
#define K_INTR_READY (4)
#define K_INTR_ERROR (6)

#define K_CDL_DATA_READY (1)
#define K_CDL_COMPLETE (2)
#define K_CDL_ACKNOWLEDGE (3)
#define K_CDL_DATA_END (4)
#define K_CDL_DISK_ERROR (5)

#define K_SECTOR (0x800C9AF8u)

#define K_SECTOR_SIZE (0x800u)

#define K_DIRS (0x800C84F8u)

#define K_DIR_SIZE (44u)
#define K_DIR_MAX (128u)

#define K_DIR_PARENT (4)
#define K_DIR_EXTENT (8)
#define K_DIR_NAME (12)

#define K_FILES (0x800C7EF8u)

#define K_FILE_SIZE (24u)
#define K_FILE_MAX (64u)

#define K_FILE_BYTES (4)
#define K_FILE_NAME (8)

#define K_CACHED_DIR (0x800B6574u)

#define K_ISO_ID (0x80024EDCu)

#define K_DOT_NAME (0x80024FCCu)
#define K_DOT_DOT_NAME (0x80024FD0u)

#define K_READ (0x800B6584u)

#define K_READ_SECTORS (K_READ + 0x00)

#define K_READ_BUFFER (K_READ + 0x04)

#define K_READ_CURSOR (K_READ + 0x08)

#define K_READ_MODE_BYTE (K_READ + 0x0C)

#define K_READ_WORDS (K_READ + 0x10)

#define K_READ_LEFT (K_READ + 0x14)

#define K_READ_TICK (K_READ + 0x18)

#define K_READ_START (K_READ + 0x1C)

#define K_READ_LBA (K_READ + 0x20)

#define K_READ_DONE (K_READ + 0x24)

#define K_READ_SAVED_SYNC (K_READ + 0x28)
#define K_READ_SAVED_READY (K_READ + 0x2C)
#define K_READ_SAVED_DATA (K_READ + 0x30)

#define K_READ_RESULT (K_READ + 0x34)

#define K_READ_TIMEOUT (0x4B0)

#define K_CD_READ_SYNC_DONE_FN (0x800A5598u)
#define K_CD_READ_READY_FN (0x800A55CCu)
#define K_CD_READ_DATA_FN (0x800A5840u)

#define K_CDL_NOP (1)
#define K_CDL_SETLOC (2)
#define K_CDL_READ_N (6)
#define K_CDL_PAUSE (9)
#define K_CDL_SETMODE (14)

/* 800A2DE8 */
u32 cd_init_try(void)
{
    
    GUEST_FRAME(f, 0x18);
    return 1;
}

u32 cd_deliver(u32 fn, u32 spec)
{
    
    GUEST_FRAME(f, 0x18);
    psx_deliver_event_hw(0xF0000003u, spec);
    return 0;
}

/* 800A2EA8 */
u32 cd_status(void)
{
    
    return mem_r8(K_CD_STATUS);
}

/* 800A2EB8 */
u32 cd_mode(void)
{
    
    return mem_r8(K_CD_MODE);
}

/* 800A2EC8 */
u32 cd_last_com(void)
{
    
    return mem_r8(K_CD_LAST_COM);
}

/* 800A2F70 */
u32 cd_set_debug(u32 level)
{
    
    const u32 old = mem_r32(K_CD_DEBUG);
    mem_w32(K_CD_DEBUG, level);
    return old;
}

/* 800A5F38 */
u32 cd_read_callback(u32 fn)
{
    
    const u32 old = mem_r32(K_READ_CALLBACK);
    mem_w32(K_READ_CALLBACK, fn);
    return old;
}

/* 800A5F4C */
u32 cd_read_mode(u32 mode)
{
    
    const u32 old = mem_r32(K_READ_MODE);
    mem_w32(K_READ_MODE, mode);
    return old;
}

/* 800A34B8 */
u32 cd_getintr(void)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 irq = FRAME_AT(f, 0x10), res = FRAME_AT(f, 0x18);
    mem_w8(mem_r32(K_REG_INDEX), 1);
    const u32 flags = mem_r32(K_REG_FLAGS);
    mem_w8(irq, mem_r8(flags) & 7u);
    if (!mem_r8(irq)) return K_INTR_NONE;
    while (mem_r8(irq) != (mem_r8(flags) & 7u)) mem_w8(irq, mem_r8(flags) & 7u);
    u32 n = 0;
    while (n < 8 && (mem_r8(mem_r32(K_REG_INDEX)) & 0x20u)) {
        mem_w8(res + n, mem_r8(mem_r32(K_REG_RESPONSE)));
        ++n;
    }
    for (u32 k = n; k < 8; ++k) mem_w8(res + k, 0);
    mem_w8(mem_r32(K_REG_INDEX), 1);
    mem_w8(mem_r32(K_REG_FLAGS), 7);
    mem_w8(mem_r32(K_REG_ENABLE), 7);

    u32 errors = 0;
    if (mem_r8(irq) != K_CDL_ACKNOWLEDGE || mem_r32(K_COM_STATUS + 4 * mem_r8(K_CD_LAST_COM))) {
        if (!(mem_r32(K_CD_STATUS) & K_STATUS_SHELL_OPEN) && (mem_r8(res) & K_STATUS_SHELL_OPEN))
            mem_w32(K_CD_SHELL_OPENS, mem_r32(K_CD_SHELL_OPENS) + 1);
        const u32 status = mem_r8(res), second = mem_r8(res + 1);
        errors = status & K_STATUS_ERRORS;
        mem_w32(K_CD_STATUS, status);
        mem_w32(K_CD_STATUS2, second);
    }
    void keep(u32 dst) { mem_copy(dst, res, 8); }
    switch (mem_r8(irq)) {
    case K_CDL_ACKNOWLEDGE:
        if (errors) {
            mem_w8(K_SYNC_STATUS, K_CDL_DISK_ERROR);
            keep(K_SYNC_RESULT);
            return K_INTR_SYNC;
        }
        if (mem_r32(K_COM_SYNCS + 4 * mem_r8(K_CD_LAST_COM))) {
            mem_w8(K_SYNC_STATUS, K_CDL_ACKNOWLEDGE);
            keep(K_SYNC_RESULT);
            return K_INTR_ACK;
        }
        mem_w8(K_SYNC_STATUS, K_CDL_COMPLETE);
        keep(K_SYNC_RESULT);
        return K_INTR_SYNC;
    case K_CDL_COMPLETE:
        mem_w8(K_SYNC_STATUS, errors ? K_CDL_DISK_ERROR : K_CDL_COMPLETE);
        keep(K_SYNC_RESULT);
        return K_INTR_SYNC;
    case K_CDL_DATA_READY:
        if (errors && n == 1) errors = 0;
        mem_w8(K_READY_STATUS, errors ? K_CDL_DISK_ERROR : K_CDL_DATA_READY);
        keep(K_READY_RESULT);
        mem_w8(mem_r32(K_REG_INDEX), 0);
        mem_w8(mem_r32(K_REG_FLAGS), 0);
        return K_INTR_READY;
    case K_CDL_DATA_END:
        mem_w8(K_END_STATUS, K_CDL_DATA_END);
        mem_w8(K_READY_STATUS, mem_r8(K_END_STATUS));
        keep(K_END_RESULT);
        keep(K_READY_RESULT);
        return K_INTR_READY;
    case K_CDL_DISK_ERROR:
        mem_w8(K_READY_STATUS, K_CDL_DISK_ERROR);
        mem_w8(K_SYNC_STATUS, mem_r8(K_READY_STATUS));
        keep(K_SYNC_RESULT);
        keep(K_READY_RESULT);
        return K_INTR_ERROR;
    default:
        return K_INTR_NONE;
    }
}

/* 800A4B48 */
u32 cd_intr(void)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 index = mem_r8(mem_r32(K_REG_INDEX)) & 3u;
    for (;;) {
        const u32 got = cd_getintr();
        if (!got) break;
        if (got & K_INTR_READY)
            { const u32 cb = mem_r32(K_READY_CALLBACK); if (cb) lib_call(cb, mem_r8(K_READY_STATUS), K_READY_RESULT, 0, 0); }
        if (got & K_INTR_SYNC)
            { const u32 cb = mem_r32(K_SYNC_CALLBACK); if (cb) lib_call(cb, mem_r8(K_SYNC_STATUS), K_SYNC_RESULT, 0, 0); }
    }
    const u32 reg = mem_r32(K_REG_INDEX);
    mem_w8(reg, index);
    return reg;
}

/* 800A4F00 */
u32 cd_name_equal(u32 a, u32 b)
{
    
    GUEST_FRAME(f, 0x18);
    return libc_strncmp(a, b, 12) == 0 ? 1u : 0u;
}

/* 800A5524 */
u32 cd_read_sectors(u32 sectors, u32 lba, u32 dst)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 pos = FRAME_AT(f, 0x10);
    psx_cd_int_to_pos(((s32)(lba)), pos);
    psx_cd_control(K_CDL_SETLOC, pos, 0);
    psx_cd_read(sectors, dst, 0x80);
    return psx_cd_read_sync(0, 0) == 0 ? 1u : 0u;
}

/* 800A4F20 */
u32 cd_newmedia(void)
{
    
    GUEST_FRAME(f, 0x40);
    if (cd_read_sectors(1, 16, K_SECTOR) != 1) return 0;
    if (libc_strncmp(K_SECTOR + 1, K_ISO_ID, 5) != 0) return 0;
    const u32 path_table = FRAME_AT(f, 0x18);
    mem_copy(path_table, K_SECTOR + 0x8C, 4);
    if (cd_read_sectors(1, mem_r32(path_table), K_SECTOR) != 1) return 0;
    u32 n = 0;
    for (u32 rec = K_SECTOR; rec < K_SECTOR + K_SECTOR_SIZE && mem_r8(rec);) {
        const u32 dir = K_DIRS + K_DIR_SIZE * n;
        mem_copy(dir + K_DIR_EXTENT, rec + 2, 4);
        const u32 parent = mem_r8(rec + 6);
        mem_w32(dir, n + 1);
        mem_w32(dir + K_DIR_PARENT, parent);
        mem_copy(dir + K_DIR_NAME, rec + 8, mem_r8(rec));
        mem_w8(dir + K_DIR_NAME + mem_r8(rec), 0);
        const u32 length = mem_r8(rec);
        rec += length + (length & 1u) + 8;
        if (++n >= K_DIR_MAX) break;
    }
    if (n < K_DIR_MAX) mem_w32(K_DIRS + K_DIR_SIZE * n + K_DIR_PARENT, 0);
    mem_w32(K_CACHED_DIR, 0);
    return 1;
}

/* 800A51E4 */
s32 cd_searchdir(u32 parent, u32 name)
{
    
    GUEST_FRAME(f, 0x28);
    for (u32 i = 0; i < K_DIR_MAX; ++i) {
        const u32 dir = K_DIRS + K_DIR_SIZE * i;
        const u32 p = mem_r32(dir + K_DIR_PARENT);
        if (!p) return -1;
        if (p == parent && libc_strcmp(name, dir + K_DIR_NAME) == 0) return ((s32)(i + 1));
    }
    return -1;
}

/* 800A5288 */
s32 cd_cachefile(u32 dir)
{
    
    GUEST_FRAME(f, 0x40);
    if (dir == mem_r32(K_CACHED_DIR)) return 1;
    if (cd_read_sectors(1, mem_r32(K_DIRS + K_DIR_SIZE * (dir - 1) + K_DIR_EXTENT), K_SECTOR) != 1) return -1;
    const u32 extent = FRAME_AT(f, 0x18);
    u32 n = 0;
    for (u32 rec = K_SECTOR; rec < K_SECTOR + K_SECTOR_SIZE && mem_r8(rec);) {
        const u32 file = K_FILES + K_FILE_SIZE * n;
        mem_copy(extent, rec + 2, 4);
        psx_cd_int_to_pos(mem_r32s(extent), file);
        mem_copy(file + K_FILE_BYTES, rec + 10, 4);
        if (n == 0) {
            mem_w16(K_FILES + K_FILE_NAME, mem_r16(K_DOT_NAME));
        } else if (n == 1) {
            const u32 dots = mem_r16(K_DOT_DOT_NAME), end = mem_r8(K_DOT_DOT_NAME + 2);
            mem_w16(K_FILES + K_FILE_SIZE + K_FILE_NAME, dots);
            mem_w8(K_FILES + K_FILE_SIZE + K_FILE_NAME + 2, end);
        } else {
            mem_copy(file + K_FILE_NAME, rec + 0x21, mem_r8(rec + 0x20));
            mem_w8(file + K_FILE_NAME + mem_r8(rec + 0x20), 0);
        }
        rec += mem_r8(rec);
        if (++n >= K_FILE_MAX) break;
    }
    mem_w32(K_CACHED_DIR, dir);
    if (n < K_FILE_MAX) mem_w8(K_FILES + K_FILE_SIZE * n + K_FILE_NAME, 0);
    return 1;
}

void cdread_finish(bool from_ready, u32 result)
{
    psx_cd_ready_callback(mem_r32(K_READ_SAVED_READY));
    if (mem_r32(K_READ_MODE) & 1u) psx_cd_data_callback(mem_r32(K_READ_SAVED_DATA));
    psx_cd_sync_callback(K_CD_READ_SYNC_DONE_FN);
    psx_cd_control_f(K_CDL_PAUSE, 0);
    const u32 callback = mem_r32(K_READ_CALLBACK);
    mem_w32(K_READ_DONE, 1);
    if (!callback) return;
    if (from_ready) lib_call(callback, mem_r32(K_READ_LEFT) != 0 ? K_CDL_DISK_ERROR : K_CDL_COMPLETE, result, 0, 0);
    else lib_call(callback, K_CDL_COMPLETE, mem_r32(K_READ_RESULT), 0, 0);
}

/* 800A5598 */
u32 cdread_pause_done(void)
{
    
    GUEST_FRAME(f, 0x18);
    const u32 v = psx_cd_sync_callback(mem_r32(K_READ_SAVED_SYNC));
    mem_w32(K_READ_DONE, 0);
    return v;
}

/* 800A55CC */
void cdread_ready(u32 intr, u32 result)
{
    
    GUEST_FRAME(f, 0x30);
    const u32 header = FRAME_AT(f, 0x10);
    mem_w32(K_READ_RESULT, result);
    if ((intr & 0xFFu) != K_CDL_DATA_READY) {
        mem_w32(K_READ_LEFT, 0xFFFFFFFFu);
    } else if (mem_r32s(K_READ_LEFT) > 0) {
        if (mem_r32(K_READ_WORDS) == 0x200u) {
            if (mem_r32(K_READ_MODE) & 1u) {
                psx_cd_data_callback(0);
                psx_cd_get_sector(header, 3);
                psx_cd_data_callback(K_CD_READ_DATA_FN);
            } else {
                psx_cd_get_sector(header, 3);
            }
            if (psx_cd_pos_to_int(header) != mem_r32s(K_READ_LBA)) mem_w32(K_READ_LEFT, 0xFFFFFFFFu);
        }
        psx_cd_get_sector(mem_r32(K_READ_CURSOR), mem_r32(K_READ_WORDS));
        if (!(mem_r32(K_READ_MODE) & 1u)) {
            mem_w32(K_READ_CURSOR, mem_r32(K_READ_CURSOR) + (mem_r32(K_READ_WORDS) << 2));
            mem_w32(K_READ_LEFT, mem_r32(K_READ_LEFT) - 1);
            mem_w32(K_READ_LBA, mem_r32(K_READ_LBA) + 1);
        }
    }
    mem_w32(K_READ_TICK, psx_vsync(-1));
    if (mem_r32s(K_READ_LEFT) < 0) cdread_start(1);
    if (mem_r32s(K_READ_START) + K_READ_TIMEOUT < ((s32)(psx_vsync(-1)))) mem_w32(K_READ_LEFT, 0xFFFFFFFFu);
    if (mem_r32(K_READ_LEFT) != 0 && !(mem_r32s(K_READ_START) + K_READ_TIMEOUT < ((s32)(psx_vsync(-1))))) return;
    cdread_finish(true, result);
}

/* 800A5840 */
void cdread_data(void)
{
    
    GUEST_FRAME(f, 0x18);
    mem_w32(K_READ_CURSOR, mem_r32(K_READ_CURSOR) + (mem_r32(K_READ_WORDS) << 2));
    mem_w32(K_READ_LEFT, mem_r32(K_READ_LEFT) - 1);
    mem_w32(K_READ_LBA, mem_r32(K_READ_LBA) + 1);
    if (mem_r32(K_READ_LEFT) == 0) cdread_finish(false, 0);
}

/* 800A5910 */
s32 cdread_start(u32 retry)
{
    
    GUEST_FRAME(f, 0x28);
    const u32 mode_byte = FRAME_AT(f, 0x10);
    psx_cd_sync_callback(0);
    psx_cd_ready_callback(0);
    if (mem_r32(K_READ_MODE) & 1u) psx_cd_data_callback(0);
    if (cd_status() & K_STATUS_SHELL_OPEN) {
        (void)(psx_vsync(-1) & 0x3Fu);
        psx_cd_control_f(K_CDL_NOP, 0);
        mem_w32(K_READ_START, psx_vsync(-1));
        mem_w32(K_READ_LEFT, 0xFFFFFFFFu);
        return mem_r32s(K_READ_LEFT);
    }
    bool ok = true;
    if (retry) {
        psx_cd_control(K_CDL_PAUSE, 0, 0);
        ok = psx_cd_control(K_CDL_SETLOC, 0, 0) != 0;
    }
    if (ok) {
        const u32 mode = mem_r32(K_READ_MODE_BYTE);
        mem_w8(mode_byte, mode);
        if ((mode & 0xFFu) != cd_mode() || retry) ok = psx_cd_control(K_CDL_SETMODE, mode_byte, 0) != 0;
    }
    if (!ok) {
        mem_w32(K_READ_LEFT, 0xFFFFFFFFu);
        return mem_r32s(K_READ_LEFT);
    }
    mem_w32(K_READ_LBA, ((u32)(psx_cd_pos_to_int(0))));
    psx_cd_ready_callback(K_CD_READ_READY_FN);
    if (mem_r32(K_READ_MODE) & 1u) psx_cd_data_callback(K_CD_READ_DATA_FN);
    mem_w32(K_READ_CURSOR, mem_r32(K_READ_BUFFER));
    psx_cd_control_f(K_CDL_READ_N, 0);
    mem_w32(K_READ_LEFT, mem_r32(K_READ_SECTORS));
    mem_w32(K_READ_TICK, psx_vsync(-1));
    return mem_r32s(K_READ_LEFT);
}

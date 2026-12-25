/*
 * ports/o2_c/voice_control.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_c/voice_control.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_VOICE (0x80112E0Cu)

#define K_FLAGS (0)
#define K_CURRENT (4)
#define K_REQUESTED (8)
#define K_SCRIPT (0x1018)

/* Nothing plays and nothing is to: whoever leaves a page that played says so.
 * The game's Music Player does not, which nobody could see, as nothing led to
 * it: the simulator's hangar asks here in every picture (o2_selector_tick) and
 * then had its last song, or Linkage, again, in the way of the aircraft that
 * were to be read. */
void o2_voice_forget(void)
{
    const u32 voice = mem_r32(K_VOICE);
    mem_w32(voice + K_FLAGS, 0); mem_w32(voice + K_CURRENT, 0); mem_w32(voice + K_REQUESTED, 0);
}

/* 800F7524 */
u32 o2_voice_control(u32 action, u32 index)
{
    
    GUEST_FRAME(frame, 40);
    const u32 pending = cd_pending(1);
    mem_w32(mem_r32(K_VOICE) + K_REQUESTED, index);
    switch (action) {
    case 1:
        if (!pending) {
            const u32 entry = mem_r32(mem_r32(K_VOICE) + K_SCRIPT) + 12 * index;
            cd_request_stream(entry, 1, 0);
            const u32 voice = mem_r32(K_VOICE);
            mem_w32(voice + K_CURRENT, mem_r32(voice + K_REQUESTED));
            mem_w32(voice + K_FLAGS, mem_r32(voice + K_FLAGS) | 1u);
        }
        break;
    case 2:
        cd_pause((mem_r32(mem_r32(K_VOICE) + K_FLAGS) & 2u) ? 0 : 1);
        break;
    case 3:
        cd_cancel_streams();
        mem_w32(mem_r32(K_VOICE) + K_FLAGS, mem_r32(mem_r32(K_VOICE) + K_FLAGS) & ~3u);
        break;
    default: break;
    }
    const u32 voice = mem_r32(K_VOICE);
    if (mem_r32(voice + K_CURRENT) == mem_r32(voice + K_REQUESTED)) {
        if (pending) return ((s32)(pending)) < 2 ? 1 : 0;
        if (!(mem_r32(voice + K_FLAGS) & 1u)) return 1;
    }
    if (((s32)(pending)) >= 2) return 0x800C0000u;
    const u32 blocked = mem_r32(mem_r32(G_SCENE) + 0x128) & 12u;
    if (blocked || action) return blocked;
    cd_cancel_streams();
    const u32 entry = mem_r32(mem_r32(K_VOICE) + K_SCRIPT) + 12 * mem_r32(mem_r32(K_VOICE) + K_REQUESTED);
    cd_request_stream(entry, 1, 0);
    const u32 current = mem_r32(K_VOICE);
    mem_w32(current + K_CURRENT, mem_r32(current + K_REQUESTED));
    const u32 flags = (mem_r32(current + K_FLAGS) | 1u) & ~2u;
    mem_w32(current + K_FLAGS, flags);
    return flags;
}

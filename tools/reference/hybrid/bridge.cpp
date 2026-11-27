// Host bridge between AC3ext's native C game (game/) and upstream AC3-decomp.
//
// While the C port is in progress, the functions in game/pending.h, the
// hardware services in game/core/hw.h and the memory slow path are provided
// here by calling the upstream C++ implementation and its PS1 machine model.
// Both sides share one guest RAM, scratchpad and GTE; the little state that
// lives outside RAM (stack pointer, current phase and its result, carried
// registers) is copied across at every call (Sync).
//
// Built with -fno-access-control: upstream keeps most Game members private.
#include "machine/machine.hpp"
#include "sim/game/game.hpp"
#include "sim/memory.hpp"

#include <cstring>

extern "C" {
#include "core/hw.h"
#include "core/mem.h"
#include "core/state.h"
#include "pending.h"
}

namespace {
ac3::sim::Game *g_up;
ac3::sim::Memory *g_up_memory;

struct Sync {
    Sync()
    {
        g_up->sp = g_ac3.sp;
        g_up->part_target = g_ac3.phase_fn;
        g_up->phase_result = g_ac3.phase_result;
        g_up->reg_s0 = g_ac3.saved_s0;
        g_up->reg_ra = g_ac3.saved_ra;
        g_up->reg_s4 = g_ac3.saved_s4;
        std::memcpy(g_up->cop0, g_ac3.cop0, sizeof g_ac3.cop0);
    }
    ~Sync()
    {
        g_ac3.sp = g_up->sp;
        g_ac3.phase_fn = g_up->part_target;
        g_ac3.phase_result = g_up->phase_result;
        g_ac3.saved_s0 = g_up->reg_s0;
        g_ac3.saved_ra = g_up->reg_ra;
        g_ac3.saved_s4 = g_up->reg_s4;
        std::memcpy(g_ac3.cop0, g_up->cop0, sizeof g_ac3.cop0);
    }
};
}  // namespace

void bridge_attach(ac3::sim::Game *game, ac3::sim::Memory *memory)
{
    g_up = game;
    g_up_memory = memory;
    g_mem_ram = memory->ram();
    g_mem_scratch = memory->scratch();
    // Hand upstream's current state to the C side.
    g_ac3.sp = game->sp;
    g_ac3.phase_fn = game->part_target;
}

extern "C" {

// ---- memory slow path: extended area, I/O range, faults ------------------
u32 mem_slow_read(u32 addr, u32 size)
{
    return size == 4 ? g_up_memory->r32(addr) : size == 2 ? g_up_memory->r16(addr) : g_up_memory->r8(addr);
}
void mem_slow_write(u32 addr, u32 value, u32 size)
{
    if (size == 4) g_up_memory->w32(addr, value);
    else if (size == 2) g_up_memory->w16(addr, value);
    else g_up_memory->w8(addr, value);
}

// ---- hardware services (core/hw.h) -----------------------------------------
// Hardware calls can run guest callbacks (VSync handlers) on upstream's side.
u32  psx_vsync(s32 mode)        { Sync s; return g_up->hw->vsync(mode); }
void psx_set_disp_mask(u32 on)  { Sync s; g_up->hw->set_disp_mask(on); }
void psx_put_disp_env(u32 env)  { Sync s; g_up->hw->put_disp_env(env); }
void psx_put_draw_env(u32 env)  { Sync s; g_up->hw->put_draw_env(env); }
void psx_draw_otag(u32 ot)      { Sync s; g_up->hw->draw_otag(ot); }
u32  psx_get_rcnt(u32 spec)     { Sync s; return g_up->hw->get_rcnt(spec); }

// ---- functions not yet ported (pending.h) -----------------------------------
void flow_init(void)                          { Sync s; g_up->flow_init(); }
void kcd_pump(void)                           { Sync s; g_up->kcd_pump(); }
void pad_poll(void)                           { Sync s; g_up->pad_poll(); }
void input_map(u32 pad, u32 input, u32 config){ Sync s; g_up->input_map(pad, input, config); }
void sound_driver_tick(void)                  { Sync s; g_up->sound_driver(); }
u32  overlay_load_begin(u32 overlay, u32 arg) { Sync s; return g_up->overlay_load_begin(overlay, arg); }
u32  overlay_load_poll(void)                  { Sync s; return g_up->overlay_load_poll(); }
u32  mission_init(void)                       { Sync s; return g_up->mission_init(); }
u32  loading_frame(void)                      { Sync s; return g_up->loading_frame(); }
u32  request_mission(void)                    { Sync s; return g_up->request_mission(); }
u32  unpack_mission(void)                     { Sync s; return g_up->unpack_mission(); }
u32  request_briefing(void)                   { Sync s; return g_up->request_briefing(); }
u32  unpack_briefing(void)                    { Sync s; return g_up->unpack_briefing(); }
u32  gmv_phase(u32 fn)                        { Sync s; return g_up->run_gmv_phase(fn); }
u32  flight_phase_frame(u32 fn)               { Sync s; return g_up->flight_phase_frame(fn); }
u32  title_phase(u32 fn)                      { Sync s; return g_up->run_title_phase(fn); }
u32  menu_phase(u32 fn)                       { Sync s; return g_up->run_o2_phase(fn); }
bool ports_phase(u32 fn, bool run)            { Sync s; return g_up->port_phase(fn, run); }
bool upstream_call_address(u32 fn, u32 *result)
{
    Sync s;
    u32 out = 0;
    const bool ok = g_up->call_address(fn, 0, 0, 0, 0, out);
    *result = out;
    return ok;
}

}  // extern "C"

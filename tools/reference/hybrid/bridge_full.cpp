// Host bridge for the all-C game: AC3ext's game/ runs every game function;
// upstream AC3-decomp provides only the PS1 machine model (GPU, SPU, CD,
// MDEC, pads, cards: the PsyQ-level services in hw_bridge.inc), its GTE, and
// guest memory outside RAM. Used to check the C game against upstream's own
// game code (ac3ref) field by field.
#include <array>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include <vector>
// The CD check reads upstream's disc layer (merged discs, translation
// overlays), which upstream keeps private; host test tooling only.
#define private public
#include "machine/machine.hpp"
#undef private
#include "vfs/iso9660.hpp"
#include "sim/gte.hpp"
#include "sim/memory.hpp"

#include <string>

extern "C" {
#include "ac3/types.h"
}

namespace {
ac3::machine::Machine *g_machine;
ac3::sim::Gte *g_gte;
ac3::sim::Memory *g_memory;
}

void full_attach(ac3::machine::Machine *machine, ac3::sim::Gte *gte, ac3::sim::Memory *memory)
{
    g_machine = machine;
    g_gte = gte;
    g_memory = memory;
}

extern "C" {
struct gte_exact { float sx, sy, vz, vx, vy; bool ok; } g_gte_exact_fifo[3];

#ifndef AC3_OWN_GTE   /* else game/platform/gte.c */
u32  gte_mfc2(u32 reg)            { return g_gte->mfc2(reg); }
void gte_mtc2(u32 reg, u32 value) { g_gte->mtc2(reg, value); }
u32  gte_cfc2(u32 reg)            { return g_gte->cfc2(reg); }
void gte_ctc2(u32 reg, u32 value) { g_gte->ctc2(reg, value); }
void gte_op(u32 command)          { g_gte->op(command); }
#endif

u32 mem_slow_read(u32 addr, u32 size)
{
    return size == 4 ? g_memory->r32(addr) : size == 2 ? g_memory->r16(addr) : g_memory->r8(addr);
}
void mem_slow_write(u32 addr, u32 value, u32 size)
{
    if (size == 4) g_memory->w32(addr, value);
    else if (size == 2) g_memory->w16(addr, value);
    else g_memory->w8(addr, value);
}
void mem_extend(void) { g_memory->extend(); }

#include "hw_bridge.inc"

#ifdef AC3_OWN_MACHINE
/* game/platform/machine.c runs the core services; upstream's devices stay
 * behind the dev_* interface until each is ported. */
#include "platform/machine.h"

void dev_gpu_put_disp_env(u32 env) { g_machine->gpu.put_disp_env(env); }
void dev_gpu_put_draw_env(u32 env) { g_machine->gpu.put_draw_env(env); }
void dev_gpu_get_disp_env(u32 env)
{
    for (u32 i = 0; i < g_machine->gpu.cur_disp.size(); ++i) g_memory->w8(env + i, g_machine->gpu.cur_disp[i]);
}
void dev_gpu_get_draw_env(u32 env)
{
    for (u32 i = 0; i < g_machine->gpu.cur_draw.size(); ++i) g_memory->w8(env + i, g_machine->gpu.cur_draw[i]);
}
void dev_gpu_draw_otag(u32 ot) { g_machine->gpu.draw_otag(ot); }
void dev_gpu_draw_prim(u32 prim) { g_machine->gpu.draw_prim(prim); }
void dev_gpu_clear_image(u32 rect, u32 r, u32 g, u32 b) { g_machine->gpu.clear_image(rect, r, g, b); }
void dev_gpu_load_image(u32 rect, u32 src) { g_machine->gpu.load_image(rect, src); }
void dev_gpu_store_image(u32 rect, u32 dst) { g_machine->gpu.store_image(rect, dst); }
void dev_gpu_move_image(u32 rect, u32 x, u32 y) { g_machine->gpu.move_image(rect, x, y); }
void dev_gpu_reset_graph(u32 mode) { g_machine->gpu.reset_graph(mode); }
void dev_gpu_set_disp_mask(u32 on) { g_machine->gpu.set_disp_mask(on); }
#ifndef AC3_OWN_CD
void dev_cd_tick(void) { g_machine->cd.tick(); }
int  dev_cd_debt_frames(void) { return g_machine->cd.debt_frames(); }
void dev_cd_stream_ahead(void) { g_machine->cd.stream_ahead(); }
#else
/* platform/cd.c runs the drive; upstream supplies the disc (platform/disc.h). */
#include "platform/disc.h"
int disc_present(void) { return g_machine->cd.discs_[0].open(); }
int disc_read(u32 lba, u8 *out) { return g_machine->cd.read_sector_whole(lba, out); }
u32 disc_sector_count(void) { return g_machine->cd.drive_sectors(); }
int disc_find(const char *name, u32 *lba, u32 *size)
{
    const auto e = ac3::vfs::iso_find(g_machine->cd.discs_[0].disc, name);
    if (!e) return 0;
    *lba = e->lba;
    *size = e->size;
    return 1;
}
void disc_note_read(u32 lba) { g_machine->cd.pack_note_read(lba); }
u32 disc_both(void) { return g_machine->cd.both_discs(); }
void disc_follow(u32 number) { g_machine->cd.pack_follow(static_cast<int>(number)); }
#ifndef AC3_OWN_SPU
void dev_spu_cd_push(const s16 *frames, int count) { g_machine->spu.cd_push(frames, count); }
void dev_spu_cd_flush(void) { g_machine->spu.cd_flush(); }
#endif
#endif
#ifndef AC3_OWN_SPU
void dev_spu_pump(void) { g_machine->spu.pump(); }
#else
void dev_audio_submit(const s16 *frames, int count) { if (g_machine->spu.submit) g_machine->spu.submit(frames, count); }
#endif
#ifndef AC3_OWN_MDEC
void dev_mdec_in(u32 buf, u32 mode) { g_machine->mdec.in(buf, mode); }
#endif

/* The runner's hooks live on upstream's Machine; forward to them and keep
 * its field counter in step (the runner loops on machine.vblank()). */
static void host_on_vblank(u32 field)
{
    if (g_machine->on_vblank) g_machine->on_vblank(field);
}
static void host_poll_input(u32 field, struct psx_pad pads[2])
{
    g_machine->set_clock(g_psx.field, g_psx.vsync_ref);
    if (!g_machine->poll_input) return;
    for (int i = 0; i < 2; ++i) {
        ac3::machine::PadInput &p = g_machine->pads[i];
        p.connected = pads[i].connected; p.type = pads[i].type; p.buttons = pads[i].buttons;
        p.lx = pads[i].lx; p.ly = pads[i].ly; p.rx = pads[i].rx; p.ry = pads[i].ry;
    }
    g_machine->poll_input(field, g_machine->pads);
    for (int i = 0; i < 2; ++i) {
        const ac3::machine::PadInput &p = g_machine->pads[i];
        pads[i].connected = p.connected; pads[i].type = p.type; pads[i].buttons = p.buttons;
        pads[i].lx = p.lx; pads[i].ly = p.ly; pads[i].rx = p.rx; pads[i].ry = p.ry;
    }
}
static void host_on_field(void)
{
    g_machine->set_clock(g_psx.field, g_psx.vsync_ref);
    if (g_machine->on_field) g_machine->on_field();
}
static void host_on_draw(u32 ot)
{
    if (g_machine->on_draw) g_machine->on_draw(ot);
}
#endif
}

#ifdef AC3_OWN_CARD
extern "C" void card_store_set_path(int slot, const char *path, int persist);
#endif
void full_card_path(int slot, const std::string &path)
{
#ifdef AC3_OWN_CARD
    card_store_set_path(slot, path.c_str(), 1);
#else
    g_machine->card.set_path(slot, path, true);
#endif
}

void full_attach_machine()
{
#ifdef AC3_OWN_MACHINE
    psx_machine_init();
    g_psx.field = g_machine->vblank();
    g_psx.on_vblank = host_on_vblank;
    g_psx.poll_input = host_poll_input;
    g_psx.on_field = host_on_field;
    g_psx.on_draw = host_on_draw;
#ifndef AC3_OWN_CD
    g_machine->cd.deliver_event = [](u32 cls, u32 spec) { psx_deliver_event(cls, spec); };
#endif
#ifndef AC3_OWN_CARD
    g_machine->card.deliver_event = [](u32 cls, u32 spec) { psx_deliver_event(cls, spec); };
#endif
#endif
}

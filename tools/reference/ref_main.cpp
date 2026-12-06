// Headless reference runner for sal063's AC3-decomp (used with permission).
//
// Boots the upstream C++ reimplementation of Ace Combat 3 on the user's own
// disc images, with the upstream PS1 machine model as the hardware, and drives
// it with a pad script. It is the behavioural reference for AC3ext's native C
// port of the game code: the port must produce the same guest RAM, VRAM and
// audio for the same input.
//
//   ac3ref "<...> (Disc 1) (v1.1).bin" [options]
//     --fields N        stop at field (vblank) N            (default 3000)
//     --pad SCRIPT      "field:buttons[:stick],..." held from that field (hex, PS1 pad
//                       bits; stick: both sticks' vertical axis, 00 up .. FF down)
//     --tap F,STEP,B    from field F, tap buttons B every STEP fields
//     --dump DIR        write VRAM as DIR/vram_<field>.ppm ...
//     --every K         ... every K fields                  (default 300)
//     --hash FILE       per field: field, RAM hash, VRAM hash
//     --cards DIR       memory card images (card1.mcd, card2.mcd); default none
//     --wav FILE        mixed SPU output
//     --ram-dump F,PATH write guest RAM (2 MB) at field F
//
// The second disc is found by swapping "(Disc 1)" for "(Disc 2)" in the name.
// Build: tools/reference/build.sh (Linux, g++ >= 13).
//
// Built with AC3_FULL_C (tools/reference/hybrid/build_full.sh) the same runner
// drives AC3ext's native C game instead (game/): every game function runs as
// C, and upstream provides only the PS1 machine model, GTE and file system.
// Identical hashes for the same input are the test that the C game is exact.
#include "machine/machine.hpp"
#include "sim/game/game.hpp"
#include "sim/gte.hpp"
#include "sim/memory.hpp"
#include "vfs/disc_image.hpp"
#include "vfs/iso9660.hpp"

#if defined(AC3_HYBRID) || defined(AC3_FULL_C)
extern "C" {
#include "core/state.h"
#include "flow/boot.h"
#include "flow/frame.h"
#include "flow/phase.h"
u32 call_guest(u32 fn, u32 a0, u32 a1);
extern u8 *g_mem_ram, *g_mem_scratch;
}
void bridge_attach(ac3::sim::Game *game, ac3::sim::Memory *memory);
void full_attach(ac3::machine::Machine *machine, ac3::sim::Gte *gte, ac3::sim::Memory *memory);
void full_attach_machine();
void full_card_path(int slot, const std::string &path);
#endif

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace ac3;

namespace {

struct PadEvent {
    u32 field;
    u16 buttons;
    u8 stick;
};

// FNV-1a, 64-bit: stable across hosts, cheap enough to run every field.
u64 hash_bytes(const void *data, size_t size)
{
    const u8 *p = static_cast<const u8 *>(data);
    u64 h = 1469598103934665603ull;
    for (size_t i = 0; i < size; ++i) h = (h ^ p[i]) * 1099511628211ull;
    return h;
}

// VRAM (1024x512, 15-bit BGR) as a binary PPM.
void write_vram_ppm(const std::string &path, const std::vector<u16> &vram)
{
    std::FILE *f = std::fopen(path.c_str(), "wb");
    if (!f) return;
    std::fprintf(f, "P6\n1024 512\n255\n");
    std::vector<u8> row(1024 * 3);
    for (int y = 0; y < 512; ++y) {
        for (int x = 0; x < 1024; ++x) {
            const u16 c = vram[y * 1024 + x];
            row[x * 3 + 0] = static_cast<u8>((c & 31) << 3);
            row[x * 3 + 1] = static_cast<u8>(((c >> 5) & 31) << 3);
            row[x * 3 + 2] = static_cast<u8>(((c >> 10) & 31) << 3);
        }
        std::fwrite(row.data(), 1, row.size(), f);
    }
    std::fclose(f);
}

std::vector<PadEvent> parse_pad_script(const char *text)
{
    std::vector<PadEvent> events;
    for (const char *p = text; *p;) {
        char *end;
        const u32 field = static_cast<u32>(std::strtoul(p, &end, 10));
        if (*end != ':') break;
        const u16 buttons = static_cast<u16>(std::strtoul(end + 1, &end, 16));
        u8 stick = 0x80;
        if (*end == ':') stick = static_cast<u8>(std::strtoul(end + 1, &end, 16));
        events.push_back({field, buttons, stick});
        p = *end == ',' ? end + 1 : end;
        if (!*end) break;
    }
    return events;
}

}  // namespace

int main(int argc, char **argv)
{
    if (argc < 2) {
        std::fprintf(stderr, "usage: ac3ref <disc 1 image> [--fields N] [--pad S] [--tap F,STEP,B] "
                             "[--dump DIR] [--every K] [--hash FILE] [--cards DIR] [--wav FILE]\n");
        return 2;
    }
    const std::string disc = argv[1];
    u32 last_field = 3000, dump_every = 300;
    u32 tap_from = 0, tap_step = 0;
    u16 tap_buttons = 0;
    std::vector<PadEvent> pad_script;
    std::string dump_dir, hash_path, cards_dir, wav_path, ram_dump_path;
    u32 ram_dump_field = 0;
    for (int i = 2; i < argc; ++i) {
        const char *a = argv[i];
        const bool more = i + 1 < argc;
        if (!std::strcmp(a, "--fields") && more) last_field = static_cast<u32>(std::atoi(argv[++i]));
        else if (!std::strcmp(a, "--pad") && more) pad_script = parse_pad_script(argv[++i]);
        else if (!std::strcmp(a, "--tap") && more) {
            unsigned f, s, b;
            if (std::sscanf(argv[++i], "%u,%u,%x", &f, &s, &b) == 3) { tap_from = f; tap_step = s; tap_buttons = static_cast<u16>(b); }
        }
        else if (!std::strcmp(a, "--dump") && more) dump_dir = argv[++i];
        else if (!std::strcmp(a, "--every") && more) dump_every = static_cast<u32>(std::atoi(argv[++i]));
        else if (!std::strcmp(a, "--hash") && more) hash_path = argv[++i];
        else if (!std::strcmp(a, "--cards") && more) cards_dir = argv[++i];
        else if (!std::strcmp(a, "--wav") && more) wav_path = argv[++i];
        else if (!std::strcmp(a, "--ram-dump") && more) {
            const char *arg = argv[++i];
            ram_dump_field = static_cast<u32>(std::strtoul(arg, nullptr, 10));
            if (const char *comma = std::strchr(arg, ',')) ram_dump_path = comma + 1;
        }
        else { std::fprintf(stderr, "ac3ref: unknown option %s\n", a); return 2; }
    }

    sim::Memory memory;
    sim::Gte gte;
    machine::Machine machine(memory);
#ifdef AC3_FULL_C
    // Every game function is AC3ext's C; upstream is only the hardware.
    full_attach(&machine, &gte, &memory);
    full_attach_machine();
    g_mem_ram = memory.ram();
    g_mem_scratch = memory.scratch();
    machine.call_guest = [](u32 fn, u32 a0, u32 a1) { call_guest(fn, a0, a1); };
#else
    sim::Game game(memory, gte);
    game.hw = &machine;
    machine.call_guest = [&game](u32 fn, u32 a0, u32 a1) { game.call_guest(fn, a0, a1); };
#endif

    std::string error;
    if (!machine.mount(disc, {}, &error)) { std::fprintf(stderr, "ac3ref: %s\n", error.c_str()); return 1; }
    if (!cards_dir.empty()) {
#ifdef AC3_FULL_C
        full_card_path(0, cards_dir + "/card1.mcd");
        full_card_path(1, cards_dir + "/card2.mcd");
#else
        machine.card.set_path(0, cards_dir + "/card1.mcd", true);
        machine.card.set_path(1, cards_dir + "/card2.mcd", true);
#endif
    }

    // The resident executable comes straight from disc 1.
    {
        vfs::DiscImage image;
        Bytes exe;
        const auto entry = image.open(disc) ? vfs::iso_find(image, "ACE3.BIN") : std::nullopt;
#if defined(AC3_FULL_C)
        const bool loaded = entry && image.read_bytes(entry->lba, entry->size, exe) &&
                            boot_load_executable(exe.data(), static_cast<u32>(exe.size()));
#elif defined(AC3_HYBRID)
        bridge_attach(&game, &memory);
        const bool loaded = entry && image.read_bytes(entry->lba, entry->size, exe) &&
                            boot_load_executable(exe.data(), static_cast<u32>(exe.size()));
#else
        const bool loaded = entry && image.read_bytes(entry->lba, entry->size, exe) && game.load_exe(exe);
#endif
        if (!loaded) {
            std::fprintf(stderr, "ac3ref: no ACE3.BIN on %s\n", disc.c_str());
            return 1;
        }
    }

    // Pad: the script's latest line at or before this field, plus periodic taps.
    machine.poll_input = [&](u32 field, machine::PadInput pads[2]) {
        u16 held = 0;
        u8 stick = 0x80;
        for (const PadEvent &e : pad_script)
            if (field >= e.field) held = e.buttons, stick = e.stick;
        if (tap_step && field >= tap_from && (field - tap_from) % tap_step < 6) held |= tap_buttons;
        pads[0] = machine::PadInput{};
        pads[0].connected = true;
        pads[0].buttons = held;
        pads[0].ly = pads[0].ry = stick;
    };

    std::FILE *wav = wav_path.empty() ? nullptr : std::fopen(wav_path.c_str(), "wb");
    if (wav) {
        std::fseek(wav, 44, SEEK_SET);  // header written at the end, once the size is known
        machine.spu.submit = [wav](const s16 *frames, int count) { std::fwrite(frames, 4, static_cast<size_t>(count), wav); };
    }
    std::FILE *hashes = hash_path.empty() ? nullptr : std::fopen(hash_path.c_str(), "w");
    u32 last_hashed = 0, last_dumped = 0;
    machine.on_vblank = [&](u32 field) {
        if (hashes && field != last_hashed) {
            last_hashed = field;
            std::fprintf(hashes, "%u %016llx %016llx\n", field,
                         static_cast<unsigned long long>(hash_bytes(memory.ram(), sim::Memory::kRamSize)),
                         static_cast<unsigned long long>(hash_bytes(machine.gpu.vram.data(), machine.gpu.vram.size() * 2)));
        }
        if (!ram_dump_path.empty() && field == ram_dump_field) {
            if (std::FILE *f = std::fopen(ram_dump_path.c_str(), "wb")) {
                std::fwrite(memory.ram(), 1, sim::Memory::kRamSize, f);
                std::fwrite(memory.scratch(), 1, sim::Memory::kScratchSize, f);
                std::fclose(f);
            }
        }
        if (!dump_dir.empty() && dump_every && field / dump_every != last_dumped / dump_every) {
            last_dumped = field;
            write_vram_ppm(dump_dir + "/vram_" + std::to_string(field) + ".ppm", machine.gpu.vram);
        }
    };

#if defined(AC3_HYBRID) || defined(AC3_FULL_C)
    u32 phase = boot_game();
#else
    u32 phase = game.boot();
#endif
    std::printf("ac3ref: booted, field %u, first phase %08X\n", machine.vblank(), phase);
    u32 phases = 0;
    while (machine.vblank() < last_field) {
        // One game frame: run the current phase function, then the main loop
        // picks the next one from its result (as the PC player does).
        const u32 before = phase;
#if defined(AC3_HYBRID) || defined(AC3_FULL_C)
        if (!phase_run(phase)) { std::printf("ac3ref: phase %08X is not implemented\n", phase); break; }
        phase = main_loop_step(g_ac3.phase_result);
#else
        if (!game.run_phase(phase)) { std::printf("ac3ref: phase %08X is not reimplemented\n", phase); break; }
        phase = game.main_loop(game.phase_result);
#endif
        if (phase != before) std::printf("ac3ref: field %u phase %08X\n", machine.vblank(), phase);
        ++phases;
    }
    std::printf("ac3ref: stopped at field %u after %u phase steps\n", machine.vblank(), phases);

    if (wav) {
        const long end = std::ftell(wav);
        const u32 data = static_cast<u32>(end - 44);
        const u32 rate = machine::Spu::kSampleRate;
        const u8 header[44] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 2, 0,
                               0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 16, 0, 'd', 'a', 't', 'a', 0, 0, 0, 0};
        std::fseek(wav, 0, SEEK_SET);
        std::fwrite(header, 1, 44, wav);
        const u32 riff = data + 36, bytes = rate * 4;
        std::fseek(wav, 4, SEEK_SET); std::fwrite(&riff, 4, 1, wav);
        std::fseek(wav, 24, SEEK_SET); std::fwrite(&rate, 4, 1, wav); std::fwrite(&bytes, 4, 1, wav);
        std::fseek(wav, 40, SEEK_SET); std::fwrite(&data, 4, 1, wav);
        std::fclose(wav);
    }
    if (hashes) std::fclose(hashes);
    return 0;
}

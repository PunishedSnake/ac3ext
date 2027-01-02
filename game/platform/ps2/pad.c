/*
 * platform/ps2/pad.c - controllers on the PS2 through libpad (sio2man +
 * padman on the IOP).
 *
 * The controller is driven as a PS2 controller, not a PS1 pad: once a
 * DualShock 2 is found it is put in analog mode with the mode LOCKED (the
 * ANALOG button cannot drop it to digital, and nothing the game's PS1 pad
 * library asks for reaches it), pressure-sensitive buttons on, and both
 * motors set up. The game always sees a DualShock (type 0x73): the legacy
 * "analog controls switch off after taking damage" bug cannot happen.
 *
 * Each field the latest report goes to g_psx.pads (buttons in the PS1 bit
 * order, which the DualShock 2 shares; the sticks; button pressures in
 * g_pad_pressure for the game's analog throttle), and the game's motor
 * values (its PS1 actuator buffer) go to the controller's motors.
 */
#include "logic/photo.h"
#include "logic/settings.h"
#include "platform/machine.h"
#include "core/mem.h"
#include "logic/game_consts.h"
extern uint8_t g_pad_sticks[4];         /* (logic/game_vars.c) left x, y, right x, y as the pad has them */
extern uint16_t g_pad_raw;              /* and its buttons */

#include <libpad.h>
#include <stdio.h>
#include <string.h>

void rt_log(const char *fmt, ...);

static char pad_buffer[2][256] __attribute__((aligned(64)));
static int port_open[2];
/* Per port: 0 not set up, 1 analog lock sent, 2 pressure mode sent, 3 ready. */
static int port_phase[2], pending[2], attempts[2], motors[2];

/* Button pressures (0-255) of the last report, PS2 order: right, left, up,
 * down, triangle, circle, cross, square, L1, R1, L2, R2. */
u8 g_pad_pressure[2][12];

void psx_pad_actuators(int port, u8 *small, u8 *big);   /* platform/machine.c */

/* logic/settings.h: pressure of a PS1-order button on the port g_pad_port */
int g_pad_port;
u32 platform_button_pressure(u32 ps1_bit)
{
#ifdef AC3_SCRIPTED
    { extern u8 g_test_press; extern int g_test_press_2(void); return g_pad_port ? (u32)g_test_press_2() : g_test_press; }   /* (the script's pressure column) */
#endif
    static const u16 bit[12] = { PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN, PAD_TRIANGLE, PAD_CIRCLE,
                                 PAD_CROSS, PAD_SQUARE, PAD_L1, PAD_R1, PAD_L2, PAD_R2 };
    for (int i = 0; i < 12; i++)
        if (bit[i] == ps1_bit) return g_pad_pressure[g_pad_port & 1][i];
    return 255;   /* START, SELECT, L3, R3: on/off */
}

/* Opens both controller ports (padman must already be loaded). */
void ps2_pad_init(void)
{
    padInit(0);
    for (int port = 0; port < 2; port++) {
        port_open[port] = padPortOpen(port, 0, pad_buffer[port]) != 0;
        rt_log("pad: port %d %s\n", port + 1, port_open[port] ? "open" : "failed");
    }
}

/* Steps a newly found controller into locked analog + pressure mode, one
 * request at a time (padman takes them asynchronously). */
static void set_up(int port)
{
    int state = padGetReqState(port, 0);
    if (state == PAD_RSTAT_BUSY) return;
    if (pending[port]) {
        pending[port] = 0;
        if (state == PAD_RSTAT_COMPLETE) {
            if (port_phase[port] == 2) motors[port] = 1;
            port_phase[port]++;
            attempts[port] = 0;
        }
    }
    if (port_phase[port] >= 3) return;
    if (attempts[port] >= 3) {
        rt_log("pad: port %d setup stage %d unavailable\n", port + 1, port_phase[port]);
        attempts[port] = 0;
        port_phase[port]++;
        return;
    }
    int accepted = 0;
    static const char align[6] = {0, 1, -1, -1, -1, -1};
    switch (port_phase[port]) {
    case 0:
        if (padInfoMode(port, 0, PAD_MODETABLE, -1) <= 0) { port_phase[port] = 3; return; }
        accepted = padSetMainMode(port, 0, PAD_MMODE_DUALSHOCK, PAD_MMODE_LOCK);
        break;
    case 1:
        if (padInfoPressMode(port, 0) <= 0) { port_phase[port]++; return; }
        accepted = padEnterPressMode(port, 0);
        break;
    case 2:
        if (!padInfoAct(port, 0, -1, 0)) { port_phase[port]++; return; }
        accepted = padSetActAlign(port, 0, align);
        break;
    }
    attempts[port]++;
    pending[port] = accepted == 1;
}

static void read_port(int port, struct psx_pad *out)
{
    static int motor_valid[2];
    struct padButtonStatus st;
    int state = port_open[port] ? padGetState(port, 0) : PAD_STATE_DISCONN;
    if ((state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1) || padRead(port, 0, &st) == 0) {
        out->connected = 0;
        if (state == PAD_STATE_DISCONN)   /* unplugged: set it up again when it returns */
            motor_valid[port] = port_phase[port] = attempts[port] = pending[port] = motors[port] = 0;
        return;
    }
    if (state == PAD_STATE_STABLE && port_phase[port] < 3)
        set_up(port);
    out->connected = 1;
    out->buttons = (u16)(st.btns ^ 0xFFFF);
    out->type = 0x73;   /* always a DualShock to the game */
    if ((st.mode >> 4) == 7) {
        out->rx = st.rjoy_h;
        out->ry = st.rjoy_v;
        out->lx = st.ljoy_h;
        out->ly = st.ljoy_v;
    } else {
        out->rx = out->ry = out->lx = out->ly = 0x80;
    }
    if (st.mode == 0x79) {
        const u8 p[12] = { st.right_p, st.left_p, st.up_p, st.down_p, st.triangle_p, st.circle_p,
                           st.cross_p, st.square_p, st.l1_p, st.r1_p, st.l2_p, st.r2_p };
        memcpy(g_pad_pressure[port], p, sizeof p);
    } else {   /* analog-only and digital reports carry button bits */
        static const u16 bit[12] = { PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN, PAD_TRIANGLE, PAD_CIRCLE,
                                     PAD_CROSS, PAD_SQUARE, PAD_L1, PAD_R1, PAD_L2, PAD_R2 };
        for (int i = 0; i < 12; i++)
            g_pad_pressure[port][i] = (out->buttons & bit[i]) ? 255 : 0;
    }
    /* the game's motors: small on/off, big 0-255 */
    if (motors[port]) {
        u8 small, big;
        psx_pad_actuators(port, &small, &big);
        static u8 last[2][2] = { { 0xFF, 0xFF }, { 0xFF, 0xFF } };
        if (!motor_valid[port] || small != last[port][0] || big != last[port][1]) {
            char act[6] = { (char)(small ? 1 : 0), (char)big, 0, 0, 0, 0 };
            if (padSetActDirect(port, 0, act) != 1) return;
            motor_valid[port] = 1;
            last[port][0] = small;
            last[port][1] = big;
        }
    }
}

/* The platform's poll_input hook. Port 1 stays "connected" as a DualShock
 * when nothing answers, as on the PS1 model, so the game does not stop on a
 * controller warning while a USB pad adapter starts up. */
#ifdef AC3_SCRIPTED
/* Test builds (make -f Makefile.native TEST_SCRIPT=1): the same input as the
 * host check, so a PCSX2 run follows the verified path to mission 1:
 * Start through the intro and title, Circle to confirm, then Start+Circle
 * taps every 150 fields from field 1250. */
static const struct { u32 field; u16 buttons; } test_script[] = {
    { 650, 0x0008 }, { 656, 0 }, { 950, 0x2000 }, { 956, 0 },
    { 1100, 0x0008 }, { 1106, 0 }, { 2780, 0x0008 }, { 2786, 0 },
};

/* TESTPAD.TXT in the game folder replaces the built-in steps: one
 * "field buttons" pair per line (decimal field, hex PS1 buttons, active high;
 * 0008 Start, 2000 Circle, 4000 Cross, 0010 Up, 0040 Down, 0080 Left,
 * 0020 Right). Each step holds until the next. An optional third value
 * (hex) sets the left stick's vertical axis for the step (00 up .. FF down;
 * 80 centred), a fourth its horizontal axis (00 left .. FF right), a
 * fifth the pressure of every held pressure button (00..FF, default FF),
 * for flying in tests; a sixth and a seventh the right stick, across and
 * down (without them it goes up and down with the left one). A line that begins
 * with "2:" is the second pad's (from its first line on there is one). One like
 * "=1500 video_output=2" is an option changed in the field it names. */
FILE *storage_open_mode(const char *name, const char *mode);
typedef struct { u32 field; u16 buttons; u8 ly, lx, press, rx, ry; } TestStep;
static TestStep file_script[2][512];
static int file_steps[2] = { -1, -1 };
static struct { u32 field; char line[40]; } s_change[16];
static unsigned s_changes;

static TestStep s_test[2];
u8 g_test_press = 0xFF;
static const TestStep *test_step(int port, u32 field)
{
    if (file_steps[0] < 0) {
        file_steps[0] = file_steps[1] = 0;
        FILE *f = storage_open_mode("TESTPAD.TXT", "r");
        if (f) {
            char line[64];
            while (fgets(line, sizeof line, f)) {
                if (line[0] == '=') {
                    if (s_changes < 16 && sscanf(line + 1, "%u %39s", (unsigned *)&s_change[s_changes].field, s_change[s_changes].line) == 2) s_changes++;
                    continue;
                }
                const int two = line[0] == '2' && line[1] == ':';
                unsigned v[7];
                const int n = sscanf(line + 2 * two, "%u %x %x %x %x %x %x", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
                if (n < 2 || file_steps[two] >= 512) continue;
                for (int i = n; i < 7; i++) v[i] = i == 4 ? 0xFF : i == 6 && n >= 3 ? v[2] : 0x80;
                file_script[two][file_steps[two]++] = (TestStep){ v[0], (u16)v[1], (u8)v[2], (u8)v[3], (u8)v[4], (u8)v[5], (u8)v[6] };
            }
            fclose(f);
        }
    }
    for (unsigned i = 0; i < s_changes; i++)
        if (s_change[i].line[0] && s_change[i].field <= field) {
            if (settings_parse_line(s_change[i].line)) { settings_apply(); rt_log("test: field %u %s\n", (unsigned)field, s_change[i].line); }
            s_change[i].line[0] = 0;
        }
    s_test[port] = (TestStep){ 0, 0, 0x80, 0x80, 0xFF, 0x80, 0x80 };
    for (int i = 0; i < file_steps[port] && file_script[port][i].field <= field; i++) s_test[port] = file_script[port][i];
    return &s_test[port];
}
int g_test_press_2(void) { return s_test[1].press; }
static u16 test_buttons(u32 field)
{
    const u16 of_file = test_step(0, field)->buttons;
    if (file_steps[0] > 0) return of_file;
    u16 held = 0;
    for (unsigned i = 0; i < sizeof test_script / sizeof test_script[0]; i++)
        if (test_script[i].field <= field)
            held = test_script[i].buttons;
    if (field >= 1250 && (field - 1250) % 150 < 6)
        held |= 0x2008;
    return held;
}
#endif

#ifdef AC3_SCRIPTED
/* STARTPOS.TXT in the game folder: "x y z" in world units (a tile is
 * 2048, the map's centre 0; y down) where missions start the player, so a
 * scripted flight can reach any part of a map (mission_init.c). Returns
 * how many values it read (0: no file, the mission's own start). */
int test_start_pos(s32 out[3])
{
    FILE *f = storage_open_mode("STARTPOS.TXT", "r");
    if (!f) return 0;
    char line[64];
    int n = 0;
    if (fgets(line, sizeof line, f)) {
        long v[3];
        n = sscanf(line, "%ld %ld %ld", &v[0], &v[1], &v[2]);
        for (int i = 0; i < n && i < 3; ++i) out[i] = (s32)v[i];
    }
    fclose(f);
    return n < 0 ? 0 : n;
}
#endif

void ps2_pad_poll(u32 field, struct psx_pad pads[2])
{
    for (int port = 0; port < 2; port++)
        read_port(port, &pads[port]);
    /* A pad that was there and has been gone for a second is reported
     * missing, so the game shows its own controller warning and pauses.
     * Until a pad has answered once (a USB adapter starting up, PCSX2 with
     * none configured), port 1 reads as an idle DualShock as before. */
    static int seen;
    static u32 lost_at;
    if (pads[0].connected) seen = 1, lost_at = 0;
    else if (seen) {
        if (!lost_at) lost_at = field ? field : 1;
#ifndef AC3_SCRIPTED
        if (field - lost_at >= 60) return;
#endif
    }
    if (!pads[0].connected) {
        pads[0].connected = 1;
        pads[0].type = 0x73;
        pads[0].buttons = 0;
        pads[0].lx = pads[0].ly = pads[0].rx = pads[0].ry = 0x80;
    }
#ifdef AC3_SCRIPTED
    pads[0].buttons = test_buttons(field);
    const TestStep *const a = &s_test[0], *const b = test_step(1, field);
    g_test_press = a->press;
    if (a->ly != 0x80 || a->lx != 0x80 || a->rx != 0x80 || a->ry != 0x80) {
        pads[0].ly = a->ly; pads[0].lx = a->lx; pads[0].rx = a->rx; pads[0].ry = a->ry; pads[0].type = 0x73;
    }
    if (file_steps[1] > 0 && file_script[1][0].field <= field)
        pads[1] = (struct psx_pad){ .connected = 1, .type = 0x73, .buttons = b->buttons, .lx = b->lx, .ly = b->ly, .rx = b->rx, .ry = b->ry };
#endif
    g_pad_sticks[0] = pads[0].lx; g_pad_sticks[1] = pads[0].ly; g_pad_sticks[2] = pads[0].rx; g_pad_sticks[3] = pads[0].ry;
    g_pad_raw = pads[0].buttons;
}

#ifdef AC3_SCRIPTED
/* Test builds, with each VRAM dump (VRAMDUMP.TXT): the guest's 2 MB of RAM
 * as RAM_<field>.BIN, for working out the game's data formats offline
 * (tools/assets/). Game data: stays on the user's side. */
FILE *storage_open_mode(const char *name, const char *mode);
void debug_dump_ram(unsigned n)
{
    char name[32];
    snprintf(name, sizeof name, "RAM_%u.BIN", n);
    FILE *f = storage_open_mode(name, "wb");
    if (!f) return;
    const u8 *p = mem_ptr(0x80000000u, 0x200000u);
    if (p) fwrite(p, 1, 0x200000u, f);
    fclose(f);
}

/* A dump waits for an even game frame (the scene's buffer 0): the game
 * runs a frame per two fields, and a run that lost one field somewhere
 * (host timing while loading) reached each dump field one frame behind,
 * its flickering effects (the engine trails) in the other phase: two
 * outcomes from one build. In step, every run dumps the same frame. */
int debug_dump_ready(void)
{
    const u32 scene = mem_r32(G_SCENE);
    if (!scene) return 1;
    return !(mem_r32(scene + 4) & 1u);
}
#endif

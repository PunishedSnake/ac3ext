/* Exercise the guest pad packet through the actual manual flight mixer. */
#include <assert.h>
#include "logic/port.h"
#include "logic/flight_assist.h"

static u8 ram[MEM_RAM_SIZE], scratch[MEM_SCRATCH_SIZE];
u8 *g_mem_ram = ram, *g_mem_scratch = scratch;
struct ac3_state g_ac3 = {.sp=0x801ff000};
int g_seat, g_smooth_now, g_missile_cam, g_setting[SETTING_COUNT];
void ot_watch_write(u32 a, u32 v) { abort(); }
u32 mem_slow_read(u32 a, u32 n) { abort(); }
void mem_slow_write(u32 a, u32 v, u32 n) { abort(); }
u32 flares_buttons(u32 b) { return b; }
bool wing_buttons(u32 b) { return false; }
bool special_aboard(void) { return false; }
void special_button(bool b) {}
void rumble_more(u32 out) {}
u32 platform_button_pressure(u32 b) { return 255; }
s32 rsin(s32 a) { return lround(sin(a * M_PI / 2048) * 4096); }
u32 bytes3_differ(u32 a, u32 b) { abort(); }
u32 psx_pad_get_state(u32 p) { return 6; }
u32 psx_pad_info_mode(u32 p, u32 t, u32 o) { return 7; }
u32 psx_pad_info_act(u32 p, u32 a, u32 t) { return 0; }
void psx_pad_set_act(u32 p, u32 d, u32 n) {}

enum { SCENE=0x80010000u, IN=SCENE+288, RAW=0x80020000u, BUF=RAW+64, REC=BUF+16,
       CFG=RAW+128, STICK=0x80030000u, CTL=STICK+32, SURF=CTL+32, PLANE=SURF+64 };
static void setup(int id)
{
    mem_w32(G_SCENE, SCENE);
    mem_w32(0x800BD088u, STICK);
    mem_w32(0x800BD08Cu, CTL);
    mem_w32(0x800BD090u, SURF);
    mem_w32(REC+4, RAW);
    mem_w8(RAW+12, 0x73);
    mem_w16(RAW+10, id);
    mem_w16(BUF, 0x7300);
    mem_w16(BUF+4, 0x8080);
    const u32 table = CFG + (id == 7 ? 184 : 92);
    for (int i=0; i<4; ++i) mem_w32(table+64+4*i, 0x10ff8000);
    const u8 mapping[6] = {2,3,255,255,0,1};
    for (int i=0; i<6; ++i) mem_w8(table+82+i, mapping[i]);
}

static bool sample(int x, int y, u32 buttons)
{
    mem_w16(BUF+2, ~buttons);
    mem_w8(BUF+6, x);
    mem_w8(BUF+7, y);
    pad_parse(BUF, REC);
    input_map(RAW, IN, CFG);
    return player_controls(PLANE, 0);
}

static void hold_four(int x, int y, u32 buttons)
{
    for (int i=0; i<4; ++i) assert(sample(x,y,buttons));
}

static void attack(void)
{
    g_setting[SET_STICK] = 1;
    assert(sample(128,128,0));
    for (int i=1; i<=4; ++i) {
        assert(sample(128,255,0));
        assert(mem_r16s(CTL+4)==(i==4 ? 4095 : 1024*i));
    }
    assert(sample(128,0,0) && mem_r16s(CTL+4)==-1024);
    assert(sample(128,128,0) && !mem_r16(CTL+4));
    assert(sample(150,145,0));
    assert(mem_r16s(CTL+4)==mem_r32s(IN+28) && mem_r16s(CTL+8)==mem_r32s(IN+32));
    assert(sample(128,128,0));
    for (int i=1; i<=4; ++i) {
        assert(sample(218,218,0));
        assert(mem_r16s(CTL+4)==mem_r16s(CTL+8));
        assert(fabs(hypot(mem_r16s(CTL+4),mem_r16s(CTL+8))-1024*i)<2);
    }
    assert(sample(255,128,0) && !mem_r16(CTL+4) && mem_r16s(CTL+8)==3920);
    /* Off-axis rounding used to leave a two-unit remainder for tick five. */
    hold_four(0,6,0);
    assert(mem_r16s(CTL+4)==mem_r32s(IN+28) && mem_r16s(CTL+8)==mem_r32s(IN+32));
    assert(sample(128,128,0) && !mem_r16(CTL+8));
}

static void sweep(int curve)
{
    g_setting[SET_STICK] = curve;
    hold_four(255,128,0);
    for (int deg=0; deg<360; ++deg) {
        const double a = deg * M_PI / 180;
        int x = lround(127*cos(a)), y = lround(127*sin(a));
        assert(sample(128+x, 128+y, 0));
        s32 p = mem_r16s(CTL+4), r = mem_r16s(CTL+8);
        assert(p == mem_r32s(IN+28) && r == mem_r32s(IN+32));
        assert(p == mem_r16s(STICK) && r == mem_r16s(STICK+4));
        flight_mix(&p, &r, 4096, true);
        assert(fabs(hypot(p,r) - 4096) < 2);
        /* Up to a fifth of the larger axis the smaller one is a thumb that
         * does not pull straight. Behind that it grows to the diagonal. */
        const double s = sin(a), c = cos(a), t = fmin(fabs(s),fabs(c)) / fmax(fabs(s),fabs(c));
        const double lean = t > .2 ? pow((t-.2)/.8, 1.5) : 0, one = 4096 / sqrt(1+lean*lean);
        const int pull = fabs(s) > fabs(c);
        assert(fabs(abs(p) - (pull ? one : one*lean)) < 64 && fabs(abs(r) - (pull ? one*lean : one)) < 64);
        assert(!p || (p>0) == (s>0));
        assert(!r || (r>0) == (c>0));
        if (t < .19) assert(!(pull ? r : p));
    }
    /* a hard pull, and the thumb wanders to the side: no roll, full pitch */
    hold_four(128,255,0);
    for (int lean=-22; lean<=22; ++lean) {
        assert(sample(128+lean,255,0));
        assert(!mem_r16(CTL+8) && mem_r16s(CTL+4) >= 4095);
    }
    /* ... and on to the corner: it comes in without a step and never goes back */
    for (int lean=22, was=0; lean<=127; ++lean) {
        assert(sample(128+lean,255,0));
        const int roll = mem_r16s(CTL+8);
        assert(roll >= was-1 && roll <= was+60);
        was = roll;
    }
    assert(mem_r16s(CTL+8) == 2896 && mem_r16s(CTL+4) == 2896);
    hold_four(255,128,0);
    assert(sample(255,129,0) && !mem_r16(CTL+4) && mem_r16s(CTL+8) == 4095);
    hold_four(127,0,0);
    assert(!mem_r16(CTL+8) && mem_r16s(CTL+4) == -4096);
    assert(sample(120,136,0) && !mem_r16(CTL+4) && !mem_r16(CTL+8));
    int prev = 0;
    for (int i=0; i<=127; ++i) {
        assert(sample(128+i,128+i,0));
        const int pitch = mem_r16s(CTL+4);
        assert(pitch == mem_r16s(CTL+8) && pitch >= prev && pitch <= 2897);
        prev = pitch;
    }
    assert(prev == 2896);
    assert((mem_r32(IN+8) & 15) == 10);  /* menu still sees both directions */
    hold_four(0,0,0);
    assert(mem_r16s(CTL+4)==-2896 && mem_r16s(CTL+8)==-2896);
}

/* STICK HANDLING ORIGINAL: with MODERN's buttons the stick is the game's own
 * layout's, tick for tick, whatever it does and whatever the curve. */
static void original(void)
{
    enum { TICKS = 4000 };
    static s16 flown[2][TICKS][2];
    for (int curve=0; curve<4; ++curve) {
        for (int modern=0; modern<2; ++modern) {
            g_setting[SET_CONTROLS] = modern;
            g_setting[SET_STICK_HANDLING] = 0;
            g_setting[SET_STICK] = curve;
            for (u32 i=0; i<8; i+=2) { mem_w16(STICK+i, 0); mem_w16(SURF+i, 0); }
            u32 seed = 7;
            int x = 128, y = 128;
            for (int i=0; i<TICKS; ++i) {
                seed = seed*1664525u + 1013904223u;
                if (!(seed>>28)) { x = seed>>8 & 255; y = seed>>16 & 255; }      /* (a jerk now and then, held or trembling) */
                else if (seed>>27 & 1) { x = AC3_CLAMP(x+(int)(seed>>8&7)-3,0,255); y = AC3_CLAMP(y+(int)(seed>>12&7)-3,0,255); }
                assert(!sample(x,y,0));
                flown[modern][i][0] = mem_r16s(CTL+4); flown[modern][i][1] = mem_r16s(CTL+8);
            }
        }
        assert(!memcmp(flown[0], flown[1], sizeof flown[0]));
    }
    /* ... which builds up slowly where MODERN's is there on tick four */
    g_setting[SET_STICK] = 1;
    for (int modern=0; modern<2; ++modern) {
        g_setting[SET_STICK_HANDLING] = modern;
        for (u32 i=0; i<8; i+=2) mem_w16(STICK+i, 0);
        for (int i=0; i<4; ++i) assert(sample(255,128,0) == modern);
        assert(modern ? mem_r16s(CTL+8) == 4095 : mem_r16s(CTL+8) > 0 && mem_r16s(CTL+8) < 1024);
    }
    assert(sample(128,128,0));
}

int main(void)
{
    setup(0);
    original();
    g_setting[SET_CONTROLS] = 1;
    g_setting[SET_STICK_HANDLING] = 1;
    attack();
    int half[4];
    for (int k=0; k<=3; ++k) {
        sweep(k);
        hold_four(192,128,0);
        half[k] = mem_r16s(CTL+8);
    }
    assert(abs(half[0]-half[1]) <= 1 && half[1]>half[2] && half[2]>half[3]);
    g_seat = 1;
    setup(7);
    g_setting[SET_STICK] = 0;
    mem_w16(CFG+184+80, 5);   /* pitch inversion and legacy sensitivity */
    mem_w16(BUF+4, 0xff00);
    hold_four(218,218,0x200);
    assert(mem_r16s(CTL+4)==-2896 && mem_r16s(CTL+8)==2896);
    assert(mem_r32s(IN+44)==4095 && mem_r32s(IN+48)==-4096);
    assert(mem_r32s(IN+40)==4096 && mem_r32s(IN+36)==0);
    mem_w16(CFG+184+80, 0);
    g_setting[SET_HIGH_G] = HIGH_G_TYPE_A;
    assert(sample(218,218,0x300) && g_highg_on);
    g_setting[SET_AUTOLEVEL] = 1;
    assert(!sample(218,218,0xc00) && !g_highg_on);
    g_seat = 0;
    g_missile_cam = 1;
    assert(!sample(218,218,0));
    g_missile_cam = 0;
    g_setting[SET_CONTROLS] = 0;
    assert(!sample(255,136,0));
    assert(mem_r32s(IN+28)==0 && mem_r32s(IN+32)==4095);
    g_setting[SET_STICK] = 1;
    assert(!sample(218,218,0));
    assert(mem_r32s(IN+28)==4095 && mem_r32s(IN+32)==4095);
    g_setting[SET_CONTROLS] = 1;
    mem_w16(BUF, 0x4100);
    assert(!sample(255,255,0) && !mem_r32(IN+24));

    s32 p = 768, r = -3072;
    flight_mix(&p, &r, 2048, true);
    assert(p==384 && r==-1536);
    p = 768; r = -3072;
    flight_mix(&p, &r, 4096, false);
    assert(p==153 && r==-2457);
    assert(g_ac3.sp==0x801ff000);
    return 0;
}

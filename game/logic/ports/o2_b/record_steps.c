/*
 * ports/o2_b/record_steps.c - translated from upstream AC3-decomp engine/sim/game/ports/o2_b/record_steps.cpp
 * (first pass, tools/port/cxx2c.py; to be reviewed).
 */
#include "logic/port.h"

#define K_DIALOG (0x80112DF8u)
#define K_SCREENS (0x80112DC0u)
#define K_MENU (0x80112DC4u)

static u32 dialog(void)
{ return mem_r32(K_DIALOG); }

static u32 flags(void)
{ return mem_r32(mem_r32(K_SCREENS) + 92); }

static void advance(u32 steps)
{
    const u32 record = dialog();
    mem_w8(record + 1, mem_r8(record + 1) + steps);
}

static void restart(u32 phase)
{ mem_w8(dialog(), phase); mem_w8(dialog() + 1, 0); }

static void details(void)
{
    const u32 record = dialog();
    o2_pilot_record_text(mem_r8(record + 6), mem_r8(record + 5), mem_r8(record + 10));
}

static void highlights(bool blink)
{
    for (u32 row = 0; row < 6; ++row) {
        const bool selected = mem_r8(dialog() + 6) == row;
        const u32 value = selected ? ((blink && (mem_r32(mem_r32(G_SCENE) + 292) & 16)) ? 3u : 0u) : 1u;
        mem_w8(flags() + 2 + row, value);
    }
}

static void record_markers(void)
{
    mem_w8(flags() + 9, mem_r8(dialog() + 6) + 1);
    mem_w8(flags() + 30, mem_r8(dialog() + 6) + 1);
}

static bool pressed(u32 button, u32 chord)
{
    const u32 scene = mem_r32(G_SCENE);
    return (mem_r32(scene + 300) & button) && !(mem_r32(scene + 296) & chord);
}

/* Yes/no confirmation in a fading dialog: the cancel button (or no fade)
 * fades out and restarts at cancel_phase, circle restarts at confirm_phase.
 * `paired` also fades dialog 4 with it. The first press starts the fade and
 * plays a sound; the step after the fade completes it. */
static void confirmation(u32 fade, u32 fade_index, u32 cancel_button, u32 cancel_chord,
                         u32 cancel_phase, u32 confirm_phase, bool paired)
{
    if (pressed(cancel_button, cancel_chord) || !fade) {
        if (fade && fade != 3) {
            o2_fade_set(fade_index, 3, -1, -1);
            if (paired) o2_fade_set(4, 3, -1, -1);
            mem_w8(dialog() + 3, 1);
            sound_play(60);
        } else if (mem_r8(dialog() + 3) == 1) {
            o2_fade_set(fade_index, 0, 0, 0);
            if (paired) o2_fade_set(4, 0, 0, 0);
            restart(cancel_phase);
        }
    }
    if (pressed(32, 0x5F) || !fade) {
        if (fade && fade != 3) {
            o2_fade_set(fade_index, 3, -1, -1);
            if (paired) o2_fade_set(4, 3, -1, -1);
            mem_w8(dialog() + 3, 2);
            sound_play(59);
        } else if (mem_r8(dialog() + 3) == 2) {
            o2_fade_set(fade_index, 0, 0, 0);
            if (paired) o2_fade_set(4, 0, 0, 0);
            restart(confirm_phase);
        }
    }
}

/* 800EA3F4 */
u32 o2_save_record_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 fade = o2_fade_state(1), status = o2_card_status(mem_r8(dialog() + 4));
    highlights(false); details(); mem_w8(flags() + 30, 0);
    if(status == 2 || status == 6) restart(3);
    if(!status) return 0;
    if(fade == 2) {
        if(mem_r32(mem_r32(G_SCENE) + 304) & 8) {
            const u32 record = dialog(), index = mem_r8(record + 6);
            mem_w8(record + 6, index < 5 ? index + 1 : 0); sound_play(61);
        }
        if(mem_r32(mem_r32(G_SCENE) + 304) & 4) {
            const u32 record = dialog(), index = mem_r8(record + 6);
            mem_w8(record + 6, index ? index - 1 : 5); sound_play(61);
        }
    }
    confirmation(fade, 1, 16, 0x2F, 14, 0, false);
    return 0;
}

/* 800EA744 */
void o2_save_record_confirm_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    details(); mem_w8(dialog() + 3, 0);
    const u32 record = dialog(), unavailable = mem_r8(record + 10);
    u32 present = 0;
    if(unavailable == 0) present = o2_pilot_progress_bit(mem_r8(record + 5), mem_r8(record + 6));
    else if(unavailable == 1) present = o2_pilot_progress_bit(0xFFFFFFFFu, mem_r8(record + 6));
    if(present == 0 || present == 1) { advance(present + 1); o2_fade_set(2, 1, 0, 20); }
    o2_fade_set(4, 1, 0, 20);
    highlights(false);
}

/* 800EA8AC */
u32 o2_save_empty_record_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 status = o2_card_status(mem_r8(dialog() + 4));
    details();
    const u32 fade = o2_fade_state(2);
    mem_w8(flags() + 1, 63); highlights(true); record_markers();
    if(status == 2 || status == 6) restart(3);
    if(status) confirmation(fade, 2, 64, 0, 15, 13, true);
    return 0;
}

/* 800EAC04 */
void o2_save_existing_record_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 fade = o2_fade_state(2), status = o2_card_status(mem_r8(dialog() + 4));
    details();
    mem_w8(flags() + 1, 64); highlights(true); record_markers();
    if(status == 2 || status == 6) { restart(3); return; }
    if(status) confirmation(fade, 2, 64, 0, 15, 13, true);
}

/* 800EAF44 */
void o2_save_record_write_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 progress = o2_pilot_progress();
    details(); advance(1); mem_w8(flags() + 1, 65); mem_w8(flags() + 30, 0);
    o2_pilot_snapshot_store(); highlights(false);
    mem_w8(dialog() + 10, (progress >> (mem_r8(dialog() + 6) & 31)) & 1 ? 0u : 1u);
}

/* 800EB064 */
void o2_save_record_pilot_step(void)
{
    
    GUEST_FRAME(frame, 24);
    details();
    const u32 record = dialog();
    const u32 result = o2_card_slot_write(mem_r8(record + 4), mem_r8(record + 5), mem_r8(record + 6), 1);
    if(result == 0xFFFFFFFFu) advance(2);
    if(result == 1) { advance(1); o2_pilot_summary_store(); }
    highlights(false);
}

/* 800EB174 */
void o2_save_record_summary_step(void)
{
    
    GUEST_FRAME(frame, 24);
    details();
    const u32 record = dialog();
    const u32 result = o2_card_record_write(mem_r8(record + 4), mem_r8(record + 5), mem_r8(record + 6), 1);
    if(result == 0xFFFFFFFFu) advance(1);
    if(result == 1) restart(16);
    highlights(false);
}

/* 800EB280 */
u32 o2_save_record_error_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 status = o2_card_status(mem_r8(dialog() + 4));
    o2_fade_set(1, 2, 20, 20); o2_group_set(1, 0xC80); o2_entry_reset(1, 7);
    if(status == 2 || status == 6) restart(1);
    if(status) {
        mem_w8(flags() + 1, 67);
        if(mem_r32(mem_r32(G_SCENE) + 300)) {
            o2_fade_set(1, 0, 0, 0); restart(0); sound_play(59);
        }
    }
    return 1;
}

/* 800EB388 */
void o2_save_pilot_display_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_group_set(1, 0xE00); o2_entry_reset(1, 9); advance(1);
    mem_w8(dialog() + 7, 0); mem_w8(dialog() + 9, 0);
    mem_w8(flags() + 1, 68); mem_w8(flags() + 30, 0);
    mem_w8(mem_r32(G_SCENE) + 2397, mem_r8(dialog() + 6));
    game_options_pilot_saved();         /* (every write that succeeded comes by here) */
}

/* 800EB42C */
void o2_save_pilot_display_wait(void)
{
    
    GUEST_FRAME(frame, 24);
    o2_text_at(74, 214); o2_text_printf(o2_pilot_name(0), 0, 0, 0);
    if(mem_r8(dialog() + 7) >= 121 || mem_r32(mem_r32(G_SCENE) + 300)) {
        restart(o2_save_exit(((s32)(mem_r32(mem_r32(K_MENU) + 224)))));
        mem_w8(dialog() + 7, 0);
    }
    const u32 record = dialog(); mem_w8(record + 7, mem_r8(record + 7) + 1);
}

/* 800EB4F4 */
void o2_save_exit_confirm_begin(void)
{
    
    GUEST_FRAME(frame, 24);
    mem_w8(dialog() + 8, 1); o2_group_set(1, 0xC01); o2_entry_reset(1, 0);
    o2_fade_set(2, 1, 0, 20); advance(1); mem_w8(flags() + 1, 69);
}

/* 800EB57C */
void o2_save_exit_confirm_input(void)
{
    
    GUEST_FRAME(frame, 32);
    const u32 fade = o2_fade_state(2);
    if(pressed(16, 0x2F) || !fade) {
        if(fade && fade != 3) {
            o2_fade_set(2, 3, -1, -1); mem_w8(dialog() + 3, 1); sound_play(60);
        } else if(mem_r8(dialog() + 3) == 1) { o2_fade_set(2, 0, 0, 0); restart(18); }
    }
    if(pressed(32, 0x5F) || !fade) {
        if(fade && fade != 3) {
            o2_fade_set(2, 3, -1, -1); mem_w8(dialog() + 3, 2); sound_play(59);
        } else if(mem_r8(dialog() + 3) == 2) {
            o2_fade_set(2, 0, 0, 0); mem_w8(dialog() + 2, 2);
            const u32 scene = mem_r32(G_SCENE); mem_w32(scene + 2412, mem_r32(scene + 2412) | 2);
        }
    }
}

/* 800EBBD0 */
void o2_save_audio_fade_begin(void)
{
    
    if(mem_r32(mem_r32(0x80112DA8u) + 20)) return;
    const u32 menu = mem_r32(K_MENU); mem_w16(menu + 134, mem_r16(menu + 134) + 1);
    mem_w8(dialog() + 7, mem_r8(mem_r32(0x800BCE48u) + 16) == 143 ? 32u : 1u);
}

/* 800EBC3C */
u32 o2_save_audio_fade_step(void)
{
    
    const u32 record = dialog(), countdown = (mem_r8(record + 7) - 1) & 255;
    mem_w8(record + 7, countdown);
    if(!countdown) { const u32 menu = mem_r32(K_MENU); mem_w16(menu + 134, mem_r16(menu + 134) + 1); }
    mem_w8(mem_r32(0x800BCE48u) + 16, mem_r8(dialog() + 7) * 143 / 32);
    mem_w8(mem_r32(0x800BCE48u) + 17, mem_r8(dialog() + 7) * 135 / 32);
    mem_w8(mem_r32(0x800BCE48u) + 18, mem_r8(dialog() + 7) * 83 / 32);
    const u32 audio = mem_r32(0x800BCE48u), result = mem_r32(audio) | 8;
    mem_w32(audio, result); return result;
}

/* 800E7B8C */
void o2_save_card_select_begin(void)
{
    
    GUEST_FRAME(frame, 32);
    mem_w8(dialog() + 8, 0); mem_w8(dialog() + 9, 0);
    const u32 first = o2_card_status(0), second = o2_card_status(1);
    
    bool bad(u32 status) { return status == 2 || status == 6; }
    if(bad(first) && bad(second)) {
        o2_group_set(1, 0xC01); o2_entry_reset(1, 0); restart(1); mem_w8(dialog() + 8, 1);
    } else {
        o2_group_set(1, 0xC04); o2_entry_reset(1, 2); o2_fade_set(1, 1, 0, 20);
        advance(1); mem_w8(flags() + 1, 46);
    }
    if(first != 5 && second == 5) mem_w8(dialog() + 4, 1);
    mem_w8(flags() + 30, 0);
}

/* 800E7CDC */
void o2_save_card_select_input(void)
{
    
    GUEST_FRAME(frame, 40);
    const u32 fade = o2_fade_state(1), oldCard = mem_r8(dialog() + 4);
    const u32 first = o2_card_status(0), second = o2_card_status(1);
    
    bool bad(u32 status) { return status == 2 || status == 6; }
    if(mem_r32(mem_r32(G_SCENE) + 304) & 3) {
        const u32 record = dialog(); mem_w8(record + 4, mem_r8(record + 4) ^ 1);
    }
    if(bad(first)) mem_w8(dialog() + 4, 1);
    if(bad(second)) mem_w8(dialog() + 4, 0);
    if(bad(first) && bad(second)) {
        o2_fade_set(1, 0, 0, 0); o2_group_set(1, 0xC01); o2_entry_reset(1, 0); restart(1); return;
    }
    mem_w8(flags() + 2, bad(first) ? 2u : (mem_r8(dialog() + 4) == 0 ? 0u : 1u));
    mem_w8(flags() + 3, bad(second) ? 2u : (mem_r8(dialog() + 4) == 1 ? 0u : 1u));
    if(pressed(16, 0x2F) || !fade) {
        if(fade && fade != 3) {
            o2_fade_set(1, 3, -1, -1); mem_w8(dialog() + 3, 1); sound_play(60);
        } else if(mem_r8(dialog() + 3) == 1) { o2_fade_set(1, 0, 0, 0); restart(5); return; }
    }
    if(pressed(32, 0x5F) || !fade) {
        if(fade && fade != 3) {
            o2_fade_set(1, 3, -1, -1); mem_w8(dialog() + 3, 2); sound_play(59);
        } else if(mem_r8(dialog() + 3) == 2) { o2_fade_set(1, 0, 0, 0); restart(0); return; }
    }
    if((mem_r32(mem_r32(G_SCENE) + 304) & 3) && oldCard != mem_r8(dialog() + 4)) sound_play(61);
}

/*
 * logic/aces.h - named enemies who come when a condition is met (aces.c,
 * docs/ACES.md): one of our own in most missions of the story, and guests from
 * the other games.
 */
#ifndef AC3_LOGIC_ACES_H
#define AC3_LOGIC_ACES_H

#include "logic/paint.h"
#include "logic/port.h"

/* what brings him: n and m are its numbers */
enum AceWhen {
    WHEN_KILLS,                         /* n enemies within m seconds of each other */
    WHEN_TIME,                          /* a target within n seconds of the beginning */
    WHEN_CLEAN,                         /* n enemies, not hit until then */
    WHEN_OTHERS,                        /* n enemies that are no targets */
    WHEN_GUN,                           /* n enemies by the gun */
    WHEN_SAVE,                          /* n enemies with m missiles at most */
    WHEN_LOW,                           /* n seconds below 500 ft, together */
    WHEN_HIGH,                          /* above n thousand ft */
    WHEN_WINGS,                         /* n enemies shot down by wingmen */
};
typedef struct Ace {
    const char *name, *game;            /* game: the one a guest is from; NULL: one of ours */
    u8 mission, plane, skill, others;   /* others: how many fly with him, in his colours */
    u8 when, n, m;
    Paint paint;
    s8 better[5];                       /* his aircraft in the player's hands (skins.c): steps of power, attack, stability, mobility, armour */
} Ace;

u32 aces(void);
const Ace *ace(u32 k);
bool ace_beaten(u32 k);
bool ace_guest(u32 k);
const Ace *ace_before(const Ace *guest);        /* who has to have been shot down first */
void ace_condition(const Ace *a, char *to, u32 size);
const char *ace_plane_name(const Ace *a);

/* a mission */
const Ace *ace_of_mission(s32 mission);         /* who may come there, as difficult as it is and with what has been done; NULL: nobody */
void aces_fit(const Ace *a);                    /* its beginning (extra_units.c): a is who may come */
void aces_ready(void);                          /* while it is still loading: his aircraft */
void aces_tick(void);
void aces_down(u32 slot, u32 by, u32 hits);     /* one has been shot down by the one in slot by, with e + 84's bits */
void aces_shot(void);                           /* the first player's side has fired a missile */
const char *ace_name(u32 slot);                 /* what the HUD writes beside him; NULL: he is none */
void aces_draw(void);

/* AC3EXT.CFG: who has been shot down */
int aces_format(char *to, int size);
int aces_parse_line(const char *line);
#endif

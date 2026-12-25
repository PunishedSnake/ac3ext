/*
 * logic/editor_state.h - what the parts of the Mission Builder's editor share:
 * the map and what is done to it (map_editor.c), its page (editor_screen.c),
 * its pictures of tiles and units (editor_pictures.c).
 */
#ifndef AC3_LOGIC_EDITOR_STATE_H
#define AC3_LOGIC_EDITOR_STATE_H

#include "logic/land.h"
#include "logic/map_editor.h"
#include "logic/own_mission.h"
#include "logic/own_sky.h"
#include "logic/tile_sets.h"

enum { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8 };
enum { B_SELECT = 1, B_L3 = 2, B_R3 = 4, B_START = 8, B_UP = 0x10, B_RIGHT = 0x20, B_DOWN = 0x40, B_LEFT = 0x80, B_L2 = 0x100, B_R2 = 0x200,
       B_L1 = 0x400, B_R1 = 0x800, B_TRIANGLE = 0x1000, B_CIRCLE = 0x2000, B_CROSS = 0x4000, B_SQUARE = 0x8000 };   /* (the pad's own bits) */
enum { TILE = 2048, PIECE = 24 };
enum { SND_MOVE = 61, SND_OK = 60, SND_BACK = 59, SND_SET = 0x2E };

/* where one looks from: the place on the land in the middle of the picture, from where, how steep, how far */
typedef struct { float x, z, turn, tilt, far; } Eye;                       /* (angles: 4096 the full turn) */
/* what is in hand */
enum { HAND_TILES, HAND_KIND, HAND_UNIT };
typedef struct { u16 tile[PIECE * PIECE]; u8 w, h; bool sea; } Block;      /* (sea: its pattern lies by the map's own rows; tile 0: nothing) */

enum EditorTab { TAB_LAND, TAB_UNITS, TAB_TASK, TAB_SKY, TAB_RANDOM, TAB_FILE, TABS };
typedef struct Editor {
    bool active, asked, open, panel, changed, painting, straight, no_borders;
    u8   tab;
    u8   size;                     /* k_size: how wide a brush, how many squares □ takes */
    s16  number, where;            /* the file it is saved as; 0: none yet */
    char name[24];
    Eye  map;
    float focus;                        /* what the eye looks at is so high (y, down) */
    float tilt_was;
    u8   hand_is, kind;            /* the kind of ground on the brush */
    Block hand;
    char hand_name[64];
    s16  hand_tile;                /* the tile it is, for its picture; 0: a piece */
    OwnUnit unit;                  /* the unit in hand, and as the last one was put down */
    s16  carried;                  /* the place it was picked up from; -1: a new one */
    s16  sheet;                    /* the unit whose settings are open; -1 */
    u32  blink, stroke;
    s16  told;                     /* ticks a message is shown */
    char say[64];
    const char *trouble;
    u8   work;                     /* something long to do (enum Work), once the page has said so */
    s16  work_on;
    LandPlan plan;
    u8   preset;
} Editor;
extern Editor g_editor;
enum Work { WORK_NONE, WORK_RANDOM, WORK_ADD, WORK_SAVE, WORK_SAVE_NEW };

extern const u8 k_editor_size[8];
u32  editor_size(void);
void editor_tell(const char *what);                 /* a word of editor_words.c */
/* the map */
bool editor_random(void);                           /* g_editor.preset, .plan */
bool editor_add(s32 record);                        /* false: said why */
void editor_hand_tile(u32 tile);
void editor_hand_kind(u8 kind);
void editor_hand_stamp(u32 set, u32 stamp);
void editor_hand_sea(void);
void editor_hand_unit(u32 model);
void editor_drop_unit(void);
s32  feet_of(s32 up);                               /* a height (OwnUnit.up) as the HUD has it */
s16  feet_step(s32 up, s32 by);                     /* the next round one up or down */
s32  editor_unit_here(void);                        /* the unit under the cursor; -1 */
void editor_unit_changed(s32 i);
float editor_tilt(void);
void editor_task_here(void);
void editor_start_here(void);
bool editor_save(bool fresh);
void editor_test_flight(void);
void editor_leave(void);
void editor_look_at(float x, float z);
void editor_sky(void);                              /* g_own_sky has changed */

/* random maps to choose from */
enum { PRESETS = 13 };
typedef struct Preset { const char *name; s16 mission, sea_mission; u8 form, land, height, city, buildings; bool flown; } Preset;
extern const Preset k_presets[PRESETS];

/* its page (editor_screen.c) */
void screen_open(void);
void screen_close(void);
void screen_step(u16 pressed, u16 held, u32 repeat);        /* with a panel open; it may close itself */
void screen_draw(void);
float screen_ground(float x, float z);              /* how high the ground is there (y, down) */
bool screen_point(float x, float y, float z, float *to);    /* the world's point on the page (640 x 480), and how far; false: behind one */
extern s32 g_editor_eye[3];                         /* the camera, in 4096ths */

/* pictures of 64 x 64, four to a picture of the canvas (editor_pictures.c) */
enum { SHOTS = 32, SHOT_HAND = 31 };
void shot_tile(u32 place, u32 tile);
void shot_kind(u32 place, u8 kind);
void shot_stamp(u32 place, u32 set, u32 stamp);
void shot_unit(u32 place, u32 model, u8 side);
void shots_clear(void);
void shot_draw(u32 place, s32 x, s32 y, s32 size);
void shot_map(void);                                /* the whole map, 128 x 128 (again) */
void shot_map_draw(s32 x, s32 y, s32 size);

/* names */
const char *place_name(s32 record);                 /* in the player's language */
const char *place_hour(s32 record);                 /* NIGHT, DUSK or DAY */
void tile_name(u32 tile, char *to, u32 size);
const char *kind_name(u8 kind);                     /* of ground: SEA, HILLS 2 */

#endif

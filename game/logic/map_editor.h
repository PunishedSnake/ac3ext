/*
 * logic/map_editor.h - the Mission Builder's map: from the simulator's page
 * (ports/o2_a/builder_page.c) into the air over it, and the editor there
 * (map_editor.c, docs/MISSION_BUILDER.md).
 */
#ifndef AC3_LOGIC_MAP_EDITOR_H
#define AC3_LOGIC_MAP_EDITOR_H

#include "ac3/types.h"
#include "logic/map_file.h"

enum BuilderFrom { FROM_SEA, FROM_GAME, FROM_FILE };
typedef struct BuilderStart {
    u8  from;
    s16 set;                       /* the tile set (tile_sets.h) it begins with: its mission's sky and light */
    s16 number, where;             /* the file (own_files.h) */
    s16 aircraft;
    bool fly;                      /* not to the editor: the mission as its maker left it */
} BuilderStart;

bool builder_start(const BuilderStart *how);       /* false: it cannot be; then off to the mission as with Free Flight */
const char *builder_trouble(void);                 /* why not; NULL: nothing is wrong */
bool builder_opening(void);
bool builder_quiet(void);
void builder_title(u32 ot, u32 shown);             /* (loading.c) */
bool builder_active(void);
bool builder_is_open(void);                        /* the editor has the picture */
void builder_stop(void);                           /* back in the menus */
bool builder_task_over(void);                      /* a test flight's task is over: true, the editor comes back */
void builder_begins(void);                         /* the flight is put together, its clock stands */
void builder_tick(void);                           /* a tick of the flight */
void builder_open(void);                           /* the pause menu's EDITOR */
bool builder_step(u32 repeat);                     /* a tick of the editor; false: it closes */
u32  builder_draw(u32 ot, u32 p);
void builder_look(u32 view);                       /* before the draw passes: its camera */
/* the saved maps there are, by number and place; most: room for that many */
enum { KEPT = 100 };               /* a place no file is at: the map left without being saved */
typedef struct { s16 number, where; MapFile head; } SavedMap;
u32  builder_saved(SavedMap *to, u32 most);

#endif

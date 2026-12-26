/*
 * logic/duo.h - two players: the key 2P on the title's page of files, and what
 * it asks (duo.c, docs/MODES.md, "Two players").
 */
#ifndef AC3_LOGIC_DUO_H
#define AC3_LOGIC_DUO_H

#include "logic/port.h"

enum { DUO_KEY = 9 };                   /* on the page of files: after JAILBREAK_KEY */
bool duo_on(void);                      /* two play: from the choice of a mode until the title is there again */
bool duo_versus(void);                  /* ... against each other: VERSUS was chosen */
void duo_page(void);                    /* the title is there again (title_accounts.c) */
void duo_choose(void);                  /* the key was pressed */
bool duo_runs(void);                    /* its page is open, and the page of files has nothing else to do */
bool duo_loads(void);                   /* LOAD GAME: the page of files again, for the files alone */
void duo_draw(void), duo_box(void);     /* before the page's own commands, and between them and the texts */
void duo_details(void);                 /* what the panel says of the key */
void duo_file(void);                    /* one of the files was chosen */
const char *duo_name(u32 player);       /* NEMO, AHAB */
#endif

/*
 * logic/emblems.c - EMBLEMS.BIN: pictures the player has made for the aces'
 * wings, fins and noses (tools/ac3lib/emblems.py, docs/ACES.md, "Emblems").
 * A WING record replaces the matching built-in guest mark in paint.c.
 */
#include "logic/paint.h"
#include "logic/port.h"

#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *storage_open_mode(const char *name, const char *mode);

/* A missing optional file costs one open per load, never one per marking. */
static bool s_asked;
static u32 s_many;
void emblems_retry(void) { if (!s_many) s_asked = false; }

const Emblem *emblem(const char *name, u32 length)
{
    enum { MANY = 200 };
    static Emblem *s_all;
    if (!s_asked) {
        s_asked = true;
        FILE *const f = storage_open_mode("EMBLEMS.BIN", "rb");
        u32 head[2] = { 0, 0 };
        if (f && fread(head, 1, 8, f) == 8 && !memcmp(head, "AC3E", 4) && head[1] && head[1] <= MANY) {
            s_all = malloc(head[1] * sizeof *s_all);
            if (s_all && fread(s_all, sizeof *s_all, head[1], f) == head[1]) s_many = head[1];
            else { free(s_all); s_all = NULL; }
        }
        if (f) fclose(f);
    }
    for (u32 k = 0; k < s_many; ++k) if (length < sizeof s_all[k].name && !memcmp(s_all[k].name, name, length) && !s_all[k].name[length]) return &s_all[k];
    return NULL;
}
_Static_assert(sizeof(Emblem) == 16 + 4 * EMBLEM_COLOURS + EMBLEM_SIDE * EMBLEM_SIDE, "as the tool writes it");

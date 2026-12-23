/* ports/o2_b/brief_quads.h - the images of the briefing's panels: set by its
 * commands (brief_commands.c), placed and drawn every frame (brief_panels.c). */
#ifndef AC3_O2_B_BRIEF_QUADS_H
#define AC3_O2_B_BRIEF_QUADS_H

#include "logic/screen_draw.h"

GsPoly *brief_panel(u32 index);
/* texels, page, palette and colour from a cel of the panel's record */
void brief_panel_cel(GsPoly *q, u32 cel);

#endif

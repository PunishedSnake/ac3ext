/* Shared byte IDs for aircraft selection. Guest flight tables take base IDs only. */
#ifndef AC3_LOGIC_ROSTER_H
#define AC3_LOGIC_ROSTER_H

enum {
    PLANE_FIRST = 37,
    SKIN_FIRST = 160,
    IMPORT_LIMIT = SKIN_FIRST - PLANE_FIRST,
    ACE_LIMIT = 64,                  /* two persisted 32-bit unlock masks */
    CREW_CHOICES = SKIN_FIRST - 1,   /* base and imported aircraft */
    ROSTER_LIMIT = CREW_CHOICES + ACE_LIMIT
};
_Static_assert(ROSTER_LIMIT < 255, "255 is the absent aircraft sentinel");
#endif

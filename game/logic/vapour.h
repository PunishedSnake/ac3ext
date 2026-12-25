/*
 * logic/vapour.h - condensation at an aircraft: near the speed of sound, and
 * over the wings in a hard turn (vapour.c, VAPOUR).
 */
#ifndef AC3_LOGIC_VAPOUR_H
#define AC3_LOGIC_VAPOUR_H

void vapour_reset(void);
void vapour_tick(void);                 /* after everything has moved */
void vapour_draw(void);
#endif

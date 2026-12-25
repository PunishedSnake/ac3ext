/*
 * logic/tls.h - the ADF-01's Tactical Laser System (tls.c).
 */
#ifndef AC3_LOGIC_TLS_H
#define AC3_LOGIC_TLS_H

#include "logic/port.h"

enum { TLS_KIND = 10 };                 /* the weapon it has the place of: the plasma beam */

void tls_fit(void);                     /* a flight begins */
void tls_quiet(void);                   /* a replay does */
bool tls_aboard(void);
u32  tls_charges(void);
void tls_fire(void);
void tls_tick(void);
void tls_draw(void);
#endif

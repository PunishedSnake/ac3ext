#ifndef AC3_PS2_HEARTBEAT_H
#define AC3_PS2_HEARTBEAT_H

/* Scripted runs may exit on the reporting field. Keep their output synchronous. */
#if !defined(AC3_NO_LOG) && !defined(AC3_SCRIPTED) && !defined(AC3_TEST_SCRIPT) && !defined(AC3_SYNC_LOG)
#define AC3_PACED_LOG
void heartbeat_begin(void);
void heartbeat_end(void);
void heartbeat_tick(void);
#else
static inline void heartbeat_begin(void) {}
static inline void heartbeat_end(void) {}
static inline void heartbeat_tick(void) {}
#endif
#endif

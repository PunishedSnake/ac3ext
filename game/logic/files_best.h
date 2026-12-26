/*
 * logic/files_best.h - what an account's files have reached, for RECORDS in the
 * Mission Simulator (files_best.c).
 */
#ifndef AC3_LOGIC_FILES_BEST_H
#define AC3_LOGIC_FILES_BEST_H
#include "ac3/types.h"
void files_best_take(void);             /* at the title: a file, or none of them, has been chosen */
bool files_best_there(void);            /* RECORDS opens; true: in the simulator, and they are what it shows */
void files_best_away(void);             /* it is left */
#endif

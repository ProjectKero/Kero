#ifndef GAME_FN_8003E43C_H
#define GAME_FN_8003E43C_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* 2nd param (`aux`) is NOT dead - it is never read by fn_8003E43C's
 * OWN dispatch logic, but IS genuinely forwarded, unread by name
 * (still sitting in r4 from this function's own entry, untouched by
 * the dispatch prologue), into 2 of its mapped handlers
 * (fn_80037204/CompareAndTriggerHeight) which DO read it as a real
 * struct pointer. See this function's own .c file for the full
 * writeup. */
s32 fn_8003E43C(Actor *ctx, void *aux);

#endif

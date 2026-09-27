#ifndef GAME_FN_80032930_H
#define GAME_FN_80032930_H

#include <dolphin/types.h>

/* See game/sweep/sweep_80032930.c's own top comment for the full
 * derivation: a generic event/state callback-registration function -
 * `arg0` an object pointer, `arg1` a small state/slot id (1 or 2),
 * `arg2` a callback stored verbatim for later invocation. */
s32 fn_80032930(void *arg0, u8 arg1, s32 (*arg2)(void *));

#endif

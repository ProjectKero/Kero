#ifndef _GAME_FN_80134D70
#define _GAME_FN_80134D70

#include <dolphin/types.h>

/* Real return type is s32, not void - game/MaybeStartHitReaction.c's own
 * verified-matching caller stores the return value into a real field
 * (sub->0x2C). game/FinishHitReaction.c/game/ObjectTriggerCheck.c just
 * discard it, which compiles identically either way. */
s32 fn_80134D70(s32 owner, s32 eventIndex, void *arg0, s32 arg1);

#endif

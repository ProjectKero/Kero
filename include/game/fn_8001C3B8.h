#ifndef _GAME_FN_8001C3B8
#define _GAME_FN_8001C3B8

#include <dolphin/types.h>

/* Real canonical signature is 4-arg - UpdateYBlendMovementState's own
 * call site (game/SwingAndYAxisMovementStates.c) genuinely loads a real
 * 4th GPR word (the raw bits of the already-updated new posY) right
 * before the `bl`, the widest available evidence; still fully
 * unclaimed itself. */
s32 fn_8001C3B8(void *actor, void *obj, f32 dt, s32 newPosYBits);

#endif

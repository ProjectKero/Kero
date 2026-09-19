#ifndef _GAME_FN_8000B680
#define _GAME_FN_8000B680

#include <dolphin/types.h>
#include "game/Actor.h"

/* 2nd param is a real Actor* (confirmed via direct disasm: it's
 * dereferenced at +0x44/+0x48/+0x4C/+0x50/+0x54/+0x58, matching
 * Actor.rot[0]/rot[1] exactly) - was wrongly declared s32. */
void fn_8000B680(void *ctx, Actor *child, void *arg2);

#endif

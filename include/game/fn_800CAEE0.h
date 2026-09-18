#ifndef _GAME_FN_800CAEE0
#define _GAME_FN_800CAEE0

#include <dolphin/types.h>
#include <dolphin/vec.h>

/**
 * Ground/ledge-probe search helper - part of the same family as
 * game/fn_800C98EC.c/game/fn_800CA24C.h, called from game/fn_80011BA8.c
 * against `g_actorManager->field0x1C`'s collision context. See
 * src/game/fn_800CAEE0.c's own doc comment for the real behavior.
 *
 * `outHit` is `Vec *`, not the originally-guessed `f32 *` - now that
 * game/fn_800CA310.c is independently landed, its own disasm confirms it
 * writes a real 3-float ray/segment hit point (not a single distance)
 * into the pointer this parameter forwards unchanged. See that file's
 * own header comment for the full account.
 */
s32 fn_800CAEE0(void *ctx, void *candidate, Vec *ptA, Vec *ptB, Vec *outHit);

#endif

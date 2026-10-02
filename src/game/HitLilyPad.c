#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/LilyPadState.h"
#include "game/RenderSlotExtraData.h"
#include "game/HitLilyPad.h"

/**
 * @note Address: 0x800512A8
 * @note Size: 0x28
 * @note Match: 96.50% (fuzzy)
 *
 * The lily pad's hit handler (DispatchActorHit; it reads only the target, so
 * OpHitLilyPad calls it with no mover): arms the pad (TickLilyPad takes the
 * frog once the frog is in pose 7) and puts the level's player into pose 7,
 * the frog landing on a pad. Returns the pad's armed flag, 1.
 *
 * NonMatching: logic and structure fully confirmed (0 raw byte-length
 * difference, identical instruction count/types), but retail allocates
 * `state` to r3 (reusing the incoming `target` parameter register in
 * place) and threads the level/player chain through r5, while this
 * compiles `state` into r6 and the level chain into r3 instead - a pure
 * register-allocation tie not controllable from C source.
 */
s32 HitLilyPad(Actor *target, Actor *mover, Vec *moverPos) {
    LilyPadState *state = &((LilyPadExtraData *) target->extraData)->state;
    RenderSlotExtraData *playerExtra = g_levelData->player->extraData;

    state->armed = 1;
    playerExtra->pose = 7;
    return state->armed;
}

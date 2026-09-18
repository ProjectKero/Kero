#ifndef _GAME_INITRUMBLECHANNELPATTERN
#define _GAME_INITRUMBLECHANNELPATTERN

#include <dolphin/types.h>

/* Real 6-arg signature confirmed via ground-truth disasm at
 * game/InitRumbleChannelPattern.c's own definition: `a` is the pad-rumble channel
 * array base (`lbl_8029C068`), `b` the channel index (0-3), `c`/`d`/
 * `e`/`f` four floats stored into the selected channel's own rate/
 * bound fields. `a`'s real parameter type is a pointer (a plain
 * `!= 0` null check on it compiles to a signed `cmpwi`, matching a
 * pointer compare, not an unsigned `cmplwi` as a scalar `s32`/`u32`
 * type would produce here). None of the existing call sites (each
 * with their own local extern, not yet swept onto this shared header)
 * include this header: game/UpdateChampionSwingPhase.c/DispatchAttractModeAimReaction.c declare `a`
 * as `s32`, game/UpdateYWindowMovementState.c/UpdateYBlendMovementState.c/UpdateCorridorFollowMovementState.c wrongly as
 * `f32` (a real type bug - `a` is used purely as an integer/pointer
 * base address, never a float value), game/UpdateHoleCompletionMovementState.c's own local
 * extern is missing an argument entirely (5 params, not 6) and its
 * one call site's own argument list doesn't match any sibling's real
 * shape either - all pre-existing bugs from before this function was
 * actually decompiled, not yet independently chased/fixed.
 */
void InitRumbleChannelPattern(void *a, s32 b, f32 c, f32 d, f32 e, f32 f);

#endif

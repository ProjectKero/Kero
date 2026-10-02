#ifndef _GAME_INITRUMBLECHANNELPATTERN
#define _GAME_INITRUMBLECHANNELPATTERN

#include <dolphin/types.h>

/* Real 6-arg signature confirmed via ground-truth disasm at
 * game/InitRumbleChannelPattern.c's own definition: `a` is the pad-rumble channel
 * array base (`g_padRumbleChannels`), `b` the channel index (0-3), `c`/`d`/
 * `e`/`f` four floats stored into the selected channel's own rate/
 * bound fields. `a`'s real parameter type is a pointer (a plain
 * `!= 0` null check on it compiles to a signed `cmpwi`, matching a
 * pointer compare, not an unsigned `cmplwi` as a scalar `s32`/`u32`
 * type would produce here). Every real call site now uses this shared
 * header (game/SwingAndYAxisMovementStates.c,
 * game/UpdateCorridorFollowMovementStates.c, game/CommitSwingHitReaction.c,
 * game/UpdateHoleCompletionMovementState.c,
 * game/DispatchAttractModeAimReaction.c, game/UpdateChampionSwingPhase.c)
 * - fixed 2026-09-24; several of the old per-file local externs had
 * genuinely wrong types (`f32`/`s32` instead of the real pointer, or a
 * missing argument entirely).
 */
void InitRumbleChannelPattern(void *a, s32 b, f32 c, f32 d, f32 e, f32 f);

#endif

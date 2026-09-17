#ifndef _GAME_MAYBEAPPENDACTORHISTORYENTRY
#define _GAME_MAYBEAPPENDACTORHISTORYENTRY

#include <dolphin/types.h>

/* Real argument VALUES/order (void *actor, {u16 a}, {s32 b}, f32 c),
 * confirmed via ground-truth disasm at every one of this function's own
 * call sites (game/MaybeAppendActorHistoryEntry.c, game/fn_80035650.c,
 * game/ActorEventHandlerCluster_8002C040.c, game/DispatchChampionBallMarker.c) -
 * supersedes 2 disagreeing pre-existing guesses that both had the wrong
 * 3rd/4th argument order (the former include/game/fn_8002F544.h, and
 * game/DispatchChampionBallMarker.c's own local extern).
 *
 * Declared here as `u16`/`s32`, NOT the callee's own narrower `s16`/`s8`
 * parameter storage types, even though those narrower types are what
 * the callee's own body semantically treats them as (see game/
 * MaybeAppendActorHistoryEntry.c's own definition) - the callee only
 * ever writes them out via truncating `sth`/`stb` stores, so a wider
 * caller-side type is bit-for-bit behaviorally identical (never loses
 * information the callee would have used) while matching every
 * confirmed call site's real disasm, which has NO `extsh`/`extsb`
 * conversion anywhere: retail's own source declared this function with
 * these wider parameter types, and it's the callee's internal stores -
 * not the caller-visible signature - that narrow the value. (A caller
 * with an s16/s8-typed prototype in scope, mismatched against the
 * value's natural width, forces a real, extra sign-extension
 * instruction at that call site that retail doesn't have - confirmed on
 * game/ActorEventHandlerCluster_8002C040.c's OpForwardIntShortFieldFloat
 * AndInt1, which regressed from TRUE 100% to 61.6% under the narrower
 * declaration; fixing the type got it to 70% (5 real word diffs, a
 * genuine remaining register-allocation tie - see that function's own
 * doc comment, including a real permuter attempt that found nothing
 * legitimate - not TRUE 100%.) See game/
 * MaybeAppendActorHistoryEntry.c's own top comment for the real function
 * body (a 3-parallel-array circular log append into actor+0x74's own
 * +0x10 sub-block). */
void MaybeAppendActorHistoryEntry(void *actor, u16 a, s32 b, f32 c);

#endif

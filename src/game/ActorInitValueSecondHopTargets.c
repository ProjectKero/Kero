#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ForwardToMaybeSafeCallFn80109248.h"
#include "game/fn_800CD028.h"
#include "game/fn_800CD068.h"

/* ForwardToUnlinkDebugMarkerEventNode's real signature is void(void) (game/sweep/sweep_800CD5B4.c)
 * - this file's own call forwards a dead arg, the same historical
 * mismatch pattern documented on several sibling files; kept local
 * rather than switching to the shared header. */
extern void ForwardToUnlinkDebugMarkerEventNode(s32 arg0);

/**
 * @note Address: 0x800CBD38
 * @note Size: 0xA0 (4 functions)
 * @note Match: 100% (fuzzy)
 *
 * Graduated out of game/sweep/sweep_800CBD38.c. 2 of these 4 functions have
 * confirmed real callers, already landed elsewhere in the project, that
 * place this whole cluster inside the g_actorEventOpcodeTable dispatch
 * mechanism (see include/game/ActorEventRecord.h) as second-hop targets -
 * i.e. these are what a first-hop table-entry forwarder calls, not
 * necessarily direct table entries themselves:
 *  - ForwardToFn800CD028 is called by game/ForwardVoidCallToThunk800CBD38.c's
 *    ForwardVoidCallToFn800CD028, itself "sandwiched between OpForwardActorInitValue36
 *    and OpForwardTwoValuesResult2 in retail's own layout" (that file's
 *    own comment).
 *  - ForwardToThunk800CD3A8 is called by game/OpForwardActorInitValue36.c's
 *    OpForwardActorInitValue36, explicitly documented there as
 *    "byte-for-byte identical shape to OpForwardActorInitValue... [the]
 *    same per-actor-type dispatch table".
 *  - ForwardOffsetToThunk800CD5B4 is called by game/PoolNodeReleaseHook.c's own type-0xD case
 *    (the shared pool-node release hook's per-actor-type dispatch).
 * fn_800CBD58 has no independently-landed caller yet, but sits
 * contiguously between the confirmed ones in retail's own address layout
 * with no gap, so is kept together in this file rather than split
 * further. All 4 forward onward to still-undecompiled functions
 * (fn_800CD028, fn_800CD068, ForwardToUnlinkDebugMarkerEventNode, ForwardToMaybeSafeCallFn80109248) - none of
 * those give back any additional field/name context yet.
 */
void ForwardToFn800CD028(void) {
    fn_800CD028();
}

void fn_800CBD58(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0xC);
    fn_800CD068(temp_r4, temp_r4, temp_r4 + 0x24, temp_r4 + 0x18, M2C_FIELD(arg0, f32 *, 4));
}

void ForwardOffsetToThunk800CD5B4(s32 *arg0) {
    ForwardToUnlinkDebugMarkerEventNode(arg0[29] + 4);
}

void ForwardToThunk800CD3A8(void) {
    ForwardToMaybeSafeCallFn80109248();
}

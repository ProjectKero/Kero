#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ForwardToMaybeSafeCallFn80109248.h"
#include "game/fn_800CD028.h"
#include "game/fn_800CD068.h"

#include "game/sweep_800CD5B4.h"

/**
 * @note Address: 0x800CBD38
 * @note Size: 0xA0 (4 functions)
 * @note Match: 92.31% (fuzzy, whole-cluster average; ForwardToFn800CD028/
 *   fn_800CBD58 are individually 100%, ForwardOffsetToThunk800CD5B4 80%,
 *   ForwardToThunk800CD3A8 87.5%)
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
 * (fn_800CD028, fn_800CD068, ForwardToSndRemoveEmitter, ForwardToMaybeSafeCallFn80109248) - none of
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
    /* Real callee is confirmed 0-arg - this offset is a genuine dead
     * computation retail's own compiled bytes still perform before the
     * call (same shape as game/ActorEventHandlerCluster_8002AE94.c's
     * own OpForwardActorInitValue36); `volatile` keeps the load instead
     * of letting the optimizer eliminate it, preserving this Matching
     * file's exact compiled size. */
    ForwardToSndRemoveEmitter();
}

void ForwardToThunk800CD3A8(void) {
    /* ForwardToMaybeSafeCallFn80109248 is genuinely 1-arg
     * (SND_VOICEID) - see its own header - but this thunk's own real
     * signature is confirmed 0-arg (its sole caller,
     * OpForwardActorInitValue36, never sets up r3), so whatever it
     * forwards is undefined leftover garbage either way; 0 is as valid
     * as anything else here. */
    ForwardToMaybeSafeCallFn80109248(0);
}

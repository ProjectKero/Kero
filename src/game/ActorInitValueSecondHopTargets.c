#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ForwardVoidCallToFn8010A114.h"
#include "game/fn_800CD028.h"
#include "game/fn_800CD068.h"

/* Thunk_800CD5B4's real signature is void(void) (game/sweep/sweep_800CD5B4.c)
 * - this file's own call forwards a dead arg, the same historical
 * mismatch pattern documented on several sibling files; kept local
 * rather than switching to the shared header. */
extern void Thunk_800CD5B4(s32 arg0);

/**
 * @note Address: 0x800CBD38
 * @note Size: 0xA0 (4 functions)
 * @note Match: 100%
 *
 * Graduated out of game/sweep/sweep_800CBD38.c. 2 of these 4 functions have
 * confirmed real callers, already landed elsewhere in the project, that
 * place this whole cluster inside the g_actorEventOpcodeTable dispatch
 * mechanism (see include/game/ActorEventRecord.h) as second-hop targets -
 * i.e. these are what a first-hop table-entry forwarder calls, not
 * necessarily direct table entries themselves:
 *  - Thunk_800CBD38 is called by game/ForwardVoidCallToThunk800CBD38.c's
 *    Thunk_8002B5E8, itself "sandwiched between MaybeForwardActorInitValue36
 *    and MaybeForwardTwoValuesResult2 in retail's own layout" (that file's
 *    own comment).
 *  - Thunk_800CBDB4 is called by game/MaybeForwardActorInitValue36.c's
 *    MaybeForwardActorInitValue36, explicitly documented there as
 *    "byte-for-byte identical shape to MaybeForwardActorInitValue... [the]
 *    same per-actor-type dispatch table".
 * The other 2 (fn_800CBD58, Thunk_800CBD8C) have no independently-landed
 * caller yet, but sit contiguously between the 2 confirmed ones in retail's
 * own address layout with no gap, so are kept together in one file rather
 * than split further. All 4 forward onward to still-undecompiled functions
 * (fn_800CD028, fn_800CD068, Thunk_800CD5B4, Thunk_800CD3A8) - none of
 * those give back any additional field/name context yet.
 */
void Thunk_800CBD38(void) {
 /* static */

    fn_800CD028();
}

void fn_800CBD58(void *arg0) {
 /* static */
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0xC);
    fn_800CD068(temp_r4, temp_r4, temp_r4 + 0x24, temp_r4 + 0x18, M2C_FIELD(arg0, f32 *, 4));
}

void Thunk_800CBD8C(s32 *arg0) {
 /* static */

    Thunk_800CD5B4(arg0[29] + 4);
}

void Thunk_800CBDB4(void) {
 /* static */

    Thunk_800CD3A8();
}

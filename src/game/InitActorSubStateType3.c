#include <dolphin/types.h>
#include "game/InitActorSubStateType3.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"


/**
 * @note Address: 0x80087844
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Named the pooled float constant (0.0f) instead of a bare 0.0f
 * literal, closing the old anonymous-vs-named relocation gap. Writes into
 * ctx->0x74 (the established actor sub-state sub-struct, see e.g.
 * game/SetActorSubStateWord0x0.c): +0x10 = 3 (a type/state marker byte),
 * +0x14 = 0.0f, +0x18 = value, +0x1C = arg1, +0x20 = arg2. Called from
 * game/ForwardIntFloatWithZeros1.c's OpInitActorSubStateType3 (part of
 * g_keroNatives) as fn_80087844(list[-2], *(f32*)&list[-1], 0, 0) -
 * confirms the (ctx, value, arg1, arg2) parameter order via the EABI's
 * separate GPR/FPR argument counting (list[-2] to ctx/r3, the float to f1,
 * the two hardcoded zeros to r4/r5).
 */
void InitActorSubStateType3(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear) {
    MotionNodeState *sub = ctx->extraData;

    sub->u.follow.status = 3;
    sub->u.follow.elapsed = 0.0f;
    sub->u.follow.limit = value;
    *(SubStateHook *) &sub->u.follow.onLimit = onStart;
    *(SubStateHook *) &sub->u.follow.canFinish = isClear;
}

/**
 * @note Address: 0x80087868
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub - but NOT confirmed void(void). An empty function body
 * compiles to identical bytes regardless of declared parameter count (nothing
 * ever reads a parameter register), so the callee's own disassembly gives
 * ZERO evidence either way - a prior pass wrongly treated "empty body" as
 * proof of "no parameters." The only real evidence is the sole caller,
 * OpApplyActorInitValue35 (game/KeroNatives_8002A730.c), whose
 * OWN disasm genuinely sets up an argument in r3 before this call - real,
 * confirmed retail behavior. That's evidence FOR a real 1-arg signature, not
 * against one: same "dead-but-real parameter" pattern already established
 * elsewhere in this project (ReleasePoolNode, ProjectActorDecal)
 * where a real function genuinely takes an argument it never reads. Modeled
 * as such here - no more caller-side signature override needed.
 */
void ApplyActorInitValue35(s32 arg) {
}

/**
 * @note Address: 0x8008786C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets a byte at the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) +0x10 to 1 - retail-contiguous with
 * ApplyActorInitValue35 above but otherwise unrelated to it. Confirmed sole
 * caller is OpSetActorExtraDataByteFlag0x10
 * (game/KeroNatives_8002A730.c), one of the
 * per-actor-type dispatch table's forwarding wrappers.
 */
void SetActorExtraDataByteFlag0x10(void *actor) {
    MotionNodeState *extraData = ((Actor *) actor)->extraData;
    extraData->u.follow.status = 1;
}

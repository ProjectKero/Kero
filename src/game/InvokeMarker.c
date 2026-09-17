#include <dolphin/types.h>
#include "game/InvokeDebugMarkerWrapper.h"
#include "game/SoundBankState.h"

/* CONFIRMED via direct DOL byte read (.rodata:0x8014CC08, 3 big-endian
 * words): {0, 0, 0} - all-zero either as s32 or f32 (bit-identical in
 * both interpretations, so this doesn't disambiguate the declared s32
 * type against the alternative f32 reading suggested by `adjustedPos`,
 * the sibling vector passed alongside it to InvokeDebugMarkerWrapper). Confirms this
 * is a zero vector/color (likely a default marker position offset or
 * black default color), not a set of small nonzero flags. */
extern s32 lbl_8014CC08[3];

/**
 * @note Address: 0x800CD31C
 * @note Size: 0x8C
 * @note Match: 95.57%
 *
 * Copies the 3-word constant lbl_8014CC08 onto the stack, copies `pos`
 * onto the stack too with its Y component negated, and forwards both
 * copies - plus `flags16`/`flags8` and 2 floats - to
 * InvokeDebugMarkerWrapper (gated behind a debug/marker-enable flag at
 * -0x7698(r13), returning -1 immediately when unset - likely a
 * debug-visualization system left in retail but disabled by default).
 * 2 direct `bl` callers found (MaybeInvokeMarkerCallbackA/B, both
 * passing flags8=0x7F).
 *
 * `flags16`/`flags8` are NOT u16/u8 in this function's OWN signature -
 * they're plain s32 locals that get explicitly truncated (`clrlwi`)
 * right before forwarding to InvokeDebugMarkerWrapper's genuinely-narrow
 * u16/u8 parameters, reproducing retail's explicit clrlwi/mr dance.
 *
 * The trailing float arg is confirmed (ground-truth disasm at this
 * function's own `bl` site) to be g_songBankState.fieldC4, loaded
 * directly into f2 - not f1. This function's own single `lfs` never
 * touches f1 at all - InvokeDebugMarkerWrapper (and fn_80119718 beneath
 * it) really takes 2 float parameters, confirmed via fn_80119718's own
 * prologue (`fmr f30,f1` / `fmr f29,f2`, stored to +0x2C/+0x38 of the
 * record it builds).
 *
 * IMPORTANT: the first float (f1/+0x2C) is NOT dead/uninitialized -
 * it's a real, confirmed argument that THIS function's own 2 callers
 * (MaybeInvokeMarkerCallbackA/B) never explicitly set because neither
 * touches floating-point at all (confirmed via their own bodies,
 * 0x800CC28C/0x800CC2B0 - pure integer wrappers, zero FP instructions).
 * Ground-truth disasm at ~40 of THEIR real callers (game/
 * UpdateYBlendMovementState.c, UpdateCorridorGroundNormalMovementState.c,
 * UpdateHoleCompletionMovementState.c, UpdateYWindowMovementState.c,
 * UpdateCorridorFollowMovementState.c, UpdateSwingCorridorMovementState.c,
 * UpdateSwingRotationMovementState.c, UpdateHitReactionMovementState.c,
 * UpdateChampionSwingPhase.c, DispatchChampionBallMarker.c,
 * DispatchAttractModeAimReaction.c, ActorEventHandlerCluster_8002AE94.c,
 * fn_80035650.c, fn_8004ADBC.c - 14 files, ~43 real call sites) shows
 * the overwhelming majority explicitly load f1 with a literal constant
 * (100.0f at every sampled address) immediately before calling
 * MaybeInvokeMarkerCallbackA/B - a real hidden argument riding
 * unclobbered through 3 full call layers, not garbage. At least one of
 * those callers (UpdateChampionSwingPhase.c) is currently NonMatching
 * (84.61%) - this is a real, uncredited candidate contributor to that
 * residual, not yet chased. NOT YET FIXED PROJECT-WIDE: widening
 * MaybeInvokeMarkerCallbackA/B's shared header
 * (include/game/InvokeMarkerCallbackA.h) requires updating all 14
 * dependent caller files in the same change (a real prototype forces
 * exact arg-count matching) - flagged as a dedicated follow-up, see
 * [[kero-undecompiled-leads]]. Modeled here for now via a plain local
 * read at its implicit register-resident value, matching THIS file's
 * own 2 real callers (which also don't thread it through yet) - not a
 * claim that the value is meaningless, just that it isn't modeled as an
 * explicit C parameter at this layer yet.
 *
 * Residual: adding the 2nd float parameter shifts this function's own
 * register allocation for the unrelated lbl_8014CC08-copy loop (r8-vs-r9
 * role swap, plus a deferred flags8 clrlwi) - a "reuse register across a
 * call for 2 different purposes" class tie-break. Tried several
 * declaration-order/statement-order/block-scope permutations by hand and
 * a decomp-permuter run (~170 candidates, best score 10, never reached a
 * verified 0) with no improvement; left as a NonMatching residual.
 */
void MaybeInvokeMarker(s32 flags16, void *pos, s32 flags8) {
    f32 adjustedPos[3];
    s32 copy[3];
    f32 uninitializedFloat;

    copy[0] = lbl_8014CC08[0];
    copy[1] = lbl_8014CC08[1];
    copy[2] = lbl_8014CC08[2];

    adjustedPos[0] = ((f32 *) pos)[0];
    adjustedPos[1] = -((f32 *) pos)[1];
    adjustedPos[2] = ((f32 *) pos)[2];

    InvokeDebugMarkerWrapper(0, adjustedPos, copy, 0, (u16) flags16, (u8) flags8, 0, 0, uninitializedFloat, g_songBankState.fieldC4);
}

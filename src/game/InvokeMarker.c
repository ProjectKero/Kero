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
 * @note Match: 100%
 *
 * Copies the 3-word constant lbl_8014CC08 onto the stack, copies `pos`
 * onto the stack too with its Y component negated, and forwards both
 * copies - plus `flags16`/`flags8`/`extraFloat` and
 * g_songBankState.fieldC4 - to InvokeDebugMarkerWrapper (gated behind a
 * debug/marker-enable flag at -0x7698(r13), returning -1 immediately
 * when unset - likely a debug-visualization system left in retail but
 * disabled by default). 2 direct `bl` callers found
 * (MaybeInvokeMarkerCallbackA/B, both passing flags8=0x7F).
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
 * `extraFloat` (f1/+0x2C) is a real, confirmed argument, NOT dead or
 * uninitialized - it's threaded straight through from
 * MaybeInvokeMarkerCallbackA/B's own callers (see game/
 * InvokeMarkerCallbackA.c), neither of which touches floating-point at
 * all (confirmed via their own bodies, 0x800CC28C/0x800CC2B0 - pure
 * integer wrappers, zero FP instructions), which is why the value used
 * to ride unclobbered through 3 call layers before this session's fix
 * threaded it explicitly. Ground-truth disasm across ~40 real call
 * sites in 14 already-landed caller files (UpdateYBlendMovementState.c,
 * UpdateCorridorGroundNormalMovementState.c,
 * UpdateHoleCompletionMovementState.c, UpdateYWindowMovementState.c,
 * UpdateCorridorFollowMovementState.c, UpdateSwingCorridorMovementState.c,
 * UpdateSwingRotationMovementState.c, UpdateHitReactionMovementState.c,
 * UpdateChampionSwingPhase.c, DispatchChampionBallMarker.c,
 * DispatchAttractModeAimReaction.c, ActorEventHandlerCluster_8002AE94.c,
 * fn_80035650.c, fn_8004ADBC.c) shows most pass the literal 100.0f, but
 * not all - DispatchAttractModeAimReaction.c and fn_8004ADBC.c pass
 * 20.0f instead; exact semantic purpose still unconfirmed. Widening this
 * function's own signature to take the real value (instead of the
 * previous `uninitializedFloat` local hack) closed this function to
 * TRUE 100% - the register-allocation residual documented in earlier
 * revisions of this comment was an artifact of the WRONG (uninitialized
 * local) modeling, not a real tie-break.
 */
void MaybeInvokeMarker(s32 flags16, void *pos, s32 flags8, f32 extraFloat) {
    f32 adjustedPos[3];
    s32 copy[3];

    copy[0] = lbl_8014CC08[0];
    copy[1] = lbl_8014CC08[1];
    copy[2] = lbl_8014CC08[2];

    adjustedPos[0] = ((f32 *) pos)[0];
    adjustedPos[1] = -((f32 *) pos)[1];
    adjustedPos[2] = ((f32 *) pos)[2];

    InvokeDebugMarkerWrapper(0, adjustedPos, copy, 0, (u16) flags16, (u8) flags8, 0, 0, extraFloat, g_songBankState.fieldC4);
}

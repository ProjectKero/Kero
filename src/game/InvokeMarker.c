#include <dolphin/types.h>
#include "game/InvokeDebugMarkerWrapper.h"

/* CONFIRMED via direct DOL byte read (.rodata:0x8014CC08, 3 big-endian
 * words): {0, 0, 0} - all-zero either as s32 or f32 (bit-identical in
 * both interpretations, so this doesn't disambiguate the declared s32
 * type against the alternative f32 reading suggested by `adjustedPos`,
 * the sibling vector passed alongside it to InvokeDebugMarkerWrapper). Confirms this
 * is a zero vector/color (likely a default marker position offset or
 * black default color), not a set of small nonzero flags. */
extern s32 lbl_8014CC08[3];
extern u8 g_songBankState[0x480];

/**
 * @note Address: 0x800CD31C
 * @note Size: 0x8C
 * @note Match: 99.86%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the stack layout is modeled as 2 adjacent local arrays). Copies the
 * 3-word constant lbl_8014CC08 onto the stack, copies `pos` onto the
 * stack too with its Y component negated, and forwards both copies -
 * plus `flags16`/`flags8` and a float read from g_songBankState+0xC4 -
 * to InvokeDebugMarkerWrapper (still auto-blob passthrough, not independently
 * landed; itself gated behind a debug/marker-enable flag at
 * -0x7698(r13), returning -1 immediately when unset - likely a
 * debug-visualization system left in retail but disabled by default).
 * 2 direct `bl` callers found (MaybeInvokeMarkerCallbackA/B, both
 * passing flags8=0x7F).
 *
 * NonMatching: 1/35 words differ (was length-differing, 16/35, before
 * the real fix). The real fix: `flags16`/`flags8` are NOT u16/u8 in
 * this function's OWN signature - they're plain s32 locals that get
 * explicitly truncated (`clrlwi`) right before forwarding to
 * InvokeDebugMarkerWrapper's genuinely-narrow u16/u8 parameters. With u16/u8
 * declared directly on MaybeInvokeMarker's own parameters, MWCC trusted
 * the ABI-guaranteed zero-extension and skipped the truncation
 * entirely (wrong instruction count/shape); declaring them s32 here and
 * casting only at the call site reproduces retail's explicit
 * clrlwi/mr dance exactly, including saving flags8 (r5) to r10 before
 * r5 gets reused for the `copy` stack address.
 *
 * Remaining 1-word gap: retail loads the trailing float arg into f2,
 * this compile uses f1. Only one `lfs` exists in the entire function
 * (no other float is ever materialized), so this isn't a missing
 * float argument becoming visible in the assembly - either InvokeDebugMarkerWrapper's
 * real prototype has an earlier dead/unused float parameter (never
 * read by the callee, so retail never bothers to load anything into
 * f1) or there's an FPR-numbering quirk tied to this call using all 8
 * GPR argument slots (r3-r10) before the float. Can't resolve further
 * without independently decompiling InvokeDebugMarkerWrapper itself (out of scope
 * here - it's still full auto-blob passthrough).
 *
 * decomp-permuter (isolated single-function scaffold, base.c verified to
 * contain only this function + externs, compile.sh flags verified
 * byte-identical to the real build incl. -use_lmw_stmw on) was run against
 * this residual on 2026-09-10: 3 foreground runs, -j 16 then -j 16 then
 * -j 20, genetic/population mode (project default), stall-timeouts of
 * 480s/600s/400s, totaling ~86,000 iterations over ~25 minutes wall-clock.
 * No candidate ever beat the base score across all 3 runs (no output
 * candidate dirs were produced) - the f1-vs-f2 slot is never perturbed away from
 * f1 by any local rewrite the permuter tries, consistent with the gap
 * being a real callee-signature/ABI question (InvokeDebugMarkerWrapper) rather than
 * something reachable from this function's own source shape. Confirmed
 * via rawdiff, still a residual.
 *
 * 2026-09-10: tested the `kero_fn_80119b10_missing_10th_arg` memory's
 * theory directly - added a real, unused, deliberately-uninitialized
 * `f32 unusedFloat` 9th parameter to InvokeDebugMarkerWrapper (ahead of the existing
 * float), forwarded unchanged into fn_80119718's own extern prototype.
 * This DOES fix the f1-vs-f2 root cause exactly as predicted (the real
 * float arg lands in f2, byte-identical to retail, and InvokeDebugMarkerWrapper
 * itself stays a confirmed 100% match with the extra parameter added -
 * so the ABI theory is correct) - but it perturbs this function's own
 * GPR register allocation for the surrounding `lbl_8014CC08` address
 * temp/zero-immediate stores (r8-vs-r9 role swap, same "reuse register
 * across a call for 2 different purposes" class already confirmed
 * unfixable elsewhere in this project, e.g.
 * OpRecordLevelTransitionValueSlot), regressing 1/35 raw word diffs to
 * 8/35. Tried 3 local declaration-order permutations and 1 statement-order
 * swap chasing the new GPR residual - all either no-ops or regressions
 * (worst: 26/35). Reverted to the simpler 1-word-residual form since the
 * argument-count fix is not independently verifiable (fn_80119718 is
 * still full auto-blob passthrough) and nets a worse match here; the
 * finding itself remains correct and is preserved in the
 * kero_fn_80119b10_missing_10th_arg memory for whoever independently
 * decompiles fn_80119718 next.
 */
void MaybeInvokeMarker(s32 flags16, void *pos, s32 flags8) {
    f32 adjustedPos[3];
    s32 copy[3];

    copy[0] = lbl_8014CC08[0];
    copy[1] = lbl_8014CC08[1];
    copy[2] = lbl_8014CC08[2];

    adjustedPos[0] = ((f32 *) pos)[0];
    adjustedPos[1] = -((f32 *) pos)[1];
    adjustedPos[2] = ((f32 *) pos)[2];

    InvokeDebugMarkerWrapper(0, adjustedPos, copy, 0, (u16) flags16, (u8) flags8, 0, 0, *(f32 *) (g_songBankState + 0xC4));
}

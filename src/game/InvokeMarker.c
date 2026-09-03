#include <dolphin/types.h>

extern s32 fn_80119B10(s32 a, f32 *pos, s32 *copy, s32 b, u16 flags16, u8 flags8, s32 c, s32 d, f32 e);
/* CONFIRMED via direct DOL byte read (.rodata:0x8014CC08, 3 big-endian
 * words): {0, 0, 0} - all-zero either as s32 or f32 (bit-identical in
 * both interpretations, so this doesn't disambiguate the declared s32
 * type against the alternative f32 reading suggested by `adjustedPos`,
 * the sibling vector passed alongside it to fn_80119B10). Confirms this
 * is a zero vector/color (likely a default marker position offset or
 * black default color), not a set of small nonzero flags. */
extern s32 lbl_8014CC08[3];
extern u8 lbl_80269A00[0x480];

/**
 * @note Address: 0x800CD31C
 * @note Size: 0x8C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the stack layout is modeled as 2 adjacent local arrays). Copies the
 * 3-word constant lbl_8014CC08 onto the stack, copies `pos` onto the
 * stack too with its Y component negated, and forwards both copies -
 * plus `flags16`/`flags8` and a float read from lbl_80269A00+0xC4 -
 * to fn_80119B10 (still auto-blob passthrough, not independently
 * landed; itself gated behind a debug/marker-enable flag at
 * -0x7698(r13), returning -1 immediately when unset - likely a
 * debug-visualization system left in retail but disabled by default).
 * 2 direct `bl` callers found (MaybeInvokeMarkerCallbackA/B, both
 * passing flags8=0x7F).
 *
 * NonMatching: length differs (136 here vs retail's 140) and most of
 * the body differs in raw bytes, though every global/call reference is
 * present and correctly ordered (confirmed via the relocation list).
 * Tried reordering the 2 local array declarations - no change, so this
 * is a deeper structural/stack-layout gap than a simple register tie-
 * break, not chased further this pass.
 */
void MaybeInvokeMarker(u16 flags16, void *pos, u8 flags8) {
    f32 adjustedPos[3];
    s32 copy[3];

    copy[0] = lbl_8014CC08[0];
    copy[1] = lbl_8014CC08[1];
    copy[2] = lbl_8014CC08[2];

    adjustedPos[0] = ((f32 *) pos)[0];
    adjustedPos[1] = -((f32 *) pos)[1];
    adjustedPos[2] = ((f32 *) pos)[2];

    fn_80119B10(0, adjustedPos, copy, 0, flags16, flags8, 0, 0, *(f32 *) (lbl_80269A00 + 0xC4));
}

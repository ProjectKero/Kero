#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_801087D0.h"
#include "game/IsSlotRecordLinked.h"
#include "dsp/fn_8011C84C.h"

/* Same 0x404-byte-stride per-voice sound-object record as dsp/fn_80107990.c
 * (base `lbl_8029C5D8`, indexed `arg0 * 0x404`) - this function shares
 * several of that function's own already-documented fields (+0x34 active
 * flag, +0x114/+0x118 flag-word pair, +0x170 envelope-follower value,
 * +0xA8 one-shot "just allocated" flag, +0x214 dirty-flags word) plus its
 * exact epilogue (clear +0xA8, force +0x214 to 0x1FFF). Struct layout
 * still almost entirely unconfirmed - accessed via raw byte offsets
 * (M2C_FIELD) matching real disasm load/store widths exactly. */
extern void *lbl_8029C5D8;
extern s64 lbl_8029C5E8; /* same real 64-bit OSTime global documented in dsp/fn_80107990.c */

/* Not-yet-decompiled sibling callees in this same audio-engine subsystem -
 * signatures confirmed via ground-truth disasm of each call site (argument
 * registers/return-value truncation width), not just m2c's own guesses. */
extern u8 GetDebugMarkerActiveSlotIndex(void);
extern void MaybeSetSlotRecordField0x1C(s32 slot, u32 value, u8 kind);
extern u16 fn_8011C6E4(void *obj);
extern u16 fn_8011C72C(void *obj, s32 mask, s32 flags);
extern s32 fn_8011C774(void *obj);
extern u16 fn_8011C8DC(void *obj, f32 a, f32 b, f32 c);
extern u16 fn_8011C924(void *obj, f32 a, f32 b);
extern u16 fn_8011C96C(void *obj, f32 a);
extern u16 fn_8011C9B4(void *obj, f32 a, f32 b, f32 c);
extern s16 fn_8011C9FC(void *obj);
extern void fn_8011DB34(s32 slot, u8 a, s32 b, u32 c, f32 d, f32 e, f32 f, f32 g);

/* The real 0x20-slot, 0x30-byte-stride voice-fade table - same object
 * already fully declared/documented in game/MaybeStartVoiceFade.c (per-slot
 * +0x0 f32 "current" = live/interpolated fade value, the very field that
 * comment says is "read by some other (not yet found) per-frame
 * fade-processing routine" - this function is that routine). This function
 * additionally reads a not-yet-named +0x14 float from the same slot. */
extern u8 lbl_8027DDC4[0x600];
extern u8 lbl_8027E3C4[0x40]; /* real per-index byte fade/scale table, already declared in dsp/MaybeAllocateSoundObject.c; 0xFF here means "no override" */
extern s32 lbl_8029C5D4; /* real role unconfirmed - bit 0/1 gate the reverb/chorus-send computation below */

extern f32 lbl_8029FB58;
extern f32 lbl_8029FB5C;
extern f32 lbl_8029FB60;
extern f32 lbl_8029FB64;
extern f32 lbl_8029FB68;
extern f32 lbl_8029FB6C;
extern f32 lbl_8029FB70;
extern f32 lbl_8029FB74;
extern f32 lbl_8029FB78;

/* Retail compiles every one of this function's "flags" checks as a flat,
 * branchless AND/XOR/OR sequence testing BOTH +0x118 and +0x114 words at
 * once, exactly like dsp/fn_80107990.c's own FLAG_TEST idiom - reproduced
 * textually here for the same reason (MWCC folds a literal-0 side away
 * when the same logic is written as a plain short-circuit `&&`/`||`). */
#define FLAG_TEST(f1, m1, e1, f2, m2, e2) \
    ((((f1) & (m1)) ^ (e1)) | (((f2) & (m2)) ^ (e2)))

/**
 * @note Address: 0x801080D4
 * @note Size: 0x6FC
 *
 * First-time decompile via m2c + ground-truth disasm cross-check of a
 * previously fully-unclaimed gap immediately preceding game/fn_801087D0.c
 * in the address space. Per-frame update for the same per-voice
 * sound-object record dsp/fn_80107990.c updates (pitch); this function
 * computes the voice's volume/pan/send-level side instead. Runs only if
 * the voice is active (`IsSlotRecordLinked(arg0)` or the record's own
 * +0x34 flag is nonzero - m2c had misattributed this call's argument to
 * the raw `lbl_8029C5D8` table-base global instead of `arg0`, corrected
 * via disasm: r3 still holds `arg0` unmodified at the `bl
 * IsSlotRecordLinked` site).
 *
 *  - advances a 2nd, independent 64-bit OSTime-shaped "last update time"
 *    accumulator at +0x2C:+0x30 (same real global pair and same
 *    subfc/subfe 64-bit-subtract-then-truncate-to-32-bits idiom as
 *    fn_80107990's own +0x24:+0x28 pair, confirmed via disasm - not the
 *    naive 2-independent-32-bit-field translation m2c initially guessed).
 *  - if a flags bit gates it, advances a level-follower value at +0x19C
 *    toward a target at +0x198 by a per-frame rate (+0x194 - can be
 *    negative, meaning "decreasing"), clamping at the target and clearing
 *    the gating bit + latching the result into a snapshot at +0x154 when
 *    it arrives; otherwise the gate re-evaluates from a different flag bit.
 *  - looks up a per-voice base volume curve from the real voice-fade table
 *    (game/MaybeStartVoiceFade.c's own `lbl_8027DDC4`, 0x20 slots of 0x30
 *    bytes each) - slot `unk11E`'s own confirmed +0x0 "current" fade value
 *    times its own not-yet-named +0x14 float, times a 2nd, fixed slot's
 *    +0x0 "current" value (slot 0x15 or 0x16, selected by `unk11D != 0` -
 *    these look like 2 reserved "master" fade slots, distinct from the
 *    regular per-voice ones MaybeStartVoiceFade's own sentinel channel
 *    values address), optionally scaled again by `lbl_8027E3C4[unk120]`
 *    (dsp/MaybeAllocateSoundObject.c's own real per-index fade table, 0xFF
 *    = no override here) - caches the result at +0x15C and flags a change.
 *  - if a tremolo-depth pair (+0x16C/+0x16E) is nonzero, calls
 *    fn_8011C84C/fn_8011C9FC for an LFO depth/phase, decays a tremolo
 *    envelope at +0x168 toward a computed target, and folds it into the
 *    running volume scale.
 *  - unless `lbl_8029C5D4` bit 0 is set (an "override" mode that forces a
 *    fixed reverb-send +0x160=0x400000 / chorus-send +0x164=0), computes
 *    a reverb send level (+0x160, via fn_8011C72C + the +0x170
 *    envelope-follower value fn_80107990 maintains) and, if bit 1 is also
 *    set, a chorus send level (+0x164, via fn_8011C774) - both clamped to
 *    [0, 0x7F0000].
 *  - if anything above changed (or dirty-flags +0x214 bits 0xF01 are
 *    already set), computes a final linear volume/pan/send mix through a
 *    chain of fn_8011C6E4/fn_8011C924/fn_8011C8DC/fn_8011C9B4/fn_8011C96C
 *    calls (each returning a curve-shaped u16 scale applied to the
 *    running float), writes the result to +0x400 and forwards the full
 *    mix to fn_8011DB34(arg0, +0x192, +0x160, +0x164, ...).
 *  - independent of the active gate, decays a countdown at +0x110 by
 *    `+0x10E * elapsed` (clamped to 0) and forwards it to
 *    MaybeSetSlotRecordField0x1C alongside the +0x10C byte.
 *  - notifies fn_801087D0(record, 1, (5 - GetDebugMarkerActiveSlotIndex())
 *    << 8) - a "commit volume" notification into the same bucketed
 *    doubly-linked list fn_80107990's own "commit pitch" call
 *    (fn_801087D0(obj, 0, 0xF00)) uses, confirming both functions feed a
 *    shared per-frame dirty-voice dispatch mechanism.
 *  - finally, the exact same epilogue as fn_80107990: clears the one-shot
 *    "just allocated" flag at +0xA8 and forces +0x214's dirty bits back to
 *    0x1FFF the first time this voice is serviced after allocation.
 *
 * NonMatching, 73.38926% fuzzy match (report.json). First-pass structural
 * decompile of a large (0x6FC byte), float-heavy function - every field
 * offset/call argument/global reference verified against ground-truth
 * disasm, including the 2 real bugs in m2c's initial guess described
 * above, but exact register-level match not yet chased instruction-by-
 * instruction given the size (matching fn_80107990's own accepted
 * precedent of landing a real, honest, structurally-verified NonMatching
 * decompile rather than blocking on 100% for a function this large).
 */
void fn_801080D4(s32 arg0) {
    void *obj = (u8 *) lbl_8029C5D8 + arg0 * 0x404;

    if (IsSlotRecordLinked(arg0) != 0 || M2C_FIELD(obj, u32 *, 0x34) != 0) {
        s64 curTime = lbl_8029C5E8;
        s32 elapsed;
        s32 flags1;
        s32 flags2;
        s32 changed;
        f32 curveScale;
        f32 tremoloScale;

        elapsed = (s32) (curTime - M2C_FIELD(obj, s64 *, 0x2C));
        M2C_FIELD(obj, s64 *, 0x2C) = curTime;

        flags1 = M2C_FIELD(obj, s32 *, 0x114);
        flags2 = M2C_FIELD(obj, s32 *, 0x118);

        if (FLAG_TEST(flags2, 0x8000, 0, flags1, 0, 0) != 0) {
            s32 rate = M2C_FIELD(obj, s32 *, 0x194);
            s32 target = M2C_FIELD(obj, s32 *, 0x198);

            M2C_FIELD(obj, s32 *, 0x19C) += rate * (elapsed >> 8);
            if (rate < 0) {
                if (target >= M2C_FIELD(obj, s32 *, 0x19C)) {
                    M2C_FIELD(obj, s32 *, 0x19C) = target;
                    M2C_FIELD(obj, s32 *, 0x118) &= ~0x8000;
                    M2C_FIELD(obj, s32 *, 0x114) &= ~0;
                }
            } else {
                if (target <= M2C_FIELD(obj, s32 *, 0x19C)) {
                    M2C_FIELD(obj, s32 *, 0x19C) = target;
                    M2C_FIELD(obj, s32 *, 0x118) &= ~0x8000;
                    M2C_FIELD(obj, s32 *, 0x114) &= ~0;
                }
            }
            changed = 1;
            M2C_FIELD(obj, s32 *, 0x154) = M2C_FIELD(obj, s32 *, 0x19C);
        } else {
            changed = FLAG_TEST(flags2, 0, 0, flags1, 0x1000, 0) != 0;
        }
        M2C_FIELD(obj, s32 *, 0x118) &= ~0;
        M2C_FIELD(obj, s32 *, 0x114) &= ~0x1000;

        {
            u8 curveIdx2 = M2C_FIELD(obj, u8 *, 0x120);
            s32 curveIdx1 = M2C_FIELD(obj, u8 *, 0x11E);
            s32 altIdx = (M2C_FIELD(obj, u8 *, 0x11D) != 0) + 0x15;
            u8 *slot1 = &lbl_8027DDC4[curveIdx1 * 0x30];
            u8 *slotAlt = &lbl_8027DDC4[altIdx * 0x30];
            f32 base = M2C_FIELD(slot1, f32 *, 0x14) * M2C_FIELD(slot1, f32 *, 0x0) *
                M2C_FIELD(slotAlt, f32 *, 0x0);

            if (curveIdx2 != 0xFF) {
                curveScale = lbl_8029FB58 * (base * (f32) lbl_8027E3C4[curveIdx2]);
            } else {
                curveScale = base;
            }
        }
        if (curveScale != M2C_FIELD(obj, f32 *, 0x15C)) {
            M2C_FIELD(obj, f32 *, 0x15C) = curveScale;
            changed = 1;
        }

        tremoloScale = lbl_8029FB5C * (f32) M2C_FIELD(obj, s32 *, 0x154);
        if ((M2C_FIELD(obj, u16 *, 0x16C) | M2C_FIELD(obj, u16 *, 0x16E)) != 0) {
            u16 depth = fn_8011C84C(obj);
            f32 tremEnv = M2C_FIELD(obj, f32 *, 0x168);
            f32 phaseScale = lbl_8029FB60 * (f32) (0x2000 - ((0x2000 - ((s32) fn_8011C9FC(obj) - 0x2000)) >> 1));
            f32 target = lbl_8029FB64 * ((f32) M2C_FIELD(obj, u16 *, 0x16C) *
                (lbl_8029FB68 - (lbl_8029FB6C * ((f32) depth * (f32) (0x1000 - M2C_FIELD(obj, u16 *, 0x16E))))));

            if (tremEnv < target) {
                tremEnv += lbl_8029FB70;
                M2C_FIELD(obj, f32 *, 0x168) = tremEnv;
                if (tremEnv > target) {
                    M2C_FIELD(obj, f32 *, 0x168) = target;
                }
            } else if (tremEnv > target) {
                tremEnv -= lbl_8029FB70;
                M2C_FIELD(obj, f32 *, 0x168) = tremEnv;
                if (tremEnv < target) {
                    M2C_FIELD(obj, f32 *, 0x168) = target;
                }
            }
            changed = 1;
            tremoloScale *= lbl_8029FB68 - (phaseScale * (lbl_8029FB68 - M2C_FIELD(obj, f32 *, 0x168)));
        }

        if (!(lbl_8029C5D4 & 1)) {
            if ((FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0, 0, M2C_FIELD(obj, s32 *, 0x114), 0x2000, 0) != 0) ||
                (M2C_FIELD(obj, s32 *, 0x214) & 6)) {
                s32 oldFlags1 = M2C_FIELD(obj, s32 *, 0x114);
                s32 send;

                M2C_FIELD(obj, s32 *, 0x118) &= ~0;
                M2C_FIELD(obj, s32 *, 0x114) = oldFlags1 & ~0x2000;

                send = M2C_FIELD(obj, s32 *, 0x170) +
                    (((s32) fn_8011C72C(obj, -0x2001, oldFlags1) - 0x2000) << 9);
                M2C_FIELD(obj, s32 *, 0x160) = (send < 0) ? 0 : (send > 0x7F0000 ? 0x7F0000 : send);

                if (lbl_8029C5D4 & 2) {
                    u32 chorus = M2C_FIELD(obj, u32 *, 0x174) + ((fn_8011C774(obj) << 9) & 0x01FFFE00);
                    M2C_FIELD(obj, u32 *, 0x164) = chorus;
                    if (chorus > 0x7F0000U) {
                        M2C_FIELD(obj, u32 *, 0x164) = 0x7F0000U;
                    }
                } else {
                    M2C_FIELD(obj, u32 *, 0x164) = 0U;
                }
                changed = 1;
            } else if (!(lbl_8029C5D4 & 2)) {
                M2C_FIELD(obj, u32 *, 0x164) = 0U;
            }
        } else {
            M2C_FIELD(obj, s32 *, 0x160) = 0x400000;
            M2C_FIELD(obj, u32 *, 0x164) = 0U;
            changed |= FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0, 0, M2C_FIELD(obj, s32 *, 0x114), 0x2000, 0) != 0;
            M2C_FIELD(obj, s32 *, 0x118) &= ~0;
            M2C_FIELD(obj, s32 *, 0x114) &= ~0x2000;
        }

        if ((changed != 0) || (M2C_FIELD(obj, s32 *, 0x214) & 0xF01)) {
            f32 baseVol = (f32) fn_8011C6E4(obj);
            f32 mix1 = tremoloScale * curveScale * baseVol;
            f32 out1 = lbl_8029FB74 * mix1;
            f32 mix2 = out1 * (f32) fn_8011C924(obj, mix1, baseVol);
            f32 out2 = lbl_8029FB74 * mix2;
            f32 mix3 = (f32) M2C_FIELD(obj, u8 *, 0x190) * out2;
            f32 pan1 = lbl_8029FB58 * mix3;
            f32 mix4 = tremoloScale * (f32) fn_8011C8DC(obj, mix3, out2, mix2);
            f32 out4 = lbl_8029FB74 * mix4;
            f32 sum4 = out4 + pan1;
            f32 pan2 = (lbl_8029FB58 * (f32) M2C_FIELD(obj, u8 *, 0x191)) + sum4;
            f32 mix5 = out1 * (f32) fn_8011C9B4(obj, sum4, out4, mix4);
            f32 out5 = lbl_8029FB74 * mix5;
            f32 mix6 = tremoloScale * (f32) fn_8011C96C(obj, mix5);

            M2C_FIELD(obj, s16 *, 0x400) = (s16) (lbl_8029FB78 * out1);
            fn_8011DB34(arg0, M2C_FIELD(obj, u8 *, 0x192), M2C_FIELD(obj, s32 *, 0x160),
                M2C_FIELD(obj, u32 *, 0x164), out1, pan2, (lbl_8029FB74 * mix6) + out5, mix6);
        }

        {
            s32 countdown = M2C_FIELD(obj, s32 *, 0x110);
            if (countdown != 0) {
                s32 next = countdown - M2C_FIELD(obj, u16 *, 0x10E) * elapsed;
                u8 kind = M2C_FIELD(obj, u8 *, 0x10C);

                if (next < 0) {
                    next = 0;
                }
                M2C_FIELD(obj, s32 *, 0x110) = next;
                MaybeSetSlotRecordField0x1C(arg0, (((u32) next >> 15) & 0x00FFFFFF) | ((u32) kind << 24), kind);
            }
        }

        fn_801087D0(obj, 1, (5 - GetDebugMarkerActiveSlotIndex()) << 8);
    }

    if (M2C_FIELD(obj, u8 *, 0xA8) != 0) {
        M2C_FIELD(obj, u8 *, 0xA8) = 0;
        M2C_FIELD(obj, s32 *, 0x214) = 0x1FFF;
    }
}

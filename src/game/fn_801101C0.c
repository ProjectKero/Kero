#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8010CFB8.h"
#include "game/fn_80113368.h"
#include "game/fn_8011C1CC.h"
#include "game/fn_8011D2CC.h"
#include "game/SoundRandom.h"
#include "dsp/fn_8011BCEC.h"
#include "dsp/fn_8011C84C.h"
#include "game/InvokeListEntryKind2.h"
#include "game/ResetTimestampsAndInvokeListEntryKinds0And1.h"

/**
 * @file
 * The master per-actor `(ctx, event)` dispatcher (0x801101C0-0x80111118,
 * 0xF58 bytes) - the largest previously-unclaimed function in the whole
 * project. Called once per node from game/ActorNodeExpiryScan_80111118.c's
 * LIFO-list walk. Every sibling cluster file in this gap
 * (AdjustClampedFieldFromEvent.c, PercentEffectHandlerCluster_8010E8BC.c,
 * ActorEventVoiceHandlerCluster_8010D730.c, ActorEventFieldOpCluster_
 * 8010FAB4.c, ActorEventEffectRecordCluster_8010F5F0.c,
 * ActorNodeListCluster_80111268.c) is a handler this dispatcher forwards
 * to - none of those files' own doc comments were speculating about a
 * dispatcher that doesn't exist; this is it.
 *
 * Shape:
 * 1. Lazy one-time init, gated on a bit test/set against ctx+0x118/0x114
 *    (same "already applied" and/xor/or idiom as the sibling clusters):
 *    resets ~50 fields to defaults (a big flat initializer block m2c
 *    already gets right structurally, low risk).
 * 2. A loop (`lbl_8029C658` counts iterations, hard-capped at 0x20/32):
 *    reads two u32 words from `ctx->unk38` (a per-actor cursor into an
 *    8-byte-stride event stream, advanced by 8 each iteration) into a
 *    shared 8-byte scratch record `lbl_8029C640` (word0 at +0, word1 at
 *    +4, and one individually-addressed byte at +6 used only by case
 *    0x7), extracts the low 7 bits of word0 as a 0-0x71 opcode, and
 *    switches on it via `jumptable_8025B1C0` (.data:0x8025B1C0, 114
 *    entries, self-relative `fn_801101C0+offset` encoding - this
 *    project's dtk-local m2c patch (981bd40) is what let m2c resolve
 *    this jump table at all). Most cases just forward `(ctx,
 *    &lbl_8029C640)` to an already-landed sibling handler. The loop
 *    continues (`goto`) unless the case's own result (`var_r30`) is
 *    nonzero - only a handful of cases (0x4, 0x7, 0x18, 0x19, 0x1A, 0x1D,
 *    0x1E, 0x25, and cases 0x0/0x1/0x6 via fn_80112898's own return)
 *    capture this stop-the-loop flag; the rest implicitly leave it 0 and
 *    keep looping.
 *
 * m2c's raw output (`build/GKREB2/asm/auto_01_801101C0_text.s` +
 * `auto_05_8025AF40_data.s` for the jump table) needed real fixes beyond
 * the usual field/offset cleanup - all confirmed via direct disasm
 * cross-check against each callee's own established signature (same
 * "m2c's per-call-site argument-count guess is wrong whenever an
 * argument register was last written by an earlier, unrelated
 * computation rather than freshly for that `bl`" bug class documented
 * throughout this gap):
 *
 * - Case 0x2B/0x65 write to global array `lbl_8027E614` (16 s32 slots,
 *   `.bss:0x8027E614`) via `idx - 16` (idx is a 5-bit field 0-31: <16
 *   hits the local 16-slot array at ctx+0xAC, >=16 hits this shared
 *   global). m2c rendered this as a nonsensical negative-offset field
 *   access (`(&lbl_8027E614 + off)->unk-40`); disasm
 *   (0x80110C84-0x80110C98, 0x801110BC-0x801110D0) confirms the real
 *   store address is `lbl_8027E614 - 0x40 + idx*4`, i.e.
 *   `lbl_8027E614[idx - 16]` - same `M2C_FIELD(lbl_8027E614 + (idx*4),
 *   s32 *, -0x40)` idiom already established in
 *   game/ActorEventFieldOpCluster_8010FAB4.c's own `GetIndexedField`/
 *   `SetIndexedField`. Case 0x32 ALSO touches `lbl_8027E614` but with a
 *   genuinely different (positive, no `-0x40`) offset - confirmed via
 *   its own separate disasm (0x80110D40-0x80110D54, `stwx` straight off
 *   `&lbl_8027E614`), not a 4th instance of the same bug.
 * - Case 0x1A's call to fn_8011C1CC dropped its first argument: m2c
 *   guessed `fn_8011C1CC(ctx->unk122, ctx->unk12C)` (2 args), but
 *   fn_8011C1CC's own confirmed 3-arg signature
 *   (include/game/fn_8011C1CC.h, matching case 0x19's own call shape
 *   here) needs `(ctx->unk121, ctx->unk122, ctx->unk12C)` - disasm at
 *   0x8011088C shows r3 (ctx->unk121) is loaded early for the `!= 0xFF`
 *   guard and never reloaded before the `bl`, still live as the real 1st
 *   argument.
 * - Cases 0x30/0x31/0x39 pass a spurious 3rd argument to
 *   `MaybeSetSlotRecordField0x1C` (confirmed real 2-arg signature,
 *   game/SetSlotRecordField0x1C.c) - disasm (e.g. 0x80110CFC-0x80110D10)
 *   shows the 3rd value m2c invented is actually merged INTO the 2nd
 *   argument's top byte via `rlwimi`, and the register m2c thought was a
 *   3rd argument is never itself passed.
 * - Case 0x65's call to fn_8011CF9C (confirmed real 3-arg signature via
 *   game/ActorEventFieldOpCluster_8010FAB4.c's own extern) was missing 2
 *   of its 3 arguments in m2c's guess (`fn_8011CF9C(ctx)`); disasm
 *   (0x80111080-0x80111098) shows both dropped arguments were computed
 *   just before the branch and are still live at the `bl` (only r3=ctx
 *   is freshly set right before the call).
 * - The one-time init block's call to fn_8011BCEC (confirmed real 3-arg
 *   signature, dsp/fn_8011BCEC.h, already used correctly elsewhere in
 *   this gap) was missing its 2nd argument (`bank` = ctx->unk121) in
 *   m2c's guess; disasm (0x80110310-0x80110324) shows r4 is loaded for
 *   the `bank != 0xFF` guard and stays live into the call untouched.
 * - The init block's `memset` call is NOT the 8-argument call m2c
 *   guessed (`memset(ctx+0xAC, 0, 0x40, temp_r6_2, temp_r7_2, 0x7FFF, 0,
 *   0x80)`) - disasm (0x80110364-0x801103EC) shows only r3/r4/r5 (the
 *   real 3 memset arguments) are set immediately before the `bl`; r6-r11
 *   are just leftover values from a long run of unrelated preceding
 *   field-clearing stores that happen to still sit in those registers.
 *   Real call is the plain `memset(ctx + 0xAC, 0, 0x40)`.
 * - The init block's call to `ResetTimestampsAndInvokeListEntryKinds0And1`
 *   (confirmed real 1-arg signature,
 *   game/ResetTimestampsAndInvokeListEntryKinds0And1.c, which uses only
 *   a global time snapshot internally) was given a spurious 2nd argument
 *   by m2c (`lbl_8029C64C`, a leftover value from the immediately
 *   preceding field stores at ctx+0x94/0x90) - disasm
 *   (0x801103F0-0x80110414) confirms r4 is never touched between those
 *   stores and the `bl`, but the callee's own body never reads r4 at
 *   all.
 * - Cases 0x1D/0x1E's "positive" branch call to fn_8011E078 (landed,
 *   game/fn_8011E078.c, `u32 fn_8011E078(u32 arg0)`) was rendered by
 *   m2c with ZERO arguments (`fn_8011E078()`) - disasm
 *   (0x80110904-0x80110920, and the 0x1E twin at
 *   0x80110968-0x80110984) shows the argument is computed via `extsh.`
 *   (a combined sign-extend + compare) right before the branch that
 *   picks the positive vs. negated path; m2c's dataflow didn't treat the
 *   register as "freshly set for this call" because the same
 *   instruction also produced the branch condition, but it's still the
 *   real, unmodified 1st argument in the positive-branch case.
 * - Case 0x9's second (call-site) lookup into the `lbl_8029C5D8`
 *   0x404-byte-stride record array used m2c's own placeholder
 *   `temp_r4_3 * 0x404` (the full "combined" candidate value, not an
 *   index) - disasm (0x80110610-0x80110618) shows a `clrlwi r0,r4,24`
 *   (mask to the low byte) BEFORE the `mulli r0,r0,0x404`, i.e. the real
 *   index is `candidate & 0xFF`, matching the loop's own running index
 *   `i` (candidate's low byte always equals `i` since the high bits are
 *   pre-shifted left by 8 before `| i`) - a genuine retail
 *   redundant-recompute of the same record pointer the loop's own
 *   accumulator (`byteOff`) already located, matching this project's
 *   `kero_dont_cache_pointer_fields` convention (retail re-derives it
 *   rather than reusing the first pointer).
 * - `lbl_8029C5D8` itself m2c mis-declared as a scalar `s32`; its real,
 *   already-established type (used identically in
 *   game/ActorEventFieldOpCluster_8010FAB4.c, game/fn_80109248.c,
 *   game/SlotRecordFreeListCluster_80111BEC.c, dsp/fn_80107990.c,
 *   dsp/fn_801080D4.c) is `extern void *lbl_8029C5D8;`, a pointer
 *   variable holding the base of a 0x404-byte-stride slot-record array.
 *
 * Two further fixes were required OUTSIDE this file for the dispatcher's
 * own logic/link to be correct, not just m2c cosmetics:
 * - `fn_8010CFB8` (include/game/fn_8010CFB8.h) was declared `void`, but
 *   disasm at 0x8011053C (`mr r30, r3` immediately after the `bl`)
 *   proves it returns a real per-case "stop the loop" flag this
 *   dispatcher consumes as `var_r30` - fixed to `u32 fn_8010CFB8(void
 *   *ctx, u32 *event)`. Its own existing callers
 *   (game/AdjustClampedFieldFromEvent.c, game/ActorEventVoiceHandlerCluster_
 *   8010D730.c's fn_8010E720) already call it as a bare expression
 *   statement, so they keep compiling unchanged - EXCEPT
 *   MaybeAdjustClampedFieldFromEvent itself, which retail's own tail
 *   disasm (0x8010D714-0x8010D72C: no `mr r3,...` between the `bl` and
 *   `blr`, r3 flows straight through as the return value) proves also
 *   returns fn_8010CFB8's own result - fixed there too (`u32
 *   MaybeAdjustClampedFieldFromEvent(...)` + `return fn_8010CFB8(ctx,
 *   event);`), which this dispatcher's own case 0x18 depends on to
 *   capture `var_r30`. This is a pure tail-call return-register
 *   pass-through, so it doesn't change a single emitted instruction and
 *   preserves that file's existing 100% match.
 * - `fn_8010DAA8` (game/ActorEventVoiceHandlerCluster_8010D730.c) was
 *   declared `static` (previously only called from fn_8010D730 in the
 *   same file); case 0x1F here needs to call it directly from a
 *   different translation unit, so its `static` qualifier was removed
 *   from both the forward declaration and the definition.
 *
 * NonMatching, 86.33% fuzzy match (build/GKREB2/report.json, real
 * objdiff-cli accounting - not TRUE 100%/matched_functions, and not
 * claimed as such). No permuter/codegen-tuning pass attempted on a
 * function this size; the compiled object is 0xED8 bytes vs retail's
 * real 0xF58 (128 bytes smaller) - the residual is switch-dispatch
 * codegen shape (jump-table vs. branch-chain choices, register
 * allocation) around the sparser high-opcode cases, the same class of
 * plateau documented throughout kero_cluster_codegen_techniques, not a
 * logic error - every field/offset/global/call-argument above was
 * confirmed correct via direct disasm cross-check, and the flat
 * initializer block plus the ~85 simple one-line forwarding cases are
 * low-risk mechanical translations of m2c's own (already-correct)
 * output.
 */

/* Per-actor per-frame event-stream scratch record, shared by every case
 * in this dispatcher: word0 at +0 (opcode + packed operand bytes), word1
 * at +4 (more packed operand bytes), plus one individually-addressed
 * byte at +6 (case 0x7 only). Passed to sibling handlers as `(void *)
 * &lbl_8029C640` or `(u32 *) &lbl_8029C640` depending on each handler's
 * own established parameter type. */
extern u8 lbl_8029C640[8];

/* Loop-iteration counter, capped at 0x20 per call - real role/size
 * beyond byte 0 unconfirmed (symbols.txt reports size 0x8; only byte 0
 * is ever touched by this function). */
extern u8 lbl_8029C658;

/* 16-slot s32 global array shared with the ctx+0xAC local array (idx-16
 * for idx in [16,31]) - already established in
 * game/ActorEventFieldOpCluster_8010FAB4.c's own GetIndexedField/
 * SetIndexedField. */
extern u8 lbl_8027E614[0x40];

/* Slot-record table metadata; already established in
 * game/ActorEventFieldOpCluster_8010FAB4.c (only +0x210, the active
 * record count, is used here). */
extern u8 lbl_8027DBB0[0x214];

/* Base of the 0x404-byte-stride slot-record array; already established
 * (game/ActorEventFieldOpCluster_8010FAB4.c, game/fn_80109248.c,
 * game/SlotRecordFreeListCluster_80111BEC.c, dsp/fn_80107990.c,
 * dsp/fn_801080D4.c). */
extern void *lbl_8029C5D8;

extern s32 lbl_8029C648;
extern s32 lbl_8029C64C;
extern f32 lbl_8029FBD4;

extern void fn_80111314(void *ctx);
extern void fn_80111D34(void *ctx);

/* Still unclaimed. Confirmed 1-arg (ctx) via 3 identical call sites
 * (disasm: r3=ctx, never reassigned, immediately before each `bl`). */
extern void fn_80112898(void *ctx);

/* Still unclaimed. Confirmed 2-arg via disasm (r3=ctx, r4=0, neither
 * touched between function entry and this `bl`). */
extern void fn_8011CBAC(void *ctx, s32 arg1);

/* Still unclaimed. Confirmed 2-arg (u8 bank, u8 note), returns a u8
 * "slot" id or 0xFF sentinel - disasm shows r3/r4 loaded fresh
 * immediately before the `bl`, and the result is compared to 0xFF. */
extern u8 fn_8011C208(u8 bank, u8 note);

/* Still unclaimed. Confirmed 1-arg (ctx) via disasm (mr r3,r31
 * immediately before the `bl`). */
extern void fn_801133DC(void *ctx);

/* Still unclaimed. Confirmed 2-arg (u8 bank, u8 note), returns a pointer
 * to a per-voice table this init block reads its first byte from -
 * disasm shows r3/r4 loaded fresh immediately before the `bl`. */
extern u8 *fn_8011BFB0(u8 bank, u8 note);

extern void fn_8011D738(u8 slot);

/* Still unclaimed. Real 2-arg (void *ctx, void *event) signature. */
extern void fn_8010D378(void *ctx, void *event);
extern void fn_8010D4CC(void *ctx, void *event);

/* Still unclaimed. Confirmed returns a u32 "stop the loop" flag (disasm:
 * `mr r30, r3` immediately after the `bl`, same convention as
 * fn_8010CFB8/MaybeAdjustClampedFieldFromEvent above). */
extern u32 fn_8010D2A8(void *ctx, void *event);

extern void fn_8010D730(void *ctx, void *event);
extern void fn_8010D92C(void *ctx, void *event);
extern void fn_8010DC48(void *ctx, u32 *event);
extern void fn_8010DEA0(void *ctx, void *event);
extern void fn_8010DFCC(void *ctx, void *event);
extern void fn_8010E248(void *ctx, void *event);
extern void fn_8010E2E4(void *ctx, void *event);
extern void fn_8010E380(void *ctx, void *event);
extern void fn_8010E4B4(void *ctx, void *event);
extern void fn_8010E5E4(void *ctx, void *event);
extern void fn_8010E720(void *ctx, void *event);
extern void fn_8010E8BC(void *ctx, void *event);
extern void fn_8010E9C0(void *ctx, void *event);
extern void fn_8010EAC4(void *ctx, void *event);
extern void fn_8010EBC8(void *ctx, void *event);
extern void fn_8010ECCC(void *ctx, void *event);
extern void fn_8010EDD0(void *ctx, void *event);
extern void fn_8010EED4(void *ctx, void *event);
extern void fn_8010EFD8(void *ctx, void *event);
extern void fn_8010F0DC(void *ctx, void *event);
extern void fn_8010F1E0(void *ctx, void *event);
extern void fn_8010F2E4(void *ctx, void *event);
extern void fn_8010F3E8(void *ctx, void *event);
extern void fn_8010F4EC(void *ctx, void *event);
extern void fn_8010F5F0(void *ctx, void *event);
extern void fn_8010F76C(void *ctx, void *event);
extern void fn_8010F8E8(void *ctx, void *event);
extern void fn_8010FAB4(void *ctx, void *event, u8 op);
extern void fn_8010FCD4(void *ctx, void *event, u8 op);
extern void fn_8010FE20(void *ctx, void *event);
extern void fn_80110064(void *ctx, u32 *event);
extern void fn_801100E4(void *ctx, u32 *event);

/* game/ActorEventVoiceHandlerCluster_8010D730.c's own internal helper -
 * de-static'd there so this dispatcher (case 0x1F, a different
 * translation unit) can call it directly; see that file's own comment. */
extern void fn_8010DAA8(void *ctx);

/* game/fn_8010CB10.c - already landed; this dispatcher is its first
 * confirmed caller (several call sites: cases 0x2/0x3/0x6/0xA/0x13/0x25/
 * 0x28). */
extern s32 fn_8010CB10(u16 key);

/* Still unclaimed. */
extern void fn_8011DA80(u8 slot, u8 arg1);
extern void fn_8011DAAC(u8 slot, u8 arg1);
extern void fn_801121EC(void *ctx, u8 arg1);

/* game/fn_8011E078.c - already landed; this dispatcher is its first
 * confirmed caller (cases 0x1D/0x1E). */
extern u32 fn_8011E078(u32 arg0);

/* Still unclaimed. Real 3-arg (ctx, index, value) signature already
 * established via game/ActorEventFieldOpCluster_8010FAB4.c's own extern
 * declaration (paired GET/SET with fn_8011CEA0 for the same ctx+0xAC /
 * lbl_8027E614 indexed-field family cases 0x2B/0x65 also touch). */
extern void fn_8011CF9C(void *ctx, s32 index, s16 value);

/* game/AdjustClampedFieldFromEvent.c - already landed; fixed to return
 * fn_8010CFB8's own return value (see this file's own doc comment). */
extern u32 MaybeAdjustClampedFieldFromEvent(void *ctx, u32 *event);

/* game/SetSlotRecordField0x1C.c - already landed. */
extern void MaybeSetSlotRecordField0x1C(s32 index, s32 value);

void fn_801101C0(void *ctx) {
    u32 var_r30;

    /* One-time lazy init, gated on ctx+0x118 bits 0/1 jointly with
     * ctx+0x114 (hiMask always 0 here, same templated "already applied"
     * idiom as the sibling clusters). */
    {
        s32 hi = M2C_FIELD(ctx, s32 *, 0x118);
        s32 lo = M2C_FIELD(ctx, s32 *, 0x114);
        s32 loZero = lo & 0;

        if ((((hi & 3) ^ 0) | (loZero ^ 0)) != 0) {
            if ((((hi & 1) ^ 0) | (loZero ^ 0)) != 0) {
                M2C_FIELD(ctx, s32 *, 0x118) = hi & ~1;
                M2C_FIELD(ctx, s32 *, 0x114) = lo & ~0;
                fn_8011D738((u8) M2C_FIELD(ctx, s32 *, 0xF4));
            }

            {
                s32 base = M2C_FIELD(ctx, u8 *, 0x209) << 0x10;
                M2C_FIELD(ctx, s32 *, 0x180) = base;
                M2C_FIELD(ctx, s32 *, 0x170) = base;
            }
            M2C_FIELD(ctx, s32 *, 0x184) = 0;
            M2C_FIELD(ctx, s32 *, 0x174) = 0;
            M2C_FIELD(ctx, u32 *, 0x154) = (u32) (M2C_FIELD(ctx, u8 *, 0x208) << 0x10);
            M2C_FIELD(ctx, u8 *, 0x192) = 0;
            M2C_FIELD(ctx, u32 *, 0x158) = M2C_FIELD(ctx, u32 *, 0x154);
            M2C_FIELD(ctx, u8 *, 0x121) = M2C_FIELD(ctx, u8 *, 0x20A);
            M2C_FIELD(ctx, u8 *, 0x122) = M2C_FIELD(ctx, u8 *, 0x20B);
            M2C_FIELD(ctx, u8 *, 0x123) = M2C_FIELD(ctx, u8 *, 0x20C);
            M2C_FIELD(ctx, u8 *, 0x120) = M2C_FIELD(ctx, u8 *, 0x20D);
            M2C_FIELD(ctx, u8 *, 0x193) = M2C_FIELD(ctx, u8 *, 0x210);
            M2C_FIELD(ctx, u8 *, 0x104) = 0;
            M2C_FIELD(ctx, s16 *, 0x150) = 0;
            M2C_FIELD(ctx, u16 *, 0x16C) = 0;

            fn_8011CBAC(ctx, 0);

            {
                u8 slot = fn_8011C208(M2C_FIELD(ctx, u8 *, 0x121), M2C_FIELD(ctx, u8 *, 0x122));
                M2C_FIELD(ctx, u8 *, 0x130) = (slot != 0xFF) ? slot : M2C_FIELD(ctx, u8 *, 0x12F);
            }
            fn_8011C1CC(M2C_FIELD(ctx, u8 *, 0x121), M2C_FIELD(ctx, u8 *, 0x122), M2C_FIELD(ctx, u8 *, 0x12F));
            fn_801133DC(ctx);

            M2C_FIELD(ctx, u8 *, 0x11E) = M2C_FIELD(ctx, u8 *, 0x20E);
            M2C_FIELD(ctx, u8 *, 0x11F) = M2C_FIELD(ctx, u8 *, 0x20F);
            M2C_FIELD(ctx, s32 *, 0x13C) = 0;
            M2C_FIELD(ctx, u32 *, 0x134) = 0x6400;
            M2C_FIELD(ctx, u8 *, 0x131) = 0;

            if (M2C_FIELD(ctx, u8 *, 0x121) != 0xFF) {
                M2C_FIELD(ctx, u16 *, 0x132) =
                    fn_8011BCEC(0x41, M2C_FIELD(ctx, u8 *, 0x121), M2C_FIELD(ctx, u8 *, 0x122));
            } else {
                M2C_FIELD(ctx, u16 *, 0x132) = 0;
            }

            {
                u8 *table = fn_8011BFB0(M2C_FIELD(ctx, u8 *, 0x121), M2C_FIELD(ctx, u8 *, 0x122));
                M2C_FIELD(ctx, u8 *, 0x1D6) = *table;
                M2C_FIELD(ctx, u8 *, 0x1D7) = *table;
            }

            M2C_FIELD(ctx, u8 *, 0x190) = 0x80;
            M2C_FIELD(ctx, u8 *, 0x191) = 0;
            M2C_FIELD(ctx, u16 *, 0xAA) = 0;
            M2C_FIELD(ctx, u8 *, 0x1B8) = 0;
            M2C_FIELD(ctx, u8 *, 0x1B9) = 0;
            M2C_FIELD(ctx, s32 *, 0x1A0) = 0;
            M2C_FIELD(ctx, s32 *, 0x1A4) = 0;
            M2C_FIELD(ctx, s32 *, 0x1C0) = 0;
            M2C_FIELD(ctx, s16 *, 0x1C4) = 0;
            M2C_FIELD(ctx, s16 *, 0x1C6) = 0x7FFF;
            M2C_FIELD(ctx, s32 *, 0x1CC) = 0;
            M2C_FIELD(ctx, s16 *, 0x1D0) = 0;
            M2C_FIELD(ctx, s16 *, 0x1D2) = 0x7FFF;
            M2C_FIELD(ctx, u32 *, 0x50) = 0;
            M2C_FIELD(ctx, u32 *, 0x54) = 0;
            M2C_FIELD(ctx, u32 *, 0x58) = 0;
            M2C_FIELD(ctx, u8 *, 0x68) = 0;
            M2C_FIELD(ctx, s32 *, 0x124) = -1;
            M2C_FIELD(ctx, u32 *, 0x128) = (u32) -1;
            M2C_FIELD(ctx, s16 *, 0x1D8) = 0x2000;
            M2C_FIELD(ctx, s16 *, 0x400) = 0;

            hi = M2C_FIELD(ctx, s32 *, 0x118);
            lo = M2C_FIELD(ctx, s32 *, 0x114);
            M2C_FIELD(ctx, s32 *, 0x118) = hi & 8;
            M2C_FIELD(ctx, s32 *, 0x114) = (lo & 0) | 0x3000;

            memset((u8 *) ctx + 0xAC, 0, 0x40);

            M2C_FIELD(ctx, s32 *, 0xA4) = lbl_8029C64C;
            M2C_FIELD(ctx, s32 *, 0xA0) = lbl_8029C648;
            M2C_FIELD(ctx, s32 *, 0x94) = lbl_8029C64C;
            M2C_FIELD(ctx, s32 *, 0x90) = lbl_8029C648;
            ResetTimestampsAndInvokeListEntryKinds0And1(ctx);
        }
    }

    lbl_8029C658 = 0;

    for (;;) {
        u32 opcode;
        u32 e0;

        lbl_8029C658 += 1;
        if (lbl_8029C658 > 0x20U) {
            break;
        }

        var_r30 = 0;
        {
            void *cursor = M2C_FIELD(ctx, void **, 0x38);
            M2C_FIELD(lbl_8029C640, u32 *, 0) = M2C_FIELD(cursor, u32 *, 0);
            M2C_FIELD(lbl_8029C640, u32 *, 4) = M2C_FIELD(cursor, u32 *, 4);
            M2C_FIELD(ctx, void **, 0x38) = (u8 *) cursor + 8;
        }
        e0 = M2C_FIELD(lbl_8029C640, u32 *, 0);
        opcode = e0 & 0x7F;

        switch (opcode) {
        case 0x0:
        case 0x1:
            fn_80111D34(ctx);
            fn_80112898(ctx);
            var_r30 = 1;
            break;
        case 0x2:
            if ((s32) M2C_FIELD(ctx, u16 *, 0x12C) >= (s32) (u8) (e0 >> 8U)) {
                s32 result = fn_8010CB10((u16) (e0 >> 0x10U));
                if (result != 0) {
                    M2C_FIELD(ctx, u32 *, 0x34) = (u32) result;
                    M2C_FIELD(ctx, void **, 0x38) =
                        (u8 *) result + ((M2C_FIELD(lbl_8029C640, u32 *, 4) * 8) & 0x7FFF8);
                }
            }
            break;
        case 0x3:
            if ((u8) ((u32) M2C_FIELD(ctx, u32 *, 0x154) >> 0x10U) >= (u8) (e0 >> 8U)) {
                s32 result = fn_8010CB10((u16) (e0 >> 0x10U));
                if (result != 0) {
                    M2C_FIELD(ctx, u32 *, 0x34) = (u32) result;
                    M2C_FIELD(ctx, void **, 0x38) =
                        (u8 *) result + ((M2C_FIELD(lbl_8029C640, u32 *, 4) * 8) & 0x7FFF8);
                }
            }
            break;
        case 0x4:
            var_r30 = fn_8010CFB8(ctx, (u32 *) lbl_8029C640);
            break;
        case 0x5:
            fn_8010D378(ctx, lbl_8029C640);
            break;
        case 0x6: {
            s32 result = fn_8010CB10((u16) (e0 >> 0x10U));
            if (result != 0) {
                M2C_FIELD(ctx, u32 *, 0x34) = (u32) result;
                M2C_FIELD(ctx, void **, 0x38) =
                    (u8 *) result + ((M2C_FIELD(lbl_8029C640, u32 *, 4) * 8) & 0x7FFF8);
            } else {
                fn_80111D34(ctx);
                fn_80112898(ctx);
                var_r30 = 1;
            }
            break;
        }
        case 0x7:
            M2C_FIELD(lbl_8029C640, u8 *, 6) = 1;
            var_r30 = fn_8010CFB8(ctx, (u32 *) lbl_8029C640);
            break;
        case 0x8:
            fn_8010D4CC(ctx, lbl_8029C640);
            break;
        case 0x9: {
            /* Scan every active slot record for one whose own +0xF4 id
             * field equals a per-record "combined" candidate value
             * (base|i), then re-derive the same record pointer from the
             * candidate's own low byte (== i) and invoke fn_80111314 on
             * it - a genuine retail redundant recompute, see this file's
             * own doc comment. */
            u32 base = ((M2C_FIELD(ctx, u8 *, 0x12F) + (u8) (e0 >> 8U)) << 8) | (e0 & 0xFFFF0000);
            u32 i;
            u32 byteOff;
            u8 count = M2C_FIELD(lbl_8027DBB0, u8 *, 0x210);
            for (i = 0, byteOff = 0; i < count; i++, byteOff += 0x404) {
                u32 candidate = base | i;
                if (M2C_FIELD((u8 *) lbl_8029C5D8 + byteOff, u32 *, 0xF4) == candidate &&
                    (u32) (candidate + 0x10000) != (u32) -1) {
                    void *rec = (u8 *) lbl_8029C5D8 + ((candidate & 0xFF) * 0x404);
                    if (candidate == M2C_FIELD(rec, u32 *, 0xF4)) {
                        fn_80111314(rec);
                    }
                }
            }
            break;
        }
        case 0xA:
            if (M2C_FIELD(ctx, u8 *, 0x121) != 0xFF &&
                (u8) (fn_8011C84C(ctx) >> 7U) >= (u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 8U)) {
                s32 result = fn_8010CB10((u16) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U));
                if (result != 0) {
                    M2C_FIELD(ctx, u32 *, 0x34) = (u32) result;
                    M2C_FIELD(ctx, void **, 0x38) =
                        (u8 *) result + ((M2C_FIELD(lbl_8029C640, u32 *, 4) * 8) & 0x7FFF8);
                }
            }
            break;
        case 0xB: {
            s32 delta = ((s32) (((M2C_FIELD(ctx, u16 *, 0x12C) - (u8) (e0 >> 0x10U)) << 0x10) *
                                 (s8) (u8) (e0 >> 8U)) >> 7) + ((e0 >> 8U) & 0xFF0000);
            s32 result;
            if (delta < 0) {
                result = 0;
            } else {
                result = (delta <= 0x7F0000) ? delta : 0x7F0000;
            }
            M2C_FIELD(ctx, s32 *, 0x180) = result;
            M2C_FIELD(ctx, s32 *, 0x170) = result;
            break;
        }
        case 0xC:
            fn_8010DC48(ctx, (u32 *) lbl_8029C640);
            break;
        case 0xD:
            fn_8010E380(ctx, lbl_8029C640);
            break;
        case 0xE:
            fn_8010E248(ctx, lbl_8029C640);
            break;
        case 0xF:
            fn_8010E4B4(ctx, lbl_8029C640);
            break;
        case 0x10:
            fn_8010D730(ctx, lbl_8029C640);
            break;
        case 0x11:
            fn_8011D738((u8) M2C_FIELD(ctx, s32 *, 0xF4));
            break;
        case 0x12:
            M2C_FIELD(ctx, s32 *, 0x118) = M2C_FIELD(ctx, s32 *, 0x118) | 0x80;
            InvokeListEntryKind2(ctx);
            break;
        case 0x13:
            if (SoundRandom() >= (u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 8U)) {
                s32 result = fn_8010CB10((u16) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U));
                if (result != 0) {
                    M2C_FIELD(ctx, u32 *, 0x34) = (u32) result;
                    M2C_FIELD(ctx, void **, 0x38) =
                        (u8 *) result + ((M2C_FIELD(lbl_8029C640, u32 *, 4) * 8) & 0x7FFF8);
                }
            }
            break;
        case 0x14:
            fn_8010E5E4(ctx, lbl_8029C640);
            break;
        case 0x15:
            fn_8010E2E4(ctx, lbl_8029C640);
            break;
        case 0x16:
            fn_8010DEA0(ctx, lbl_8029C640);
            break;
        case 0x17:
            fn_8010E720(ctx, lbl_8029C640);
            break;
        case 0x18:
            var_r30 = MaybeAdjustClampedFieldFromEvent(ctx, (u32 *) lbl_8029C640);
            break;
        case 0x19:
            M2C_FIELD(ctx, u16 *, 0x12C) = (u16) ((e0 >> 8U) & 0x7F);
            M2C_FIELD(ctx, s8 *, 0x12E) = (s8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U);
            if (fn_80113368(ctx) != 0) {
                fn_8011C1CC(M2C_FIELD(ctx, u8 *, 0x121), M2C_FIELD(ctx, u8 *, 0x122),
                            (u8) M2C_FIELD(ctx, u16 *, 0x12C));
            }
            M2C_FIELD(lbl_8029C640, u32 *, 0) = 4;
            var_r30 = fn_8010CFB8(ctx, (u32 *) lbl_8029C640);
            break;
        case 0x1A: {
            u16 clamped = (u16) (M2C_FIELD(ctx, u8 *, 0x130) + (s8) (u8) (e0 >> 8U));
            s32 result;
            if ((s16) clamped < 0) {
                result = 0;
            } else {
                result = (clamped <= 0x7F) ? clamped : 0x7F;
            }
            M2C_FIELD(ctx, u16 *, 0x12C) = (u16) result;
            M2C_FIELD(ctx, s8 *, 0x12E) = (s8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U);
            if (M2C_FIELD(ctx, u8 *, 0x121) != 0xFF) {
                fn_8011C1CC(M2C_FIELD(ctx, u8 *, 0x121), M2C_FIELD(ctx, u8 *, 0x122),
                            (u8) M2C_FIELD(ctx, u16 *, 0x12C));
            }
            M2C_FIELD(lbl_8029C640, u32 *, 0) = 4;
            var_r30 = fn_8010CFB8(ctx, (u32 *) lbl_8029C640);
            break;
        }
        case 0x1B:
            fn_8010F8E8(ctx, lbl_8029C640);
            break;
        case 0x1C:
            fn_8010D92C(ctx, lbl_8029C640);
            break;
        case 0x1D: {
            s16 signedVal = (s16) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U);
            s32 result;
            M2C_FIELD(ctx, s32 *, 0x1A0) = 0;
            M2C_FIELD(ctx, u8 *, 0x1B8) = (u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 8U);
            M2C_FIELD(ctx, s32 *, 0x1B0) = M2C_FIELD(ctx, u8 *, 0x1B8) << 0x10;
            if (signedVal >= 0) {
                result = (s32) fn_8011E078((u32) signedVal);
            } else {
                result = -(s32) fn_8011E078((u32) -signedVal);
            }
            M2C_FIELD(ctx, s32 *, 0x1A8) = result << 0x10;
            M2C_FIELD(lbl_8029C640, u32 *, 0) = 0;
            var_r30 = fn_8010CFB8(ctx, (u32 *) lbl_8029C640);
            break;
        }
        case 0x1E: {
            s16 signedVal = (s16) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U);
            s32 result;
            M2C_FIELD(ctx, s32 *, 0x1A4) = 0;
            M2C_FIELD(ctx, u8 *, 0x1B9) = (u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 8U);
            M2C_FIELD(ctx, s32 *, 0x1B4) = M2C_FIELD(ctx, u8 *, 0x1B9) << 0x10;
            if (signedVal >= 0) {
                result = (s32) fn_8011E078((u32) signedVal);
            } else {
                result = -(s32) fn_8011E078((u32) -signedVal);
            }
            M2C_FIELD(ctx, s32 *, 0x1AC) = result << 0x10;
            M2C_FIELD(lbl_8029C640, u32 *, 0) = 0;
            var_r30 = fn_8010CFB8(ctx, (u32 *) lbl_8029C640);
            break;
        }
        case 0x1F:
            M2C_FIELD(ctx, u32 *, 0x128) = (u32) (e0 >> 8U);
            M2C_FIELD(ctx, u32 *, 0x128) =
                M2C_FIELD(ctx, u32 *, 0x128) | (u8) M2C_FIELD(lbl_8029C640, u32 *, 4);
            if ((u32) (M2C_FIELD(ctx, s32 *, 0x124) + 0x10000) != (u32) -1) {
                fn_8010DAA8(ctx);
            }
            break;
        case 0x20:
            fn_8010DFCC(ctx, lbl_8029C640);
            break;
        case 0x21: {
            u16 scale = (u16) (e0 >> 8U);
            if ((e0 >> 0x18U) == 0) {
                M2C_FIELD(ctx, u32 *, 0x154) =
                    (((u32) M2C_FIELD(ctx, u32 *, 0x154) >> 5U) * scale) >> 7U;
            } else {
                M2C_FIELD(ctx, u32 *, 0x154) =
                    (((u32) M2C_FIELD(ctx, u32 *, 0x158) >> 5U) * scale) >> 7U;
            }
            if (M2C_FIELD(ctx, u32 *, 0x154) > 0x7F0000U) {
                M2C_FIELD(ctx, u32 *, 0x154) = 0x7F0000U;
            }
            M2C_FIELD(ctx, s32 *, 0x114) = M2C_FIELD(ctx, s32 *, 0x114) | 0x1000;
            break;
        }
        case 0x22: {
            s16 base = (s16) ((s8) (e0 >> 8U) << 8);
            M2C_FIELD(ctx, s16 *, 0x150) = base;
            if (base >= 0) {
                M2C_FIELD(ctx, s16 *, 0x150) =
                    (s16) (base + (((s8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U) << 8) / 100));
            } else {
                M2C_FIELD(ctx, s16 *, 0x150) =
                    (s16) (base - (((s8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U) << 8) / 100));
            }
            break;
        }
        case 0x23:
            M2C_FIELD(ctx, u16 *, 0x16C) = (u16) (e0 >> 8U);
            M2C_FIELD(ctx, s16 *, 0x16E) = (s16) M2C_FIELD(lbl_8029C640, u32 *, 4);
            M2C_FIELD(ctx, f32 *, 0x168) = lbl_8029FBD4;
            break;
        case 0x24:
            if (M2C_FIELD(ctx, u8 *, 0x8C) != 0) {
                u8 idx = M2C_FIELD(ctx, u8 *, 0x8D);
                M2C_FIELD(ctx, u32 *, 0x34) = M2C_FIELD((u8 *) ctx + (idx * 8), u32 *, 0x6C);
                M2C_FIELD(ctx, void **, 0x38) = M2C_FIELD((u8 *) ctx + (idx * 8), void **, 0x70);
                M2C_FIELD(ctx, u8 *, 0x8D) = (u8) ((idx - 1) & 3);
                M2C_FIELD(ctx, u8 *, 0x8C) = (u8) (M2C_FIELD(ctx, u8 *, 0x8C) - 1);
            }
            break;
        case 0x25:
            var_r30 = fn_8010D2A8(ctx, lbl_8029C640);
            break;
        case 0x28: {
            s32 result = fn_8010CB10((u16) (e0 >> 0x10U));
            if (result != 0) {
                u32 idx = ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 6U) & 0x3FC;
                M2C_FIELD((u8 *) ctx + idx, u32 *, 0x50) = (u32) result;
                M2C_FIELD((u8 *) ctx + idx, s32 *, 0x5C) =
                    result + ((M2C_FIELD(lbl_8029C640, u32 *, 4) * 8) & 0x7FFF8);
                M2C_FIELD(ctx, u8 *, 0x68) = 1;
                if ((u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 8U) == 0) {
                    s32 hi = M2C_FIELD(ctx, s32 *, 0x114);
                    s32 lo = M2C_FIELD(ctx, s32 *, 0x118);
                    if (((8 ^ (8 & lo)) | (0x100 ^ (0x100 & hi))) == 0) {
                        M2C_FIELD(ctx, s32 *, 0x118) = lo;
                        M2C_FIELD(ctx, s32 *, 0x114) = hi | 0x400;
                    }
                }
            }
            break;
        }
        case 0x29: {
            u32 idx = 0;
            M2C_FIELD((u8 *) ctx + ((e0 >> 6U) & 0x3FC), u32 *, 0x50) = 0;
            for (;;) {
                if (idx >= 3) {
                    M2C_FIELD(ctx, u8 *, 0x68) = 0;
                    break;
                }
                if (M2C_FIELD((u8 *) ctx + ((idx * 4) & 0x3FC), u32 *, 0x50) == 0) {
                    idx++;
                    continue;
                }
                break;
            }
            break;
        }
        case 0x2A:
            fn_8010FE20(ctx, lbl_8029C640);
            break;
        case 0x2B: {
            /* Pop a pending value from ctx's own 4-entry ring buffer
             * (+0x3EC count, +0x3ED cursor, +0x3F0 array), then write it
             * through the same ctx+0xAC-local / lbl_8027E614-global
             * 32-slot indexed-field split as
             * ActorEventFieldOpCluster_8010FAB4.c's own
             * GetIndexedField/SetIndexedField. */
            s32 value = 0;
            u32 idx;
            if (M2C_FIELD(ctx, u8 *, 0x3EC) != 0) {
                u8 cursor = M2C_FIELD(ctx, u8 *, 0x3ED);
                value = M2C_FIELD((u8 *) ctx + (cursor * 4), s32 *, 0x3F0);
                M2C_FIELD(ctx, u8 *, 0x3ED) = (u8) ((cursor + 1) & 3);
                M2C_FIELD(ctx, u8 *, 0x3EC) = (u8) (M2C_FIELD(ctx, u8 *, 0x3EC) - 1);
            }
            idx = ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 8U) & 0x1F;
            if (idx < 0x10) {
                M2C_FIELD((u8 *) ctx + (idx * 4), s32 *, 0xAC) = value;
            } else {
                M2C_FIELD(lbl_8027E614 + (idx * 4), s32 *, -0x40) = value;
            }
            break;
        }
        case 0x2C:
            fn_80110064(ctx, (u32 *) lbl_8029C640);
            break;
        case 0x30: {
            s32 delta = ((u32) M2C_FIELD(ctx, s32 *, 0x110) >> 0xFU) + (s16) (e0 >> 0x10U);
            u8 hiByte = M2C_FIELD(ctx, u8 *, 0x10C);
            if (delta < 0) {
                M2C_FIELD(ctx, s32 *, 0x110) = 0;
            } else if (delta > 0xFFFF) {
                M2C_FIELD(ctx, s32 *, 0x110) = (s32) 0x7FFF8000U;
            } else {
                M2C_FIELD(ctx, s32 *, 0x110) = delta << 0xF;
            }
            MaybeSetSlotRecordField0x1C(
                (u8) M2C_FIELD(ctx, s32 *, 0xF4),
                (((u32) M2C_FIELD(ctx, s32 *, 0x110) >> 0xFU) & ~0xFF000000) | (hiByte << 0x18));
            break;
        }
        case 0x31: {
            u8 hiByte;
            M2C_FIELD(ctx, s32 *, 0x110) = (s32) ((e0 >> 1U) & 0x7FFF8000);
            hiByte = M2C_FIELD(ctx, u8 *, 0x10C);
            MaybeSetSlotRecordField0x1C(
                (u8) M2C_FIELD(ctx, s32 *, 0xF4),
                (((u32) M2C_FIELD(ctx, s32 *, 0x110) >> 0xFU) & ~0xFF000000) | (hiByte << 0x18));
            break;
        }
        case 0x32:
            M2C_FIELD(lbl_8027E614, s32 *, (e0 >> 6U) & 0x3FC) = (s32) (u8) (e0 >> 0x10U);
            break;
        case 0x33:
            M2C_FIELD(ctx, u8 *, 0x1D6) = (u8) (e0 >> 0x10U);
            M2C_FIELD(ctx, u8 *, 0x1D7) = (u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 8U);
            break;
        case 0x34:
            M2C_FIELD(ctx, u8 *, 0x190) = (u8) (e0 >> 8U);
            M2C_FIELD(ctx, u8 *, 0x191) = (u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U);
            break;
        case 0x35:
            M2C_FIELD(ctx, s32 *, 0x118) = M2C_FIELD(ctx, s32 *, 0x118) | 0x10000;
            break;
        case 0x36:
            fn_801121EC(ctx, (u8) (e0 >> 8U));
            break;
        case 0x37: {
            s16 sum = (s16) (M2C_FIELD(ctx, u8 *, 0x10C) + (s16) (e0 >> 0x10U));
            u8 clamped;
            if (sum < 0) {
                clamped = 0;
            } else {
                clamped = (sum <= 0xFF) ? (u8) sum : 0xFF;
            }
            fn_801121EC(ctx, clamped);
            break;
        }
        case 0x38:
            if (M2C_FIELD(lbl_8029C640, u32 *, 4) != 0) {
                M2C_FIELD(ctx, s16 *, 0x10E) =
                    (s16) (((u32) M2C_FIELD(ctx, s32 *, 0x110) >> 8U) / M2C_FIELD(lbl_8029C640, u32 *, 4));
            } else {
                M2C_FIELD(ctx, s16 *, 0x10E) = 0;
            }
            break;
        case 0x39: {
            s32 result = (s32) 0x75300000;
            s32 delta = (e0 >> 0x10U) +
                        ((s32) ((u16) M2C_FIELD(lbl_8029C640, u32 *, 4) *
                                (u8) ((u32) M2C_FIELD(ctx, u32 *, 0x154) >> 0x10U)) >> 7);
            u8 hiByte;
            if ((u32) delta <= (u32) -0x15A0) {
                result = delta << 0xF;
            }
            M2C_FIELD(ctx, s32 *, 0x110) = result;
            hiByte = M2C_FIELD(ctx, u8 *, 0x10C);
            MaybeSetSlotRecordField0x1C(
                (u8) M2C_FIELD(ctx, s32 *, 0xF4),
                (((u32) M2C_FIELD(ctx, s32 *, 0x110) >> 0xFU) & ~0xFF000000) | (hiByte << 0x18));
            break;
        }
        case 0x40:
            fn_8010E8BC(ctx, lbl_8029C640);
            break;
        case 0x41:
            fn_8010E9C0(ctx, lbl_8029C640);
            break;
        case 0x42:
            fn_8010EAC4(ctx, lbl_8029C640);
            break;
        case 0x43:
            fn_8010EBC8(ctx, lbl_8029C640);
            break;
        case 0x44:
            fn_8010ECCC(ctx, lbl_8029C640);
            break;
        case 0x45:
            fn_8010EDD0(ctx, lbl_8029C640);
            break;
        case 0x46:
            fn_8010EED4(ctx, lbl_8029C640);
            break;
        case 0x47:
            fn_8010F2E4(ctx, lbl_8029C640);
            break;
        case 0x48:
            fn_8010F3E8(ctx, lbl_8029C640);
            break;
        case 0x49:
            fn_8010F4EC(ctx, lbl_8029C640);
            break;
        case 0x4A:
            fn_8010EFD8(ctx, lbl_8029C640);
            break;
        case 0x4B:
            fn_8010F0DC(ctx, lbl_8029C640);
            break;
        case 0x4C:
            fn_8010F1E0(ctx, lbl_8029C640);
            break;
        case 0x4D:
            fn_8010F5F0(ctx, lbl_8029C640);
            break;
        case 0x4E:
            fn_8010F76C(ctx, lbl_8029C640);
            break;
        case 0x50: {
            /* ctx-relative 12-byte-stride sub-record array (index =
             * event[0]'s byte1), 2 rate-converted u32 fields: +0x1C0
             * "current" (always overwritten), +0x1BC "previous" (only
             * when +0x1C0 was already nonzero). */
            s32 rate = (s32) (e0 >> 0x10U);
            void *rec;
            fn_8011D2CC(&rate);
            rec = (u8 *) ctx + ((u8) (e0 >> 8U) * 0xC);
            if (M2C_FIELD(rec, u32 *, 0x1C0) != 0) {
                s32 prevRate = (s32) (u32) (u16) M2C_FIELD(lbl_8029C640, u32 *, 4);
                fn_8011D2CC(&prevRate);
                M2C_FIELD(rec, u32 *, 0x1BC) = (u32) prevRate;
            }
            M2C_FIELD(rec, u32 *, 0x1C0) = (u32) rate;
            break;
        }
        case 0x58:
            M2C_FIELD(ctx, u8 *, 0x192) = (u8) ((u8) (e0 >> 8U) != 0);
            M2C_FIELD(ctx, u8 *, 0x193) = (u8) ((u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U) == 0);
            break;
        case 0x59:
            fn_801100E4(ctx, (u32 *) lbl_8029C640);
            break;
        case 0x5A:
            fn_8011DA80((u8) M2C_FIELD(ctx, s32 *, 0xF4), (u8) (e0 >> 8U));
            fn_8011DAAC((u8) M2C_FIELD(ctx, s32 *, 0xF4),
                        (u8) ((u32) M2C_FIELD(lbl_8029C640, u32 *, 0) >> 0x10U));
            M2C_FIELD(ctx, s32 *, 0x114) = M2C_FIELD(ctx, s32 *, 0x114) | 0x800;
            break;
        case 0x60:
            fn_8010FAB4(ctx, lbl_8029C640, 0);
            break;
        case 0x61:
            fn_8010FAB4(ctx, lbl_8029C640, 1);
            break;
        case 0x62:
            fn_8010FAB4(ctx, lbl_8029C640, 2);
            break;
        case 0x63:
            fn_8010FAB4(ctx, lbl_8029C640, 3);
            break;
        case 0x64:
            fn_8010FAB4(ctx, lbl_8029C640, 4);
            break;
        case 0x65:
            if ((u8) (e0 >> 8U) != 0) {
                fn_8011CF9C(ctx, (u8) (e0 >> 0x10U), (s16) M2C_FIELD(lbl_8029C640, u32 *, 4));
            } else {
                u32 idx = (u8) (e0 >> 0x10U) & 0x1F;
                s16 value = (s16) M2C_FIELD(lbl_8029C640, u32 *, 4);
                if (idx < 0x10) {
                    M2C_FIELD((u8 *) ctx + (idx * 4), s32 *, 0xAC) = value;
                } else {
                    M2C_FIELD(lbl_8027E614 + (idx * 4), s32 *, -0x40) = value;
                }
            }
            break;
        case 0x70:
            fn_8010FCD4(ctx, lbl_8029C640, 0);
            break;
        case 0x71:
            fn_8010FCD4(ctx, lbl_8029C640, 1);
            break;
        }

        if (var_r30 != 0) {
            break;
        }
    }
}

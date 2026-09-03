#include <dolphin/types.h>
#include <dolphin/os.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/SlotRecord.h"

/* --- confirmed-real siblings from this same DSP cluster --- */
extern void MaybeIntegrateDspParamDeltas(void *task, void *voice);
extern void MaybeQuantizeDspAccumulatorStep(s32 *oldValueOut, s16 *stepOut, s32 *accum);
extern void MaybeSortDspTasksByField1C(void **arr, s32 lo, s32 hi);
extern void MaybeAdvanceAnimationTimer(void *ctx);
extern s32 MaybeInvokeAnimCallback(void *ctx, s32 arg1);
extern u32 MaybeGetElapsedTimeUnits(void);

/* fn_801139CC/fn_801139F4/fn_80113B44/fn_80113CAC are now IDENTIFIED
 * (dsp/PitchRampState.c: MaybeRestartRampAndCheckDone/MaybeStartRampFadeOut/
 * MaybeRefreshRampFadeOut/MaybeAdvanceRampStep, all taking RampState*) -
 * their call sites below now pass `ramp` (a RampState*, see loop_227's own
 * comment), not a raw void*. Kept declared here as raw `void *`-arg fn_
 * externs rather than switched to their real names/RampState* signatures,
 * matching PitchRampState.c's own documented convention of leaving this
 * file's extern declarations alone - RampState* converts to void*
 * implicitly so this is byte-for-byte equivalent, confirmed via
 * raw_bytes_match (2106/2106 word-diffs unchanged before/after the `ramp`
 * retype). */
extern s32 fn_801139CC(void *arg0);       /* sweep_801139CC.c's own landed body ends in a tail-call to fn_80113760 and leaves its result in r3 - declaring it "void" there is TRUE 100% for ITS OWN bytes, but every caller here (including the one below) tests the returned r3 against 0, so the real effective signature returns a value */
extern void fn_801139F4(void *arg0, s32 arg1);
extern void fn_80113B44(void *arg0);
extern s32 fn_80113CAC(void *arg0, u16 *arg1, u16 *arg2);

/* fn_80115730/fn_80115824/fn_8011815C are now IDENTIFIED too
 * (dsp/AccumulateRampFieldChangedBit.c: MaybeAccumulateRampFieldChangedBit;
 * game/SnapRampFieldToTarget.c: MaybeSnapRampFieldToTarget;
 * game/UnlinkTaskFromChannelList.c: MaybeUnlinkTaskFromChannelList) - kept
 * declared here as raw fn_ externs for the same reason as the RampState
 * block above (this file's own documented convention). arg5 below is
 * fixed to s16 (was s32) to match MaybeAccumulateRampFieldChangedBit's
 * confirmed real `mask` parameter (retail sign-extends it with extsh
 * before OR'ing) - every call site here passes a small positive power-of-
 * two literal (1..0x100), so this is bit-identical either way and not a
 * source of the residual gap; confirmed via raw_bytes_match unchanged
 * after the retype. */
extern s32 fn_80115730(void *arg0, void *arg1, void *arg2, u16 arg3, s16 *arg4, s16 arg5);
extern void fn_80115824(u16 *arg0, u16 *arg1, s16 arg2); /* real signature confirmed TRUE 100% in sweep_80115824.c */
extern void fn_8011815C(void *arg0); /* real 1-arg signature confirmed TRUE 100% in sweep_8011DDF4.c (there typed SlotRecord*) */

extern u8 g_debugMarkerPhase;
extern u8 g_debugMarkerToggle;

/* small lookup/preset tables near this cluster; contents/shape not
 * independently decoded, only their element stride as used here */
extern u8 lbl_80163DB0[0x40];
extern u8 lbl_80163DF0[0x18];
extern u8 lbl_8025BF10[0x18];

/* g_slotRecords-adjacent per-"channel" record array (stride 0xBC, up to
 * lbl_8029C6EC active entries) and a scratch array of task pointers used
 * to build the sorted-by-field0x1C list each frame - both already declared
 * as raw byte arrays in game/PersistentGameState.c */
extern u8 lbl_8028CDC0[0x5E0];
extern u8 lbl_8028D3A0[0x100];

/* DSP command-stream ring-buffer bookkeeping - a chain of 0x180-byte
 * chunks, each one's header patched with a link to the next once its
 * length is known. lbl_8029C6A0 is the ring's fixed base address (also
 * sent to the DSP directly as a mail value by MaybeSendDspCommand, hence
 * its OTHER extern declaration as a plain s32 in game/DspCommand.c - same
 * global, two different-typed extern declarations in two TUs, pending a
 * future header consolidation pass). */
extern u32 lbl_8029C680;   /* plain integer value (looks like a DSP sample-rate/tick-count constant), never a pointer here */
extern u8 *lbl_8029C684;   /* address of the most-recently-closed chunk's header, for backpatching its "next chunk" link field */
extern u8 *lbl_8029C688;   /* base of the region passed to the previous DCStoreRangeNoSync */
extern u16 lbl_8029C68C;   /* length of that region */
extern u8 *lbl_8029C690;   /* start of the current ring chunk */
extern u8 *lbl_8029C694;   /* end-of-chunk boundary (chunk start + 0x180) */
extern u8 *lbl_8029C698;   /* current write cursor within the chunk */
extern u16 lbl_8029C69C;   /* pending length when there's no earlier chunk to backpatch (also read directly by MaybeSendDspCommand) */
extern u32 lbl_8029C6A0;   /* ring buffer base address */
extern u32 lbl_8029C6A4;   /* extra-offset-mode flag, cleared elsewhere by game/ClearDspExtraOffsetModeFlag.c */
extern u32 lbl_8029C6AC;   /* a command-stream payload value written verbatim into 2 opcodes (0x11 and 0xE); meaning unconfirmed */
extern u8 lbl_8029C6EC;    /* number of active lbl_8028CDC0 records */

/**
 * @note Address: 0x80115EC0
 * @note Size: 0x21B8
 *
 * The real orchestrating function this whole DSP cluster (see
 * dsp/QuantizeDspAccumulatorStep.c, dsp/IntegrateDspParamDeltas.c,
 * dsp/SortDspTasksByField1C.c) exists to feed - grouped under src/dsp/
 * rather than src/game/ on the "licensed/third-party DSP audio code"
 * theory, NOT JAudio specifically (ruled out structurally: real
 * decompiled JAudio is C++ with vtables/mangling, this cluster has
 * neither; more likely a thin wrapper on raw AX/DSP mailbox calls or a
 * fully custom driver - see kero_undecompiled_leads memory). For each active
 * "channel" record in the 0xBC-stride lbl_8028CDC0 array (count
 * lbl_8029C6EC), first walks its 2 task/voice linked lists (link fields
 * at +0xC and +0x14 off the "voice" node reached via the channel's own
 * +0x48/+0x4C head pointers) calling MaybeIntegrateDspParamDeltas for
 * each, then flattens the +0x48 list into a scratch pointer array
 * (lbl_8028D3A0), sorts it once via MaybeSortDspTasksByField1C(arr, 0,
 * count-1) using each task's own +0x1C priority field, and processes the
 * sorted tasks back-to-front, building one DSP command-stream entry per
 * task into the shared ring buffer (lbl_8029C68x/69x/6A0/6A4 cluster - a
 * chain of 0x180-byte chunks, each one's "next chunk" link backpatched
 * once its real length is known). Each task's own mode byte (+0x90,
 * values 0/1/2/3/4-6) selects one of several "note" (+0x7C) field-copy
 * shapes that seed a small local "note copy" struct (temp_r19_2 below,
 * reached via the channel's own linked-list traversal), computes a
 * playback-position pair (+0x72/0x74 "start", +0x76/0x78 "end") from the
 * note's own timing fields, forwards up to 9 pitch/volume/pan-style s16
 * deltas through fn_80115730/fn_80115824 - now identified as
 * MaybeAccumulateRampFieldChangedBit/MaybeSnapRampFieldToTarget
 * (dsp/AccumulateRampFieldChangedBit.c, game/SnapRampFieldToTarget.c);
 * fn_80115824's own signature is independently confirmed TRUE 100%,
 * fn_80115730's real logic/branch structure is 100% confirmed against
 * ground-truth disasm (NonMatching only on an identical-tail-folding
 * gap, see its own file comment), and finally - once a running per-frame
 * byte/time budget
 * (compared against __OSBusClock/400/5000) is exceeded - either bails out
 * of the whole per-record loop (skipping the rest of this frame's tasks,
 * each one still getting its fn_8011815C/MaybeInvokeAnimCallback(_, 1)
 * "carried over" housekeeping call) or emits the built note-copy struct's
 * address into the command stream. At the very end of each channel's
 * processing it quantizes the channel's own 9-entry accumulator array
 * (task+4..task+0x24, matching MaybeIntegrateDspParamDeltas's own
 * documented array) via the usual 9x MaybeQuantizeDspAccumulatorStep run
 * into a {s32,s16}-pair record pointed to by task+0, then DC-flushes it.
 *
 * Every task/channel/note pointer below is left as a raw offset cast
 * (typed `void *`/byte-pointer only) rather than a named struct: several
 * offsets used here on the "task" pointer (+0x1C, +0x90, +0x9C, +0xA0)
 * exactly match already-confirmed fields on the real g_slotRecords
 * SlotRecord struct (include/game/SlotRecord.h) - strong circumstantial
 * evidence "task" IS a SlotRecord* - but SlotRecord's current typedef
 * doesn't yet cover the dozens of OTHER offsets this function also
 * touches, and retyping/extending it here risked destabilizing 3 other
 * files that already reference it; left as a documented lead for a
 * future consolidation pass instead of guessed under time pressure.
 *
 * ONE exception, done narrowly: `temp_r29 + 0xA4` (this loop's "task"
 * pointer's ramp sub-state, forwarded to dsp/PitchRampState.c's 5
 * RampState* functions) is now `&((SlotRecord *) temp_r29)->ramp` via a
 * local `ramp` alias declared where temp_r29 itself is assigned
 * (loop_227) - safe to confirm in isolation because temp_r29 is single-
 * assignment for the whole loop body and its +0xA4 uses are ALL fed
 * straight to those 5 functions, unlike the general "task" pointer's
 * other offsets. This is UNLIKE +0xC (the active-task-list `next` link),
 * which is reused at the same byte offset by several unrelated locals in
 * this function (an unrelated "note copy" struct, a list iterator, ...) -
 * a prior pass correctly declined to guess which is which there, and nothing
 * about +0xA4's own investigation changes that: +0xC stays raw. Confirmed via
 * raw_bytes_match that this one change is byte-identical to the prior raw-
 * offset form (2106/2106 word-diffs, unchanged) - a real, checked
 * improvement in documentation accuracy, not a match-percentage change (this
 * function was and remains NonMatching, 84% fuzzy, per the note below).
 *
 * m2c decoded this whole 0x21B8-byte function as one piece without
 * losing track of any branch/loop, but (matching this cluster's own
 * established pattern - see SortDspTasksByField1C.c's comment) invented
 * 3 wrong call-site argument lists that were cross-checked and fixed
 * directly against the raw disasm: a MaybeIntegrateDspParamDeltas call
 * missing its real 2nd argument (recovered from the same "-4(iterator)"
 * task pointer the surrounding fn_8011815C/MaybeInvokeAnimCallback calls
 * already use), a MaybeInvokeAnimCallback call with 2 bogus extra
 * arguments (an unrelated counter-array increment that m2c folded into
 * the call instead of leaving as the separate statement it already was),
 * and an fn_801139CC call with a bogus 2nd argument (that value was
 * already consumed by an earlier, independent store one instruction
 * prior). All 3 fixes are confirmed directly against
 * build/GKREB2/asm/auto_01_80115EC0_text.s.
 *
 * NonMatching, real logic/control-flow confirmed at the structural level
 * described above; all of this function's DSP-cluster sibling callees
 * (fn_801139CC/fn_801139F4/fn_80113B44/fn_80113CAC/fn_80115730 - now all
 * identified, see the extern blocks above) are themselves NonMatching or
 * have their own residual register-allocation gaps, so this function
 * inherits no exact-match headroom from them either; a function this size
 * (2158 real instructions) is not a realistic byte-exact target in one
 * pass regardless - landed per this project's standing preference for
 * an honest, structurally-verified NonMatching over chasing an exact
 * match here. objdiff-cli reports 84.36% fuzzy match out of the gate
 * (no per-instruction tuning attempted beyond the 2 fixes below) -
 * unusually high for a function this size, itself evidence the overall
 * control-flow/field-offset translation is substantially correct, not
 * just "compiles and looks plausible." 2 real fixes already applied from
 * a first raw_bytes_match diff pass: `extra_cflags=["-use_lmw_stmw
 * off"]` (retail's real prologue calls the shared `_savegpr_14` runtime
 * helper for its wide callee-saved-register range, the opposite of this
 * project's own `-use_lmw_stmw on` cflags_base default - same fix this
 * cluster's own SortDspTasksByField1C.c already needed), and typing
 * `lbl_8029C6A4` as `u32` not `s32` (retail's zero-check uses `cmplwi`,
 * an unsigned compare). Residual gap is register-number/frame-offset
 * tie-breaks (e.g. retail keeps a "current channel record" pointer in
 * r16 where this compiles it into r14, shifting several nearby stack
 * offsets by 4) spread across the whole function - the same class of
 * -O4 register-allocation plateau already accepted elsewhere in this
 * cluster, not chased further given the function's size.
 */
void MaybeBuildDspCommandBuffer(u32 arg0, u32 arg1) {
    u8 *sp28;
    u8 sp24;
    u32 sp20;
    u32 sp1C;
    s16 sp10arr[5];
    u16 spE;
    u16 spC;
    u32 sp8;

    u8 *temp_r16;
    void *var_r14;
    void *temp_r17;
    void *var_r14_2;

    u8 *temp_r15;
    u8 *temp_r19_3;
    void *var_r20;
    void *temp_r21;

    u8 *var_r3;
    u32 var_r14_3;
    u8 *var_r14_4;
    u32 var_r28;
    s32 sortHi;

    u8 *temp_r29;
    u8 *temp_r19_2;
    u8 temp_r3;
    s32 var_r17_2;
    u32 temp_r0_2;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u32 temp_r4_2;
    u32 temp_r3_4;
    u32 var_r24;
    u32 var_r25;
    u32 temp_r4_3;
    u32 temp_r5;
    u8 *temp_r6;
    u32 temp_r7;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 var_r0;
    u32 var_r5;
    u32 temp_r0_3;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r0_5;
    u32 temp_r3_6;
    u32 temp_r6_4;
    u32 temp_r3_7;
    u32 temp_r5_2;
    u32 temp_r6_5;
    u32 temp_r4_8;
    u32 var_r15;
    u32 var_r26;
    u32 temp_r5_3;
    u32 temp_r4_9;
    u32 temp_r0_7;
    u32 var_r27;
    u16 temp_r3_8;
    u16 temp_r3_9;
    u16 temp_r3_10;
    u16 temp_r3_11;
    u16 temp_r3_12;
    u16 temp_r3_13;
    u16 temp_r3_14;
    u16 temp_r3_15;
    u16 temp_r3_16;
    u8 *temp_r17_4;
    u16 var_r21;
    s32 var_r17_3;
    u32 temp_r20;
    u32 temp_r20_2;
    u32 temp_r20_3;
    u32 temp_r20_4;
    u32 temp_r20_5;
    u16 temp_r0_8;
    u32 temp_r4_10;
    u32 temp_r7_2;
    u32 temp_r6_6;
    u32 temp_r5_4;
    u32 temp_r3_17;

    u32 var_r22b_off; /* unused placeholder to keep numbering stable */
    u8 *var_r22;
    u32 temp_r4_11;
    u32 var_r27_2;
    u32 temp_r6_7;
    u16 temp_r5_5;
    s32 temp_r30;
    u32 temp_r3_18;
    u32 var_r5_2;
    u8 *temp_r17_5;
    u32 temp_r3_19;
    u32 temp_r4_12;
    u32 temp_r4_13;
    u32 temp_r4_14;
    void *temp_r3_20;
    u16 temp_r4_15;
    s32 temp_r23;
    u32 var_r23_2;
    u32 var_r23;
    u32 var_r28_2;
    u8 *var_r14_5;
    u32 var_r14_6;
    u32 var_r18_2b; /* unused placeholder to keep numbering stable */
    u8 *var_r18_2;

    u32 temp_r14_4v;
    u32 temp_r14_2;
    u32 temp_r14_3;
    u32 temp_r17_6;
    u32 temp_r17_7;
    u32 temp_r17_8;
    u32 temp_r17_9;
    u32 temp_r14_5v;
    u32 temp_r14_7;
    u32 temp_r14_8;
    u32 temp_r5_6;
    u32 temp_r5_7;
    u32 temp_r14_6v;
    u16 var_r16;
    u32 temp_r0_9;
    u8 *temp_r4_16;

    sp8 = arg0;
    lbl_8029C684 = NULL;
    lbl_8029C698 = (u8 *) lbl_8029C6A0;
    lbl_8029C690 = (u8 *) lbl_8029C6A0;
    lbl_8029C694 = (u8 *) lbl_8029C6A0 + 0x180;

    if (arg1 < 0xC8U) {
        var_r23 = 0x28BEU;
    } else {
        var_r23 = ((arg1 - 0xC8) * ((__OSBusClock / 400) / 5000)) + 0x28BE;
    }
    if (lbl_8029C6A4 != 0) {
        var_r23 += 0xAFC8;
    }

    sp10arr[0] = 0;
    sp28 = lbl_8028CDC0;
    sp24 = 0;

loop_265:
    if (sp24 < lbl_8029C6EC) {
        temp_r16 = sp28 + (sp24 * 0xBC);
        if (M2C_FIELD(temp_r16, u8 *, 0x50) == 1) {
            var_r14 = M2C_FIELD(temp_r16, void **, 0x48);
        loop_16:
            if (var_r14 != NULL) {
                temp_r17 = M2C_FIELD(var_r14, void **, 0xC);
                if ((M2C_FIELD(var_r14, u8 *, 0xED) != 0) || (M2C_FIELD(var_r14, s32 *, 0x24) & 0x20)) {
                    MaybeIntegrateDspParamDeltas(temp_r16, var_r14);
                    if ((M2C_FIELD(var_r14, s32 *, 0xE8) + 0x10000) != -1) {
                        MaybeInvokeAnimCallback(var_r14, 3);
                    }
                    if ((M2C_FIELD(var_r14, u8 *, 0xEC) != 1) || (M2C_FIELD(var_r14, u8 *, 0xEE) != 0)) {
                        fn_8011815C(var_r14);
                        M2C_FIELD(var_r14, u8 *, 0xEE) = 0;
                    }
                }
                var_r14 = temp_r17;
                goto loop_16;
            }
            var_r14_2 = M2C_FIELD(temp_r16, void **, 0x4C);
        loop_19:
            if (var_r14_2 != NULL) {
                MaybeIntegrateDspParamDeltas(temp_r16, var_r14_2);
                var_r14_2 = M2C_FIELD(var_r14_2, void **, 0x14);
                goto loop_19;
            }
            M2C_FIELD(temp_r16, void **, 0x4C) = NULL;

            if ((lbl_8029C698 + 6) > (lbl_8029C694 - 8)) {
                M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                temp_r14_2 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                if (lbl_8029C684 != NULL) {
                    M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r14_2;
                    DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                } else {
                    lbl_8029C69C = (u16) temp_r14_2;
                }
                lbl_8029C684 = lbl_8029C698;
                lbl_8029C68C = (u16) temp_r14_2;
                lbl_8029C688 = lbl_8029C690;
                lbl_8029C698 = lbl_8029C694;
                lbl_8029C690 = lbl_8029C694;
                lbl_8029C694 += 0x180;
            }

            var_r17_2 = 0; /* unused (parallels dead sp1C-style reset below) */
            M2C_FIELD(lbl_8029C698, s16 *, 0) = 0;
            var_r18_2b = 0U;
            var_r23 += 0x2C62;
            M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) M2C_FIELD(temp_r16, u32 *, 0) >> 0x10U);
            M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) M2C_FIELD(temp_r16, u32 *, 0);
            lbl_8029C698 += 6;

            {
                u32 var_r18 = 0U;
                u32 chunkLen32;
            loop_32:
                if (var_r18 < M2C_FIELD(temp_r16, u8 *, 0x52)) {
                    if ((lbl_8029C698 + 0xC) > (lbl_8029C694 - 8)) {
                        M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                        M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                        M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                        chunkLen32 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                        if (lbl_8029C684 != NULL) {
                            M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) chunkLen32;
                            DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                        } else {
                            lbl_8029C69C = (u16) chunkLen32;
                        }
                        lbl_8029C684 = lbl_8029C698;
                        lbl_8029C68C = (u16) chunkLen32;
                        lbl_8029C688 = lbl_8029C690;
                        lbl_8029C698 = lbl_8029C694;
                        lbl_8029C690 = lbl_8029C694;
                        lbl_8029C694 += 0x180;
                    }
                    var_r23 += 0x294D;
                    var_r18 += 1;
                    M2C_FIELD(lbl_8029C698, s16 *, 0) = 1;
                    M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) M2C_FIELD((lbl_8028CDC0 + (M2C_FIELD(sp28 + (sp24 * 0xBC), u8 *, 0x58) * 0xBC) + ((g_debugMarkerToggle ^ 1) * 4)), u32 *, 0x28) >> 0x10U);
                    M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) M2C_FIELD((lbl_8028CDC0 + (M2C_FIELD(sp28 + (sp24 * 0xBC), u8 *, 0x58) * 0xBC) + ((g_debugMarkerToggle ^ 1) * 4)), s32 *, 0x28);
                    M2C_FIELD(lbl_8029C698, u16 *, 6) = M2C_FIELD(temp_r16, u16 *, 0x5A);
                    M2C_FIELD(lbl_8029C698, u16 *, 8) = M2C_FIELD(temp_r16, u16 *, 0x5C);
                    M2C_FIELD(lbl_8029C698, u16 *, 0xA) = M2C_FIELD(temp_r16, u16 *, 0x5E);
                    lbl_8029C698 += 0xC;
                    goto loop_32;
                }
            }

            /* flatten the +0x48 task list into the shared scratch pointer
             * array, then sort it once by each task's own +0x1C field */
            {
                void *cur = M2C_FIELD(temp_r16, void **, 0x48);
                var_r3 = lbl_8028D3A0;
                var_r14_3 = 0;
                while (cur != NULL) {
                    *(void **) var_r3 = cur;
                    var_r3 += 4;
                    var_r14_3 += 1;
                    cur = M2C_FIELD(cur, void **, 0xC);
                }
            }
            sortHi = (s32) var_r14_3 - 1;
            MaybeSortDspTasksByField1C((void **) lbl_8028D3A0, 0, sortHi);

            var_r28 = var_r14_3;
            var_r14_4 = lbl_8028D3A0 + (var_r14_3 * 4);
            sp1C = 0U;

        loop_227:
            if (var_r28 > 0) {
                RampState *ramp;
                temp_r29 = *(u8 **) (var_r14_4 - 4);
                /* temp_r29 is confirmed the same SlotRecord*-shaped "task"
                 * record as everywhere else in this function - it's pulled
                 * straight out of lbl_8028D3A0, the scratch pointer array
                 * flattened (a few lines above) from the same +0x48/+0xC
                 * task list this whole function walks, and offsets already
                 * used on it below (+0x1C, +0x90, +0x9C, +0xA0, the 9-word
                 * +4..+0x24 accumulator array) already match SlotRecord's
                 * confirmed fields. Its +0xA4 is genuinely SlotRecord.ramp
                 * (RampState, include/game/RampState.h): every +0xA4 use
                 * below feeds one of dsp/PitchRampState.c's 5 RampState*
                 * functions. This is UNLIKE the +0xC family (game/task list
                 * "next" pointer), which is reused across several unrelated
                 * locals at the same byte offset by coincidence in this
                 * function and was deliberately left alone. */
                ramp = &((SlotRecord *) temp_r29)->ramp;
                temp_r3 = M2C_FIELD(temp_r29, u8 *, 0xEC);
                if (temp_r3 != 0) {
                    temp_r19_2 = *(u8 **) temp_r29;
                    sp10arr[1] = 0;
                    sp10arr[2] = 0;
                    sp10arr[3] = 0;
                    sp10arr[4] = 0;

                    if (temp_r3 == 1) {
                        M2C_FIELD(temp_r29, s32 *, 0xE8) = -1;
                        M2C_FIELD(*(u8 **) temp_r29, s16 *, 0x66) = (s16) 0x8000;
                        if (fn_801139CC(ramp) != 0) {
                            MaybeInvokeAnimCallback(temp_r29, 0);
                            fn_8011815C(temp_r29);
                            goto block_226;
                        }
                        M2C_FIELD(temp_r29, s32 *, 0xE8) = -1;
                        if (M2C_FIELD(temp_r29, u8 *, 0x90) != 5) {
                            goto block_45;
                        }
                        M2C_FIELD(temp_r29, u32 *, 0x98) = 0U;
                        M2C_FIELD(temp_r29, s32 *, 0xE8) = MaybeInvokeAnimCallback(temp_r29, 2);
                        if (M2C_FIELD(temp_r29, u32 *, 0x98) == 0U) {
                            MaybeInvokeAnimCallback(temp_r29, 1);
                            fn_8011815C(temp_r29);
                            goto block_226;
                        }
                    block_45:
                        M2C_FIELD(temp_r19_2, s16 *, 0xAA) = 0;
                        M2C_FIELD(temp_r19_2, s16 *, 0xAC) = 0;
                        M2C_FIELD(temp_r19_2, s16 *, 0xAE) = 0;
                        M2C_FIELD(temp_r19_2, s16 *, 0xB0) = 0;
                        M2C_FIELD(temp_r19_2, s16 *, 0xB2) = 0;

                        if (M2C_FIELD(temp_r29, s32 *, 0xF0) & 0x80000000) {
                            memset(M2C_FIELD(temp_r29, void **, 8), 0, 0x40);
                            DCFlushRange(M2C_FIELD(temp_r29, void **, 8), 0x40U);
                            M2C_FIELD(temp_r19_2, u16 *, 0x40) = M2C_FIELD(temp_r29, u16 *, 0xD0);
                            M2C_FIELD(temp_r19_2, u16 *, 0x3C) = M2C_FIELD(temp_r29, u16 *, 0xD0);
                            M2C_FIELD(temp_r19_2, u16 *, 0x42) = M2C_FIELD(temp_r29, u16 *, 0xD2);
                            M2C_FIELD(temp_r19_2, u16 *, 0x3E) = M2C_FIELD(temp_r29, u16 *, 0xD2);
                            M2C_FIELD(temp_r19_2, s16 *, 0x36) = 1;
                        } else {
                            M2C_FIELD(temp_r19_2, s16 *, 0x36) = 0;
                        }

                        temp_r0_2 = M2C_FIELD(temp_r29, u8 *, 0x90);
                        switch ((s32) temp_r0_2) {
                        default:
                        case 0:
                            M2C_FIELD(temp_r19_2, s16 *, 0x70) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9E) = 0;
                            temp_r3_2 = M2C_FIELD(temp_r29, void **, 0x7C);
                            M2C_FIELD(temp_r19_2, s16 *, 0xA4) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0xA2) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0xA0) = (s16) M2C_FIELD(temp_r3_2, u8 *, 2);
                            M2C_FIELD(temp_r19_2, s16 *, 0x7E) = M2C_FIELD(temp_r3_2, s16 *, 8);
                            M2C_FIELD(temp_r19_2, s16 *, 0x80) = M2C_FIELD(temp_r3_2, s16 *, 0xA);
                            M2C_FIELD(temp_r19_2, s16 *, 0x82) = M2C_FIELD(temp_r3_2, s16 *, 0xC);
                            M2C_FIELD(temp_r19_2, s16 *, 0x84) = M2C_FIELD(temp_r3_2, s16 *, 0xE);
                            M2C_FIELD(temp_r19_2, s16 *, 0x86) = M2C_FIELD(temp_r3_2, s16 *, 0x10);
                            M2C_FIELD(temp_r19_2, s16 *, 0x88) = M2C_FIELD(temp_r3_2, s16 *, 0x12);
                            M2C_FIELD(temp_r19_2, s16 *, 0x8A) = M2C_FIELD(temp_r3_2, s16 *, 0x14);
                            M2C_FIELD(temp_r19_2, s16 *, 0x8C) = M2C_FIELD(temp_r3_2, s16 *, 0x16);
                            M2C_FIELD(temp_r19_2, s16 *, 0x8E) = M2C_FIELD(temp_r3_2, s16 *, 0x18);
                            M2C_FIELD(temp_r19_2, s16 *, 0x90) = M2C_FIELD(temp_r3_2, s16 *, 0x1A);
                            M2C_FIELD(temp_r19_2, s16 *, 0x92) = M2C_FIELD(temp_r3_2, s16 *, 0x1C);
                            M2C_FIELD(temp_r19_2, s16 *, 0x94) = M2C_FIELD(temp_r3_2, s16 *, 0x1E);
                            M2C_FIELD(temp_r19_2, s16 *, 0x96) = M2C_FIELD(temp_r3_2, s16 *, 0x20);
                            M2C_FIELD(temp_r19_2, s16 *, 0x98) = M2C_FIELD(temp_r3_2, s16 *, 0x22);
                            M2C_FIELD(temp_r19_2, s16 *, 0x9A) = M2C_FIELD(temp_r3_2, s16 *, 0x24);
                            M2C_FIELD(temp_r19_2, s16 *, 0x9C) = M2C_FIELD(temp_r3_2, s16 *, 0x26);
                            M2C_FIELD(temp_r29, s32 *, 0xDC) = 0;
                            var_r24 = M2C_FIELD(temp_r29, u32 *, 0x78) * 2;
                            var_r25 = var_r24 + 2;
                            M2C_FIELD(temp_r29, u32 *, 0xD8) = 0U;
                            temp_r4_2 = M2C_FIELD(temp_r29, u8 *, 0x90);
                            if ((temp_r4_2 == 4) || (temp_r4_2 == 5)) {
                                M2C_FIELD(temp_r19_2, s16 *, 0x10) = 1;
                            } else {
                                M2C_FIELD(temp_r19_2, s16 *, 0xB8) = M2C_FIELD(temp_r3_2, s16 *, 4);
                                M2C_FIELD(temp_r19_2, s16 *, 0xB6) = M2C_FIELD(temp_r3_2, s16 *, 6);
                                M2C_FIELD(temp_r19_2, s16 *, 0xB4) = (s16) M2C_FIELD(temp_r3_2, u8 *, 3);
                                M2C_FIELD(temp_r19_2, s16 *, 0x10) = 0;
                            }
                            break;
                        case 1:
                            M2C_FIELD(temp_r19_2, s16 *, 0x70) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9E) = 0;
                            temp_r4_3 = M2C_FIELD(temp_r29, u32 *, 0x80);
                            temp_r3_3 = M2C_FIELD(temp_r29, void **, 0x7C);
                            temp_r5 = (temp_r4_3 + 0xD) / 7;
                            temp_r4_4 = ((temp_r4_3 + 0xD) - temp_r5) / 2 + temp_r5;
                            temp_r7 = temp_r4_4 >> 3U;
                            temp_r6 = temp_r3_3 + (temp_r7 * 6);
                            M2C_FIELD(temp_r19_2, s16 *, 0xA4) = M2C_FIELD(temp_r6, s16 *, 0x28);
                            M2C_FIELD(temp_r19_2, s16 *, 0xA2) = M2C_FIELD(temp_r6, s16 *, 0x2A);
                            M2C_FIELD(temp_r19_2, s16 *, 0xA0) = (s16) M2C_FIELD(temp_r6, u8 *, 0x2C);
                            M2C_FIELD(temp_r19_2, s16 *, 0xB8) = M2C_FIELD(temp_r3_3, s16 *, 4);
                            M2C_FIELD(temp_r19_2, s16 *, 0xB6) = M2C_FIELD(temp_r3_3, s16 *, 6);
                            M2C_FIELD(temp_r19_2, s16 *, 0xB4) = (s16) M2C_FIELD(temp_r3_3, u8 *, 3);
                            M2C_FIELD(temp_r19_2, s16 *, 0x7E) = M2C_FIELD(temp_r3_3, s16 *, 8);
                            M2C_FIELD(temp_r19_2, s16 *, 0x80) = M2C_FIELD(temp_r3_3, s16 *, 0xA);
                            M2C_FIELD(temp_r19_2, s16 *, 0x82) = M2C_FIELD(temp_r3_3, s16 *, 0xC);
                            M2C_FIELD(temp_r19_2, s16 *, 0x84) = M2C_FIELD(temp_r3_3, s16 *, 0xE);
                            M2C_FIELD(temp_r19_2, s16 *, 0x86) = M2C_FIELD(temp_r3_3, s16 *, 0x10);
                            M2C_FIELD(temp_r19_2, s16 *, 0x88) = M2C_FIELD(temp_r3_3, s16 *, 0x12);
                            M2C_FIELD(temp_r19_2, s16 *, 0x8A) = M2C_FIELD(temp_r3_3, s16 *, 0x14);
                            M2C_FIELD(temp_r19_2, s16 *, 0x8C) = M2C_FIELD(temp_r3_3, s16 *, 0x16);
                            M2C_FIELD(temp_r19_2, s16 *, 0x8E) = M2C_FIELD(temp_r3_3, s16 *, 0x18);
                            M2C_FIELD(temp_r19_2, s16 *, 0x90) = M2C_FIELD(temp_r3_3, s16 *, 0x1A);
                            M2C_FIELD(temp_r19_2, s16 *, 0x92) = M2C_FIELD(temp_r3_3, s16 *, 0x1C);
                            M2C_FIELD(temp_r19_2, s16 *, 0x94) = M2C_FIELD(temp_r3_3, s16 *, 0x1E);
                            M2C_FIELD(temp_r19_2, s16 *, 0x96) = M2C_FIELD(temp_r3_3, s16 *, 0x20);
                            M2C_FIELD(temp_r19_2, s16 *, 0x98) = M2C_FIELD(temp_r3_3, s16 *, 0x22);
                            M2C_FIELD(temp_r19_2, s16 *, 0x9A) = M2C_FIELD(temp_r3_3, s16 *, 0x24);
                            M2C_FIELD(temp_r19_2, s16 *, 0x9C) = M2C_FIELD(temp_r3_3, s16 *, 0x26);
                            M2C_FIELD(temp_r29, u32 *, 0xD8) = temp_r7 * 0xE;
                            var_r24 = M2C_FIELD(temp_r29, u32 *, 0x78) * 2;
                            var_r25 = var_r24 + (((temp_r4_4 * 2) & 0xFFFFFFF0) + 2);
                            M2C_FIELD(temp_r29, s32 *, 0xDC) = 0;
                            break;
                        case 3:
                            M2C_FIELD(temp_r19_2, s16 *, 0x70) = 0x19;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9E) = 0x100;
                            M2C_FIELD(temp_r19_2, s16 *, 0x7E) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x80) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x82) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x84) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x86) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x88) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x8A) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x8C) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x8E) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x90) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x92) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x94) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x96) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x98) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9A) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9C) = 0;
                            temp_r3_4 = M2C_FIELD(temp_r29, u32 *, 0x80);
                            var_r24 = M2C_FIELD(temp_r29, u32 *, 0x78);
                            M2C_FIELD(temp_r29, u32 *, 0xD8) = temp_r3_4;
                            var_r25 = temp_r3_4 + var_r24;
                            M2C_FIELD(temp_r29, s32 *, 0xDC) = 0;
                            break;
                        case 2:
                            M2C_FIELD(temp_r19_2, s16 *, 0x70) = 0xA;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9E) = 0x800;
                            M2C_FIELD(temp_r19_2, s16 *, 0x7E) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x80) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x82) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x84) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x86) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x88) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x8A) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x8C) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x8E) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x90) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x92) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x94) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x96) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x98) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9A) = 0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x9C) = 0;
                            temp_r4_5 = M2C_FIELD(temp_r29, u32 *, 0x80);
                            var_r24 = M2C_FIELD(temp_r29, u32 *, 0x78) / 2;
                            M2C_FIELD(temp_r29, u32 *, 0xD8) = temp_r4_5;
                            var_r25 = temp_r4_5 + var_r24;
                            M2C_FIELD(temp_r29, s32 *, 0xDC) = 0;
                            break;
                        }

                        M2C_FIELD(temp_r19_2, u16 *, 0x7A) = (u16) (var_r25 >> 0x10U);
                        M2C_FIELD(temp_r19_2, u16 *, 0x7C) = (u16) var_r25;
                        M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) var_r25;

                        if (M2C_FIELD(temp_r29, u32 *, 0x8C) != 0U) {
                            M2C_FIELD(temp_r19_2, s16 *, 0x6E) = 1;
                            temp_r0_3 = M2C_FIELD(temp_r29, u8 *, 0x90);
                            if (temp_r0_3 == 4) {
                                temp_r4_10 = M2C_FIELD(temp_r29, s32 *, 0x88);
                                temp_r6_2 = M2C_FIELD(temp_r29, u32 *, 0x8C) - 1;
                                temp_r6_3 = temp_r4_10 + temp_r6_2;
                                temp_r4_6 = (temp_r4_10 + temp_r6_2) / 7;
                                M2C_FIELD(temp_r29, u8 *, 0x9C) = 0U;
                                var_r0 = (M2C_FIELD(temp_r29, u32 *, 0x94) * 2) + 2;
                                temp_r5_3 = (temp_r6_3 - temp_r4_6) / 2 + temp_r4_6;
                                var_r5 = temp_r6_3 + ((var_r24 + (((temp_r5_3 * 2) & 0xFFFFFFF0) + 2)) - ((temp_r5_3 >> 3U) * 0xE));
                            } else if ((temp_r0_3 < 2) || (temp_r0_3 >= 6)) {
                                temp_r4_7 = var_r24 + M2C_FIELD(temp_r29, s32 *, 0x88);
                                var_r0 = temp_r4_7;
                                var_r5 = M2C_FIELD(temp_r29, u32 *, 0x8C) + (temp_r4_7 - 1);
                            } else {
                                temp_r4_10 = M2C_FIELD(temp_r29, s32 *, 0x88);
                                temp_r6_2 = M2C_FIELD(temp_r29, u32 *, 0x8C) - 1;
                                temp_r6_3 = temp_r4_10 + temp_r6_2;
                                temp_r4_6 = (temp_r4_10 + temp_r6_2) / 7;
                                M2C_FIELD(temp_r29, u8 *, 0x9C) = 0U;
                                var_r0 = (M2C_FIELD(temp_r29, u32 *, 0x94) * 2) + 2;
                                temp_r5_3 = (temp_r6_3 - temp_r4_6) / 2 + temp_r4_6;
                                var_r5 = temp_r6_3 + ((var_r24 + (((temp_r5_3 * 2) & 0xFFFFFFF0) + 2)) - ((temp_r5_3 >> 3U) * 0xE));
                            }
                            M2C_FIELD(temp_r19_2, s16 *, 0x72) = (s16) (var_r0 >> 0x10U);
                            M2C_FIELD(temp_r19_2, u16 *, 0x74) = (u16) var_r0;
                            M2C_FIELD(temp_r19_2, s16 *, 0x76) = (s16) (var_r5 >> 0x10U);
                            M2C_FIELD(temp_r19_2, u16 *, 0x78) = (u16) var_r5;
                            M2C_FIELD(temp_r19_2, u16 *, 0xBA) = 0U;
                        } else {
                            M2C_FIELD(temp_r19_2, s16 *, 0x6E) = 0;
                            temp_r0_5 = M2C_FIELD(temp_r29, u8 *, 0x90);
                            switch ((s32) temp_r0_5) {
                            default:
                                temp_r5_3 = M2C_FIELD(temp_r29, u32 *, 0x84);
                                temp_r4_9 = M2C_FIELD(temp_r29, u32 *, 0x84) / 7;
                                var_r15 = (lbl_8029C680 * 2) + 2;
                                temp_r0_7 = (temp_r5_3 - temp_r4_9) / 2 + temp_r4_9;
                                var_r26 = var_r24 + (((temp_r0_7 * 2) & 0xFFFFFFF0) + 2 + (temp_r5_3 - ((temp_r0_7 >> 3U) * 0xE)));
                                break;
                            case 3:
                                var_r15 = lbl_8029C680;
                                var_r26 = var_r24 + M2C_FIELD(temp_r29, u32 *, 0x84);
                                break;
                            case 2:
                                var_r26 = var_r24 + M2C_FIELD(temp_r29, u32 *, 0x84);
                                var_r15 = lbl_8029C680 / 2;
                                break;
                            }
                            M2C_FIELD(temp_r19_2, s16 *, 0x72) = (s16) (var_r15 >> 0x10U);
                            M2C_FIELD(temp_r19_2, u16 *, 0x74) = (u16) var_r15;
                            M2C_FIELD(temp_r19_2, s16 *, 0x76) = (s16) (var_r26 >> 0x10U);
                            M2C_FIELD(temp_r19_2, u16 *, 0x78) = (u16) var_r26;
                        }

                        M2C_FIELD(temp_r19_2, u16 *, 8) = M2C_FIELD(temp_r29, u16 *, 0xCC);
                        M2C_FIELD(temp_r19_2, u16 *, 0xA) = M2C_FIELD(temp_r29, u16 *, 0xCE);
                        var_r27 = M2C_FIELD(temp_r29, u8 *, 0xD4);
                        M2C_FIELD(temp_r19_2, u16 *, 0xE) = (u16) (var_r27 == 0);
                        temp_r3_8 = M2C_FIELD(temp_r29, u16 *, 0x4C);
                        M2C_FIELD(temp_r29, u16 *, 0x5E) = temp_r3_8;
                        M2C_FIELD(temp_r19_2, u16 *, 0x12) = temp_r3_8;
                        temp_r3_9 = M2C_FIELD(temp_r29, u16 *, 0x4E);
                        M2C_FIELD(temp_r29, u16 *, 0x60) = temp_r3_9;
                        M2C_FIELD(temp_r19_2, u16 *, 0x16) = temp_r3_9;
                        temp_r3_10 = M2C_FIELD(temp_r29, u16 *, 0x50);
                        M2C_FIELD(temp_r29, u16 *, 0x62) = temp_r3_10;
                        M2C_FIELD(temp_r19_2, u16 *, 0x2E) = temp_r3_10;
                        temp_r3_11 = M2C_FIELD(temp_r29, u16 *, 0x52);
                        M2C_FIELD(temp_r29, u16 *, 0x64) = temp_r3_11;
                        M2C_FIELD(temp_r19_2, u16 *, 0x1A) = temp_r3_11;
                        temp_r3_12 = M2C_FIELD(temp_r29, u16 *, 0x54);
                        M2C_FIELD(temp_r29, u16 *, 0x66) = temp_r3_12;
                        M2C_FIELD(temp_r19_2, u16 *, 0x1E) = temp_r3_12;
                        temp_r3_13 = M2C_FIELD(temp_r29, u16 *, 0x56);
                        M2C_FIELD(temp_r29, u16 *, 0x68) = temp_r3_13;
                        M2C_FIELD(temp_r19_2, u16 *, 0x32) = temp_r3_13;
                        M2C_FIELD(temp_r19_2, u16 *, 0xC) = (u16) ((M2C_FIELD(temp_r19_2, u16 *, 0x32) | (M2C_FIELD(temp_r19_2, u16 *, 0x1A) | M2C_FIELD(temp_r19_2, u16 *, 0x1E))) != 0);
                        temp_r3_14 = M2C_FIELD(temp_r29, u16 *, 0x58);
                        M2C_FIELD(temp_r29, u16 *, 0x6A) = temp_r3_14;
                        M2C_FIELD(temp_r19_2, u16 *, 0x22) = temp_r3_14;
                        temp_r3_15 = M2C_FIELD(temp_r29, u16 *, 0x5A);
                        M2C_FIELD(temp_r29, u16 *, 0x6C) = temp_r3_15;
                        M2C_FIELD(temp_r19_2, u16 *, 0x26) = temp_r3_15;
                        temp_r3_16 = M2C_FIELD(temp_r29, u16 *, 0x5C);
                        M2C_FIELD(temp_r29, u16 *, 0x6E) = temp_r3_16;
                        M2C_FIELD(temp_r19_2, u16 *, 0x2A) = temp_r3_16;
                        M2C_FIELD(temp_r19_2, s16 *, 0x14) = 0;
                        M2C_FIELD(temp_r19_2, s16 *, 0x18) = 0;
                        M2C_FIELD(temp_r19_2, u16 *, 0x30) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x1C) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x20) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x34) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x24) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x28) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x2C) = 0U;

                        if (M2C_FIELD(temp_r16, s32 *, 0x54) == 0) {
                            if ((M2C_FIELD(temp_r19_2, u16 *, 0x2A) | (M2C_FIELD(temp_r19_2, u16 *, 0x22) | M2C_FIELD(temp_r19_2, u16 *, 0x26))) != 0) {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 2;
                            }
                            if ((M2C_FIELD(temp_r19_2, u16 *, 0x2A) | (M2C_FIELD(temp_r19_2, u16 *, 0x2E) | M2C_FIELD(temp_r19_2, u16 *, 0x32))) != 0) {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 4;
                            }
                        } else if ((M2C_FIELD(temp_r19_2, u16 *, 0x32) | (M2C_FIELD(temp_r19_2, u16 *, 0x22) | M2C_FIELD(temp_r19_2, u16 *, 0x26))) != 0) {
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 0x10;
                        }

                        sp20 = 1U;
                        M2C_FIELD(temp_r29, u8 *, 0xEC) = 2U;
                        goto block_163;
                    }

                    temp_r0_8 = M2C_FIELD(temp_r29, u8 *, 0x90);
                    if ((temp_r0_8 == 4) || (temp_r0_8 == 5)) {
                        M2C_FIELD(temp_r19_2, s16 *, 0xB4) = (s16) M2C_FIELD(temp_r29, u8 *, 0xA0);
                        if ((M2C_FIELD(temp_r29, u8 *, 0x90) == 5) && (M2C_FIELD(temp_r29, u8 *, 0x9C) == 0) && (M2C_FIELD(temp_r19_2, u16 *, 0xBA) != 0)) {
                            temp_r4_10 = M2C_FIELD(temp_r29, u32 *, 0x98);
                            temp_r7_2 = M2C_FIELD(temp_r29, u32 *, 0x94);
                            temp_r6_6 = temp_r4_10 - 1;
                            temp_r5_4 = (temp_r4_10 - 1) / 7;
                            M2C_FIELD(temp_r29, u32 *, 0x78) = temp_r7_2;
                            temp_r3_17 = (temp_r6_6 - temp_r5_4) / 2 + temp_r5_4;
                            var_r26 = (temp_r7_2 * 2) + (((temp_r3_17 * 2) & 0xFFFFFFF0) + 2 + (temp_r6_6 - ((temp_r3_17 >> 3U) * 0xE)));
                            M2C_FIELD(temp_r19_2, s16 *, 0x76) = (s16) (var_r26 >> 0x10U);
                            M2C_FIELD(temp_r19_2, u16 *, 0x78) = (u16) var_r26;
                            M2C_FIELD(temp_r29, u8 *, 0x9C) = 1U;
                        }
                    }

                    if ((M2C_FIELD(temp_r29, u32 *, 0x8C) == 0U) && (M2C_FIELD(temp_r29, u32 *, 0xD8) >= M2C_FIELD(temp_r29, u32 *, 0x84))) {
                        MaybeInvokeAnimCallback(temp_r29, 0);
                        fn_8011815C(temp_r29);
                        goto block_226;
                    }
                    if ((M2C_FIELD(temp_r29, s32 *, 0x24) & 0x10) && (fn_801139CC(ramp) != 0)) {
                        MaybeInvokeAnimCallback(temp_r29, 0);
                        fn_8011815C(temp_r29);
                        goto block_226;
                    }

                    if (M2C_FIELD(temp_r29, s32 *, 0x24) & 1) {
                        fn_80115824((u16 *) (temp_r19_2 + 0x14), (u16 *) (temp_r29 + 0x5E), M2C_FIELD(temp_r29, u16 *, 0x4C));
                        fn_80115824((u16 *) (temp_r19_2 + 0x18), (u16 *) (temp_r29 + 0x60), M2C_FIELD(temp_r29, u16 *, 0x4E));
                        fn_80115824((u16 *) (temp_r19_2 + 0x30), (u16 *) (temp_r29 + 0x62), M2C_FIELD(temp_r29, u16 *, 0x50));
                        var_r17_2 = 1;
                    } else {
                        temp_r20 = fn_80115730(temp_r19_2 + 0x12, temp_r19_2 + 0x14, temp_r29 + 0x5E, M2C_FIELD(temp_r29, u16 *, 0x4C), &sp10arr[0], 1);
                        temp_r20 |= fn_80115730(temp_r19_2 + 0x16, temp_r19_2 + 0x18, temp_r29 + 0x60, M2C_FIELD(temp_r29, u16 *, 0x4E), &sp10arr[0], 2);
                        var_r17_2 = temp_r20 | fn_80115730(temp_r19_2 + 0x2E, temp_r19_2 + 0x30, temp_r29 + 0x62, M2C_FIELD(temp_r29, u16 *, 0x50), &sp10arr[0], 4);
                    }

                    if (M2C_FIELD(temp_r29, s32 *, 0x24) & 2) {
                        fn_80115824((u16 *) (temp_r19_2 + 0x1C), (u16 *) (temp_r29 + 0x64), M2C_FIELD(temp_r29, u16 *, 0x52));
                        fn_80115824((u16 *) (temp_r19_2 + 0x20), (u16 *) (temp_r29 + 0x66), M2C_FIELD(temp_r29, u16 *, 0x54));
                        fn_80115824((u16 *) (temp_r19_2 + 0x34), (u16 *) (temp_r29 + 0x68), M2C_FIELD(temp_r29, u16 *, 0x56));
                        if ((M2C_FIELD(temp_r19_2, u16 *, 0x34) | (M2C_FIELD(temp_r19_2, u16 *, 0x1C) | M2C_FIELD(temp_r19_2, u16 *, 0x20))) != 0) {
                            var_r17_2 = 1;
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 1;
                        } else if ((M2C_FIELD(temp_r19_2, u16 *, 0x32) | (M2C_FIELD(temp_r19_2, u16 *, 0x1A) | M2C_FIELD(temp_r19_2, u16 *, 0x1E))) != 0) {
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 1;
                        } else {
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFE;
                        }
                    } else if (M2C_FIELD(temp_r19_2, u16 *, 0xC) & 1) {
                        temp_r20_2 = fn_80115730(temp_r19_2 + 0x1A, temp_r19_2 + 0x1C, temp_r29 + 0x64, M2C_FIELD(temp_r29, u16 *, 0x52), &sp10arr[0], 8);
                        temp_r20_2 |= fn_80115730(temp_r19_2 + 0x1E, temp_r19_2 + 0x20, temp_r29 + 0x66, M2C_FIELD(temp_r29, u16 *, 0x54), &sp10arr[0], 0x10);
                        if ((temp_r20_2 | fn_80115730(temp_r19_2 + 0x32, temp_r19_2 + 0x34, temp_r29 + 0x68, M2C_FIELD(temp_r29, u16 *, 0x56), &sp10arr[0], 0x20) | (M2C_FIELD(temp_r19_2, u16 *, 0x32) | (M2C_FIELD(temp_r19_2, u16 *, 0x1A) | M2C_FIELD(temp_r19_2, u16 *, 0x1E)))) == 0) {
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFE;
                        } else {
                            var_r17_2 = 1;
                        }
                    } else {
                        M2C_FIELD(temp_r19_2, u16 *, 0x1C) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x20) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x34) = 0U;
                    }

                    if (M2C_FIELD(temp_r29, s32 *, 0x24) & 4) {
                        if (M2C_FIELD(temp_r16, s32 *, 0x54) == 0) {
                            fn_80115824((u16 *) (temp_r19_2 + 0x24), (u16 *) (temp_r29 + 0x6A), M2C_FIELD(temp_r29, u16 *, 0x58));
                            fn_80115824((u16 *) (temp_r19_2 + 0x28), (u16 *) (temp_r29 + 0x6C), M2C_FIELD(temp_r29, u16 *, 0x5A));
                            fn_80115824((u16 *) (temp_r19_2 + 0x2C), (u16 *) (temp_r29 + 0x6E), M2C_FIELD(temp_r29, u16 *, 0x5C));
                            if ((M2C_FIELD(temp_r19_2, u16 *, 0x2C) | (M2C_FIELD(temp_r19_2, u16 *, 0x24) | M2C_FIELD(temp_r19_2, u16 *, 0x28))) != 0) {
                                var_r17_2 = 1;
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 2;
                            } else if ((M2C_FIELD(temp_r19_2, u16 *, 0x2A) | (M2C_FIELD(temp_r19_2, u16 *, 0x22) | M2C_FIELD(temp_r19_2, u16 *, 0x26))) != 0) {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 2;
                            } else {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFFFFFD;
                            }
                        } else {
                            fn_80115824((u16 *) (temp_r19_2 + 0x24), (u16 *) (temp_r29 + 0x6A), M2C_FIELD(temp_r29, u16 *, 0x58));
                            fn_80115824((u16 *) (temp_r19_2 + 0x28), (u16 *) (temp_r29 + 0x6C), M2C_FIELD(temp_r29, u16 *, 0x5A));
                            if ((M2C_FIELD(temp_r19_2, u16 *, 0x24) | M2C_FIELD(temp_r19_2, u16 *, 0x28)) != 0) {
                                var_r17_2 = 1;
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 0x10;
                            } else if ((M2C_FIELD(temp_r19_2, u16 *, 0x34) | (M2C_FIELD(temp_r19_2, u16 *, 0x32) | (M2C_FIELD(temp_r19_2, u16 *, 0x22) | M2C_FIELD(temp_r19_2, u16 *, 0x26)))) != 0) {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 0x10;
                            } else {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFFFFEF;
                            }
                        }
                    } else if (M2C_FIELD(temp_r16, s32 *, 0x54) == 0) {
                        if (M2C_FIELD(temp_r19_2, u16 *, 0xC) & 2) {
                            temp_r20_3 = fn_80115730(temp_r19_2 + 0x22, temp_r19_2 + 0x24, temp_r29 + 0x6A, M2C_FIELD(temp_r29, u16 *, 0x58), &sp10arr[0], 0x40);
                            temp_r20_3 |= fn_80115730(temp_r19_2 + 0x26, temp_r19_2 + 0x28, temp_r29 + 0x6C, M2C_FIELD(temp_r29, u16 *, 0x5A), &sp10arr[0], 0x80);
                            if ((temp_r20_3 | fn_80115730(temp_r19_2 + 0x2A, temp_r19_2 + 0x2C, temp_r29 + 0x6E, M2C_FIELD(temp_r29, u16 *, 0x5C), &sp10arr[0], 0x100) | (M2C_FIELD(temp_r19_2, u16 *, 0x2A) | (M2C_FIELD(temp_r19_2, u16 *, 0x22) | M2C_FIELD(temp_r19_2, u16 *, 0x26)))) == 0) {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFFFFFD;
                            } else {
                                var_r17_2 = 1;
                            }
                        } else {
                            M2C_FIELD(temp_r19_2, u16 *, 0x24) = 0U;
                            M2C_FIELD(temp_r19_2, u16 *, 0x28) = 0U;
                            M2C_FIELD(temp_r19_2, u16 *, 0x2C) = 0U;
                        }
                    } else if (M2C_FIELD(temp_r19_2, u16 *, 0xC) & 0x10) {
                        temp_r20_5 = fn_80115730(temp_r19_2 + 0x22, temp_r19_2 + 0x24, temp_r29 + 0x6A, M2C_FIELD(temp_r29, u16 *, 0x58), &sp10arr[0], 0x40);
                        if ((temp_r20_5 | fn_80115730(temp_r19_2 + 0x26, temp_r19_2 + 0x28, temp_r29 + 0x6C, M2C_FIELD(temp_r29, u16 *, 0x5A), &sp10arr[0], 0x80) | (M2C_FIELD(temp_r19_2, u16 *, 0x22) | M2C_FIELD(temp_r19_2, u16 *, 0x26))) == 0) {
                            if ((M2C_FIELD(temp_r19_2, u16 *, 0x32) | M2C_FIELD(temp_r19_2, u16 *, 0x34)) == 0) {
                                M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFFFFEF;
                            }
                        } else {
                            var_r17_2 = 1;
                        }
                    } else {
                        M2C_FIELD(temp_r19_2, u16 *, 0x24) = 0U;
                        M2C_FIELD(temp_r19_2, u16 *, 0x28) = 0U;
                        if ((M2C_FIELD(temp_r19_2, u16 *, 0x32) | M2C_FIELD(temp_r19_2, u16 *, 0x34)) != 0) {
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 0x10;
                        }
                    }

                    if (var_r17_2 != 0) {
                        M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 8;
                    } else {
                        M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFFFFF7;
                    }

                    if (M2C_FIELD(temp_r16, s32 *, 0x54) == 0) {
                        if ((M2C_FIELD(temp_r19_2, u16 *, 0x2E) != 0) || (M2C_FIELD(temp_r19_2, u16 *, 0x30) != 0) || (M2C_FIELD(temp_r19_2, u16 *, 0x32) != 0) || (M2C_FIELD(temp_r19_2, u16 *, 0x34) != 0) || (M2C_FIELD(temp_r19_2, u16 *, 0x2A) != 0) || (M2C_FIELD(temp_r19_2, u16 *, 0x2C) != 0)) {
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) |= 4;
                        } else {
                            M2C_FIELD(temp_r19_2, u16 *, 0xC) &= 0xFFFFFFFB;
                        }
                    }

                    if (M2C_FIELD(temp_r29, s32 *, 0x24) & 0x200) {
                        M2C_FIELD(temp_r19_2, u16 *, 0x40) = M2C_FIELD(temp_r29, u16 *, 0xD0);
                        M2C_FIELD(temp_r19_2, u16 *, 0x42) = M2C_FIELD(temp_r29, u16 *, 0xD2);
                    }
                    if (M2C_FIELD(temp_r29, s32 *, 0x24) & 0x100) {
                        M2C_FIELD(temp_r19_2, u16 *, 8) = M2C_FIELD(temp_r29, u16 *, 0xCC);
                    }
                    if (M2C_FIELD(temp_r29, s32 *, 0x24) & 0x80) {
                        M2C_FIELD(temp_r19_2, u16 *, 0xA) = M2C_FIELD(temp_r29, u16 *, 0xCE);
                    }

                    var_r27 = 0;
                    sp20 = 0U;
                    M2C_FIELD(temp_r29, s32 *, 0x20) = (s32) ((M2C_FIELD(temp_r19_2, u16 *, 0x7C)) | (M2C_FIELD(temp_r19_2, u16 *, 0x7A) << 0x10));

                block_163:
                    temp_r17_4 = temp_r29 + ((var_r27 * 4) & 0x3FC);
                    if (M2C_FIELD(temp_r17_4, s32 *, 0x24) & 0x40) {
                        fn_80113B44(ramp);
                    }
                    if (M2C_FIELD(temp_r17_4, s32 *, 0x24) & 8) {
                        M2C_FIELD(temp_r19_2, u16 *, 0xA6) = (u16) (M2C_FIELD(temp_r17_4, u32 *, 0x38) >> 0x10U);
                        M2C_FIELD(temp_r19_2, s16 *, 0xA8) = (s16) M2C_FIELD(temp_r17_4, u32 *, 0x38);
                        M2C_FIELD(temp_r29, u32 *, 0xE0) = M2C_FIELD(temp_r17_4, u32 *, 0x38);
                    }

                    var_r21 = M2C_FIELD(temp_r19_2, u16 *, 0x66);
                    var_r17_3 = fn_80113CAC(ramp, (u16 *) (temp_r19_2 + 0x64), (u16 *) (temp_r19_2 + 0x66));

                    M2C_FIELD(temp_r19_2, u16 *, 0x44) = 0U;
                    M2C_FIELD(temp_r19_2, u16 *, 0x46) = 0U;
                    M2C_FIELD(temp_r19_2, u16 *, 0x48) = 0U;
                    M2C_FIELD(temp_r19_2, u16 *, 0x4A) = 0U;
                    M2C_FIELD(temp_r19_2, u16 *, 0x4C) = 0U;

                    var_r22 = M2C_FIELD(temp_r29, void **, 4);
                    if (var_r27 != 0) {
                        M2C_FIELD(var_r22, s16 *, 0) = 7;
                        temp_r4_11 = (var_r27 * 2) + 0x44;
                        M2C_FIELD(var_r22, s16 *, 2) = 1;
                        var_r22 += 4;
                        M2C_FIELD(temp_r19_2, u16 *, temp_r4_11) += 1;
                    }
                    MaybeAdvanceAnimationTimer(temp_r29);
                    var_r27_2 = var_r27 + 1;

                loop_190:
                    if (var_r27_2 < 5U) {
                        if (var_r17_3 != 0) {
                            M2C_FIELD(var_r22, s16 *, 0) = 7;
                            temp_r6_7 = ((var_r27_2 * 2) & 0x1FE) + 0x44;
                            M2C_FIELD(var_r22, s16 *, 2) = 0;
                            var_r22 += 4;
                            temp_r5_5 = M2C_FIELD(temp_r19_2, u16 *, temp_r6_7);
                            M2C_FIELD(temp_r19_2, u16 *, temp_r6_7) = temp_r5_5 + 1;
                            MaybeInvokeAnimCallback(temp_r29, 0);
                            fn_8011815C(temp_r29);
                        } else {
                            temp_r30 = (var_r27_2 * 2) & 0x1FE;
                            if (M2C_FIELD(sp10arr, s16 *, temp_r30) != 0) {
                                temp_r3_18 = temp_r30 + 0x44;
                                for (var_r5_2 = 0; var_r5_2 < 9U; var_r5_2 += 1) {
                                    if ((1 << var_r5_2) & M2C_FIELD(sp10arr, s16 *, temp_r30)) {
                                        M2C_FIELD(var_r22, u16 *, 0) = M2C_FIELD(lbl_80163DF0, u16 *, var_r5_2 * 2);
                                        M2C_FIELD(var_r22, s16 *, 2) = 0;
                                        var_r22 += 4;
                                        M2C_FIELD(temp_r19_2, u16 *, temp_r3_18) += 1;
                                    }
                                }
                            }
                            temp_r17_5 = temp_r29 + (var_r27_2 * 4);
                            temp_r3_19 = M2C_FIELD(temp_r17_5, s32 *, 0x24);
                            if (temp_r3_19 & 0x20) {
                                fn_801139F4(ramp, 0xA);
                                M2C_FIELD(temp_r29, u8 *, 0xED) = 1U;
                            } else if (M2C_FIELD(temp_r29, u8 *, 0xED) == 0) {
                                if (temp_r3_19 & 0x40) {
                                    fn_80113B44(ramp);
                                }
                                if (M2C_FIELD(temp_r17_5, s32 *, 0x24) & 8) {
                                    M2C_FIELD(var_r22, s16 *, 0) = 0x53;
                                    temp_r4_12 = temp_r30 + 0x44;
                                    M2C_FIELD(var_r22, s16 *, 2) = (s16) (M2C_FIELD(temp_r17_5, u32 *, 0x38) >> 0x10U);
                                    M2C_FIELD(var_r22, s16 *, 4) = 0x54;
                                    M2C_FIELD(var_r22, s16 *, 6) = (s16) M2C_FIELD(temp_r17_5, u32 *, 0x38);
                                    var_r22 += 8;
                                    M2C_FIELD(temp_r19_2, u16 *, temp_r4_12) += 2;
                                    M2C_FIELD(temp_r29, u32 *, 0xE0) = M2C_FIELD(temp_r17_5, u32 *, 0x38);
                                }
                            }
                            temp_r20_5 = M2C_FIELD(temp_r29, s32 *, 0xB4);
                            var_r17_3 = fn_80113CAC(ramp, &spE, &spC);
                            if (var_r21 == spC) {
                                if (temp_r20_5 != 0) {
                                    temp_r4_13 = temp_r30 + 0x44;
                                    M2C_FIELD(var_r22, s16 *, 0) = 0x32;
                                    M2C_FIELD(var_r22, u16 *, 2) = spE;
                                    var_r22 += 4;
                                    M2C_FIELD(temp_r19_2, u16 *, temp_r4_13) += 1;
                                }
                            } else {
                                M2C_FIELD(var_r22, s16 *, 0) = 0x32;
                                temp_r4_14 = temp_r30 + 0x44;
                                M2C_FIELD(var_r22, u16 *, 2) = spE;
                                M2C_FIELD(var_r22, s16 *, 4) = 0x33;
                                M2C_FIELD(var_r22, u16 *, 6) = spC;
                                var_r22 += 8;
                                M2C_FIELD(temp_r19_2, u16 *, temp_r4_14) += 2;
                                var_r21 = spC;
                            }
                            MaybeAdvanceAnimationTimer(temp_r29);
                            var_r27_2 += 1;
                            goto loop_190;
                        }
                    }

                    if (var_r17_3 != 0) {
                        MaybeInvokeAnimCallback(temp_r29, 0);
                        fn_8011815C(temp_r29);
                    }

                    temp_r3_20 = M2C_FIELD(temp_r29, void **, 4);
                    DCStoreRangeNoSync(temp_r3_20, (u32) (var_r22 - (u8 *) temp_r3_20));

                    temp_r4_15 = M2C_FIELD(temp_r19_2, u16 *, 0xA6);
                    temp_r23 = M2C_FIELD(lbl_80163DB0, s16 *, M2C_FIELD(temp_r19_2, u16 *, 0xC) * 2) + var_r23 + 0x4FE;
                    if ((s32) temp_r4_15 < 2) {
                        var_r23_2 = temp_r23 + M2C_FIELD(lbl_8025BF10, s16 *, (temp_r4_15 * 6) + (M2C_FIELD(temp_r19_2, u16 *, 8) * 2));
                    } else {
                        var_r23_2 = temp_r23 + M2C_FIELD(lbl_8025BF10, u16 *, (M2C_FIELD(temp_r19_2, u16 *, 8) * 2) + 0xC);
                    }
                    var_r23 = var_r23_2 + (M2C_FIELD(temp_r19_2, u16 *, 0x44) * 4) + (M2C_FIELD(temp_r19_2, u16 *, 0x46) * 4) + (M2C_FIELD(temp_r19_2, u16 *, 0x48) * 4) + (M2C_FIELD(temp_r19_2, u16 *, 0x4A) * 4) + (M2C_FIELD(temp_r19_2, u16 *, 0x4C) * 4);

                    if (var_r23 > (__OSBusClock / 400)) {
                        if ((sp20 == 0U) && (var_r17_3 == 0)) {
                            MaybeIntegrateDspParamDeltas(temp_r16, temp_r29);
                        }
                        fn_8011815C(temp_r29);
                        MaybeInvokeAnimCallback(temp_r29, 1);

                        var_r28_2 = var_r28 - 1;
                        var_r14_5 = var_r14_4 - 4;
                    loop_206:
                        if (var_r28_2 > 0) {
                            if (M2C_FIELD(*(u8 **) var_r14_5, u8 *, 0xEC) == 2) {
                                MaybeIntegrateDspParamDeltas(temp_r16, *(u8 **) var_r14_5);
                            }
                            fn_8011815C(*(u8 **) var_r14_5);
                            MaybeInvokeAnimCallback(*(u8 **) var_r14_5, 1);
                            var_r14_5 -= 4;
                            var_r28_2 -= 1;
                            goto loop_206;
                        }

                        var_r14_6 = sp24 + 1;
                    loop_215:
                        if (var_r14_6 < lbl_8029C6EC) {
                            temp_r19_3 = lbl_8028CDC0 + (var_r14_6 * 0xBC);
                            if (M2C_FIELD(temp_r19_3, u8 *, 0x50) == 1) {
                                var_r20 = M2C_FIELD(temp_r19_3, void **, 0x48);
                            loop_213:
                                if (var_r20 != NULL) {
                                    temp_r21 = M2C_FIELD(var_r20, void **, 0xC);
                                    if (M2C_FIELD(var_r20, u8 *, 0xEC) == 2) {
                                        MaybeIntegrateDspParamDeltas(temp_r19_3, var_r20);
                                    }
                                    fn_8011815C(var_r20);
                                    MaybeInvokeAnimCallback(var_r20, 1);
                                    var_r20 = temp_r21;
                                    goto loop_213;
                                }
                            }
                            var_r14_6 += 1;
                            goto loop_215;
                        }
                    } else {
                        if (var_r18_2 == NULL) {
                            if ((lbl_8029C698 + 6) > (lbl_8029C694 - 8)) {
                                M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                                M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                                M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                                temp_r17_6 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                                if (lbl_8029C684 != NULL) {
                                    M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r17_6;
                                    DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                                } else {
                                    lbl_8029C69C = (u16) temp_r17_6;
                                }
                                lbl_8029C684 = lbl_8029C698;
                                lbl_8029C68C = (u16) temp_r17_6;
                                lbl_8029C688 = lbl_8029C690;
                                lbl_8029C698 = lbl_8029C694;
                                lbl_8029C690 = lbl_8029C694;
                                lbl_8029C694 += 0x180;
                            }
                            M2C_FIELD(lbl_8029C698, s16 *, 0) = 2;
                            sp1C = 1U;
                            M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) temp_r19_2 >> 0x10U);
                            M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) temp_r19_2;
                            lbl_8029C698 += 6;
                        } else {
                            M2C_FIELD(var_r18_2, s16 *, 0) = (s16) ((u32) temp_r19_2 >> 0x10U);
                            sp1C = 1U;
                            M2C_FIELD(var_r18_2, s16 *, 2) = (s16) (u32) temp_r19_2;
                            DCFlushRangeNoSync(var_r18_2, 0xBCU);
                        }
                        var_r18_2 = temp_r19_2;
                        goto block_226;
                    }
                } else {
                block_226:
                    var_r14_4 -= 4;
                    var_r28 -= 1;
                    goto loop_227;
                }
            }

            if (sp1C != 0U) {
                if ((lbl_8029C698 + 2) > (lbl_8029C694 - 8)) {
                    M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                    M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                    M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                    temp_r14_2 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                    if (lbl_8029C684 != NULL) {
                        M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r14_2;
                        DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                    } else {
                        lbl_8029C69C = (u16) temp_r14_2;
                    }
                    lbl_8029C684 = lbl_8029C698;
                    lbl_8029C68C = (u16) temp_r14_2;
                    lbl_8029C688 = lbl_8029C690;
                    lbl_8029C698 = lbl_8029C694;
                    lbl_8029C690 = lbl_8029C694;
                    lbl_8029C694 += 0x180;
                }
                M2C_FIELD(lbl_8029C698, s16 *, 0) = 3;
                lbl_8029C698 += 2;
            }

            if (var_r18_2 != NULL) {
                M2C_FIELD(var_r18_2, s16 *, 0) = 0;
                M2C_FIELD(var_r18_2, s16 *, 2) = 0;
                DCFlushRangeNoSync(var_r18_2, 0xBCU);
            }

            temp_r14_3 = (g_debugMarkerPhase + 1) % 3;

            if (M2C_FIELD(temp_r16, u32 *, 0xAC) != 0U) {
                if ((lbl_8029C698 + 0xA) > (lbl_8029C694 - 8)) {
                    M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                    M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                    M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                    temp_r17_7 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                    if (lbl_8029C684 != NULL) {
                        M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r17_7;
                        DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                    } else {
                        lbl_8029C69C = (u16) temp_r17_7;
                    }
                    lbl_8029C684 = lbl_8029C698;
                    lbl_8029C68C = (u16) temp_r17_7;
                    lbl_8029C688 = lbl_8029C690;
                    lbl_8029C698 = lbl_8029C694;
                    lbl_8029C690 = lbl_8029C694;
                    lbl_8029C694 += 0x180;
                }
                M2C_FIELD(lbl_8029C698, s16 *, 0) = 4;
                temp_r5_6 = ((temp_r14_3 * 4) & 0x3FC) + 0x30;
                M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerPhase * 4) + 0x30) >> 0x10U);
                M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerPhase * 4) + 0x30);
                M2C_FIELD(lbl_8029C698, u16 *, 6) = (u16) ((u32) M2C_FIELD(temp_r16, s32 *, temp_r5_6) >> 0x10U);
                M2C_FIELD(lbl_8029C698, u16 *, 8) = (u16) M2C_FIELD(temp_r16, s32 *, temp_r5_6);
                lbl_8029C698 += 0xA;
            }

            if (M2C_FIELD(temp_r16, s32 *, 0x54) == 0) {
                if (M2C_FIELD(temp_r16, u32 *, 0xB0) != 0U) {
                    if ((lbl_8029C698 + 0xA) > (lbl_8029C694 - 8)) {
                        M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                        M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                        M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                        temp_r17_8 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                        if (lbl_8029C684 != NULL) {
                            M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r17_8;
                            DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                        } else {
                            lbl_8029C69C = (u16) temp_r17_8;
                        }
                        lbl_8029C684 = lbl_8029C698;
                        lbl_8029C68C = (u16) temp_r17_8;
                        lbl_8029C688 = lbl_8029C690;
                        lbl_8029C698 = lbl_8029C694;
                        lbl_8029C690 = lbl_8029C694;
                        lbl_8029C694 += 0x180;
                    }
                    M2C_FIELD(lbl_8029C698, s16 *, 0) = 5;
                    temp_r5_7 = ((temp_r14_3 * 4) & 0x3FC) + 0x3C;
                    M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerPhase * 4) + 0x3C) >> 0x10U);
                    M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerPhase * 4) + 0x3C);
                    M2C_FIELD(lbl_8029C698, u16 *, 6) = (u16) ((u32) M2C_FIELD(temp_r16, s32 *, temp_r5_7) >> 0x10U);
                    M2C_FIELD(lbl_8029C698, u16 *, 8) = (u16) M2C_FIELD(temp_r16, s32 *, temp_r5_7);
                    lbl_8029C698 += 0xA;
                }
            } else {
                if ((lbl_8029C698 + 0xA) > (lbl_8029C694 - 8)) {
                    M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                    M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                    M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                    temp_r14_4v = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                    if (lbl_8029C684 != NULL) {
                        M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r14_4v;
                        DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                    } else {
                        lbl_8029C69C = (u16) temp_r14_4v;
                    }
                    lbl_8029C684 = lbl_8029C698;
                    lbl_8029C68C = (u16) temp_r14_4v;
                    lbl_8029C688 = lbl_8029C690;
                    lbl_8029C698 = lbl_8029C694;
                    lbl_8029C690 = lbl_8029C694;
                    lbl_8029C694 += 0x180;
                }
                M2C_FIELD(lbl_8029C698, s16 *, 0) = 0x10;
                M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerToggle * 4) + 0x3C) >> 0x10U);
                M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerToggle * 4) + 0x3C);
                M2C_FIELD(lbl_8029C698, u16 *, 6) = (u16) ((u32) M2C_FIELD(temp_r16, s32 *, ((g_debugMarkerToggle ^ 1) * 4) + 0x3C) >> 0x10U);
                M2C_FIELD(lbl_8029C698, u16 *, 8) = (u16) M2C_FIELD(temp_r16, s32 *, ((g_debugMarkerToggle ^ 1) * 4) + 0x3C);
                lbl_8029C698 += 0xA;
            }

            if ((lbl_8029C698 + 6) > (lbl_8029C694 - 8)) {
                M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                temp_r14_5v = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                if (lbl_8029C684 != NULL) {
                    M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r14_5v;
                    DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                } else {
                    lbl_8029C69C = (u16) temp_r14_5v;
                }
                lbl_8029C684 = lbl_8029C698;
                lbl_8029C68C = (u16) temp_r14_5v;
                lbl_8029C688 = lbl_8029C690;
                lbl_8029C698 = lbl_8029C694;
                lbl_8029C690 = lbl_8029C694;
                lbl_8029C694 += 0x180;
            }
            M2C_FIELD(lbl_8029C698, s16 *, 0) = 6;
            M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerToggle * 4) + 0x28) >> 0x10U);
            M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) M2C_FIELD(temp_r16, s32 *, (g_debugMarkerToggle * 4) + 0x28);
            temp_r14_6v = M2C_FIELD(temp_r16, u32 *, 0);
            lbl_8029C698 += 6;

            MaybeQuantizeDspAccumulatorStep((s32 *) temp_r14_6v, (s16 *) (temp_r14_6v + 4), (s32 *) (temp_r16 + 4));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 6), (s16 *) (temp_r14_6v + 0xA), (s32 *) (temp_r16 + 8));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 0xC), (s16 *) (temp_r14_6v + 0x10), (s32 *) (temp_r16 + 0xC));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 0x12), (s16 *) (temp_r14_6v + 0x16), (s32 *) (temp_r16 + 0x10));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 0x18), (s16 *) (temp_r14_6v + 0x1C), (s32 *) (temp_r16 + 0x14));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 0x1E), (s16 *) (temp_r14_6v + 0x22), (s32 *) (temp_r16 + 0x18));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 0x24), (s16 *) (temp_r14_6v + 0x28), (s32 *) (temp_r16 + 0x1C));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 0x2A), (s16 *) (temp_r14_6v + 0x2E), (s32 *) (temp_r16 + 0x20));
            MaybeQuantizeDspAccumulatorStep((s32 *) (temp_r14_6v + 0x30), (s16 *) (temp_r14_6v + 0x34), (s32 *) (temp_r16 + 0x24));
            DCFlushRangeNoSync((void *) temp_r14_6v, 0x36U);
        }
        sp24 += 1;
        goto loop_265;
    }

    if ((lbl_8029C698 + 6) > (lbl_8029C694 - 8)) {
        M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
        M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
        M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
        temp_r14_7 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
        if (lbl_8029C684 != NULL) {
            M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r14_7;
            DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
        } else {
            lbl_8029C69C = (u16) temp_r14_7;
        }
        lbl_8029C684 = lbl_8029C698;
        lbl_8029C68C = (u16) temp_r14_7;
        lbl_8029C688 = lbl_8029C690;
        lbl_8029C698 = lbl_8029C694;
        lbl_8029C690 = lbl_8029C694;
        lbl_8029C694 += 0x180;
    }
    var_r16 = 0;
    M2C_FIELD(lbl_8029C698, s16 *, 0) = 0x11;
    M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) (lbl_8029C6AC >> 0x10U);
    M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) lbl_8029C6AC;
    lbl_8029C698 += 6;

loop_281:
    if (var_r16 < lbl_8029C6EC) {
        temp_r15 = lbl_8028CDC0 + (var_r16 * 0xBC);
        if ((M2C_FIELD(temp_r15, u8 *, 0x50) == 1) && (M2C_FIELD(temp_r15, u8 *, 0x51) != 0)) {
            if ((lbl_8029C698 + 6) > (lbl_8029C694 - 8)) {
                M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
                M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
                M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
                temp_r17_9 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
                if (lbl_8029C684 != NULL) {
                    M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r17_9;
                    DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
                } else {
                    lbl_8029C69C = (u16) temp_r17_9;
                }
                lbl_8029C684 = lbl_8029C698;
                lbl_8029C68C = (u16) temp_r17_9;
                lbl_8029C688 = lbl_8029C690;
                lbl_8029C698 = lbl_8029C694;
                lbl_8029C690 = lbl_8029C694;
                lbl_8029C694 += 0x180;
            }
            M2C_FIELD(lbl_8029C698, s16 *, 0) = 9;
            M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) M2C_FIELD(temp_r15, s32 *, (g_debugMarkerToggle * 4) + 0x28) >> 0x10U);
            M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) M2C_FIELD(temp_r15, s32 *, (g_debugMarkerToggle * 4) + 0x28);
            lbl_8029C698 += 6;
        }
        var_r16 += 1;
        goto loop_281;
    }

    if ((lbl_8029C698 + 0xA) > (lbl_8029C694 - 8)) {
        M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xD;
        M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) ((u32) lbl_8029C694 >> 0x10U);
        M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) (u32) lbl_8029C694;
        temp_r14_8 = (u32) (((lbl_8029C698 + 8) - lbl_8029C690) + 3) & 0xFFFC;
        if (lbl_8029C684 != NULL) {
            M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r14_8;
            DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
        } else {
            lbl_8029C69C = (u16) temp_r14_8;
        }
        lbl_8029C684 = lbl_8029C698;
        lbl_8029C68C = (u16) temp_r14_8;
        lbl_8029C688 = lbl_8029C690;
        lbl_8029C698 = lbl_8029C694;
        lbl_8029C690 = lbl_8029C694;
        lbl_8029C694 += 0x180;
    }
    M2C_FIELD(lbl_8029C698, s16 *, 0) = 0xE;
    M2C_FIELD(lbl_8029C698, s16 *, 2) = (s16) (lbl_8029C6AC >> 0x10U);
    M2C_FIELD(lbl_8029C698, s16 *, 4) = (s16) lbl_8029C6AC;
    M2C_FIELD(lbl_8029C698, u16 *, 6) = (u16) (sp8 >> 0x10U);
    M2C_FIELD(lbl_8029C698, u16 *, 8) = (u16) sp8;
    temp_r4_16 = lbl_8029C698 + 0xA;
    lbl_8029C698 = temp_r4_16 + 2;
    M2C_FIELD(lbl_8029C698, u16 *, 0xA) = 0xFU;
    temp_r0_9 = (u32) ((lbl_8029C698 - lbl_8029C690) + 3) & 0xFFFC;
    if (lbl_8029C684 != NULL) {
        M2C_FIELD(lbl_8029C684, u16 *, 6) = (u16) temp_r0_9;
        DCStoreRangeNoSync(lbl_8029C688, (u32) lbl_8029C68C);
    } else {
        lbl_8029C69C = (u16) temp_r0_9;
    }
    DCStoreRangeNoSync(lbl_8029C690, (u32) (lbl_8029C698 - lbl_8029C690));
}

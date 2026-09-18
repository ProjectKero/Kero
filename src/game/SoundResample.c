#include <dolphin/types.h>
#include "game/SoundResampleEngine.h"
#include "game/InitSoundResampleEngine.h"
#include "game/InvokeAllocatorCallback.h"


/**
 * @note Address: 0x801200C4
 * @note Size: 0x200
 * @note Match: 100% (fuzzy)
 *
 * Allocates (via `InvokeAllocatorCallback`, a real allocator forwarding wrapper)
 * one 0x1680-byte block and slices it into the 3 channels' 0x780-byte
 * circular sample buffers (`chanBuf[n][0]`), each further sliced into 3
 * 0x280-byte rotating segments (`chanBuf[n][1]`/`chanBuf[n][2]` at
 * +0x280/+0x500 within the same buffer). Zeroes all 3 buffers and every
 * per-channel history slot, then seeds `activeSegment`, the shared
 * phase/index state, and the fixed-point pitch-step fields
 * (`stepRatio`/`driftCounter`/`driftPeriod`) from caller-supplied config
 * (`unk90`/`unk94`/`unk98`). Returns TRUE on successful allocation, FALSE
 * otherwise.
 */
BOOL InitSoundResampleEngine(SoundResampleEngine *engine) {
    void *base;
    s32 n;

    engine->chanBuf[0][0] = InvokeAllocatorCallback(0x1680);
    base = engine->chanBuf[0][0];

    if (base != NULL) {
        engine->chanBuf[1][0] = (u8 *) engine->chanBuf[0][0] + 0x780;
        engine->chanBuf[2][0] = (u8 *) engine->chanBuf[1][0] + 0x780;
        engine->chanBuf[0][1] = (u8 *) engine->chanBuf[0][0] + 0x280;
        engine->chanBuf[1][1] = (u8 *) engine->chanBuf[1][0] + 0x280;
        engine->chanBuf[2][1] = (u8 *) engine->chanBuf[2][0] + 0x280;
        engine->chanBuf[0][2] = (u8 *) engine->chanBuf[0][0] + 0x500;
        engine->chanBuf[1][2] = (u8 *) engine->chanBuf[1][0] + 0x500;
        engine->chanBuf[2][2] = (u8 *) engine->chanBuf[2][0] + 0x500;

        {
            u8 *p0 = (u8 *) engine->chanBuf[0][0];
            u8 *p1 = (u8 *) engine->chanBuf[1][0];
            u8 *p2 = (u8 *) engine->chanBuf[2][0];

            for (n = 0x28; n != 0; n--) {
                *(u32 *) (p0 + 0x00) = 0; *(u32 *) (p1 + 0x00) = 0; *(u32 *) (p2 + 0x00) = 0;
                *(u32 *) (p0 + 0x04) = 0; *(u32 *) (p1 + 0x04) = 0; *(u32 *) (p2 + 0x04) = 0;
                *(u32 *) (p0 + 0x08) = 0; *(u32 *) (p1 + 0x08) = 0; *(u32 *) (p2 + 0x08) = 0;
                *(u32 *) (p0 + 0x0C) = 0; *(u32 *) (p1 + 0x0C) = 0; *(u32 *) (p2 + 0x0C) = 0;
                *(u32 *) (p0 + 0x10) = 0; *(u32 *) (p1 + 0x10) = 0; *(u32 *) (p2 + 0x10) = 0;
                *(u32 *) (p0 + 0x14) = 0; *(u32 *) (p1 + 0x14) = 0; *(u32 *) (p2 + 0x14) = 0;
                *(u32 *) (p0 + 0x18) = 0; *(u32 *) (p1 + 0x18) = 0; *(u32 *) (p2 + 0x18) = 0;
                *(u32 *) (p0 + 0x1C) = 0; *(u32 *) (p1 + 0x1C) = 0; *(u32 *) (p2 + 0x1C) = 0;
                p0 += 0x20; p1 += 0x20; p2 += 0x20;
            }
        }

        engine->activeSegment = 1;
        engine->history[0][3] = 0; engine->history[0][2] = 0;
        engine->history[0][1] = 0; engine->history[0][0] = 0;
        engine->history[1][3] = 0; engine->history[1][2] = 0;
        engine->history[1][1] = 0; engine->history[1][0] = 0;
        engine->history[2][3] = 0; engine->history[2][2] = 0;
        engine->history[2][1] = 0; engine->history[2][0] = 0;

        engine->ch.sampleLimit = 0x1E0;
        engine->ch.wrapIndex = 0;
        engine->sharedSampleIndex = 0x140 - ((s32) (engine->unk90 - 5) << 5);
        engine->sharedPhase = 0;
        engine->sharedSampleIndex = (s32) (((u32) engine->sharedSampleIndex + (u32) (engine->activeSegment - 1) * 0xA0) % 480);
        engine->driftPeriod = ((engine->unk98 / 5) + 1) & ~1;
        engine->driftCounter = (s32) (engine->driftPeriod >> 1);
        engine->stepRatio = (s32) (((u32) engine->unk94 << 0x10) / (engine->driftPeriod * 5));

        return TRUE;
    }

    return FALSE;
}

/**
 * @note Address: 0x8011FA84
 * @note Size: 0x198
 * @note Match: 1% (fuzzy)
 *
 * 4-tap resample kernel for a channel whose per-frame pitch ratio is
 * <=1.0 (UpdateSoundResampleEngine only selects this variant when
 * `ch->modeSelector == 0`, i.e. `(stepRatio>>16)+1 == 0` - the stepRatio
 * only reaches that range while temporarily negated for drift
 * correction). Produces 0xA0 output samples: for each, looks up a
 * 4-float coefficient set from the 128-entry `lbl_8025E3D0` table using
 * the phase accumulator's top bits, forms the weighted sum of the
 * current 4-sample window, and stores it. `phase` overflowing on this
 * step's increment (i.e. crossing a whole source sample) advances the
 * source index (wrapping via sampleLimit/wrapIndex) and shifts the
 * 4-sample window in by one new raw sample; otherwise the same window is
 * reused at the new fractional position. Saves the final 3-sample window
 * back to `history` and the final phase/index back to the channel state
 * for the next call.
 *
 * Real logic/data-flow confirmed via ground-truth disasm (every relocation,
 * the coefficient-table index formula, and the carry-triggered
 * advance/shift condition all verified) and cross-checked end-to-end by
 * UpdateSoundResampleEngine reaching a real TRUE 100% against this function's exact
 * calling convention/struct layout - NOT yet byte-exact (147/150 instructions
 * mismatch via `elfutil.py diff --full`, retail=408 bytes vs ours=440).
 * Three real gaps remain, all still open after this pass:
 * (1) retail's prologue uses one `stmw r26, 0x28(r1)` covering 6
 * callee-saved registers (r26-r31); ours only allocates 4 (`stw
 * r30/r31`), so the frame sizes don't match even before instruction-level
 * scheduling is considered. Ground-truth disasm shows retail eagerly loads
 * ALL 8 ResampleChannelState fields up front (matching this function's own
 * 8 locals 1-for-1, so no missing field) and pre-computes all 4
 * int->float magic-bias conversions (f1-f4) before the loop, using the
 * extra registers to hold the 3 raw `hist[]` ints (r27-r29) across that
 * setup - a real register-pressure difference from front-loading the
 * conversions, not a scheduling coincidence.
 * (2) retail's "advance" and "no-advance" `if` arms each carry their OWN
 * loop-back branch test (a real `bdnz` in one arm, a separate
 * `bdz`-guarded prefetch-skip in the other) rather than sharing one loop
 * bottom - a branch-duplication shape (see kero_branch_duplication_pattern
 * memory) a single shared `for` loop doesn't reproduce.
 * (3) the int->float magic-bias double constant (0x4330000080000000)
 * resolves to this TU's own anonymous pooled label (`@29@sda21`) instead
 * of retail's real named global (`lbl_8029FD18`, .sdata2) - the same class
 * of gap as game/FloatSplitUtil.c's and game/GameBoot.c's own documented
 * ones. NOT retried here: both of those files already confirmed that
 * hand-writing the manual union bit-trick to reference the real symbol
 * regresses badly (MWCC's fp_contract fusion of the double-subtract into
 * one `fsubs` is sensitive to source shape and breaks under the manual
 * form), so this is treated as a known non-fix rather than re-attempted.
 *
 * This session tried, in order, and reverted all three (none improved the
 * 147/150 baseline): (a) reordering the 8 local declarations to match
 * retail's own field-load order (phase, sampleIndex, phaseStep,
 * sampleLimit, wrapIndex, srcSamples, outCursor, history) - regressed to
 * 149/150 mismatches; (b) rewriting the loop as `do { ... if/else, each
 * arm ending its own count--/while(count!=0) ... }` to force per-arm
 * tail-duplication (the "write the loop body twice" structural
 * experiment) - regressed to 152/155 mismatches (grew to 456 bytes, worse
 * than doing nothing); (c) a genetic-mode decomp-permuter run (`-j 18
 * --stop-on-zero --stall-timeout 480`, ~8800 saved improving candidates
 * over ~10 minutes) plateaued at score ~8705 (scorer.py's penalty scale,
 * still far from 0) and the actual best-scoring candidate's diff was
 * confirmed semantically broken on inspection (`if (phase < phase)`,
 * `for (count = 0xA0; 0xA0 != 0; count--)`, a discarded `idx` reload, a
 * mid-expression store) - not a real correctness-preserving improvement,
 * so nothing was landed. The residual is a genuine whole-loop
 * restructuring (duplicate loop bodies with independent branch-back per
 * arm) that statement-level permutation doesn't seem to reach; a future
 * pass should try either a much longer/differently-seeded permuter run or
 * a from-scratch goto-based dual-loop rewrite (two physically separate
 * loop copies with a jump between them on the branch outcome), not
 * attempted this session.
 */
void MaybeResampleChannelSingleAdvance(ResampleChannelState *ch) {
    s32 *src = ch->srcSamples;
    s32 *hist = ch->history;
    s32 *out = ch->outCursor;
    s32 idx = ch->sampleIndex;
    s32 limit = ch->sampleLimit;
    s32 wrapTo = ch->wrapIndex;
    u32 phase = ch->phase;
    u32 step = ch->phaseStep;
    s32 count;

    f32 f1 = (f32)(s32) hist[0];
    f32 f2 = (f32)(s32) hist[1];
    f32 f3 = (f32)(s32) hist[2];
    f32 f4 = (f32)(s32) src[idx];

    for (count = 0xA0; count != 0; count--) {
        u32 oldPhase = phase;
        const f32 *coef = lbl_8025E3D0[(oldPhase >> 11) & 0x7F];
        f32 sum;

        phase = oldPhase + step;

        if (phase < oldPhase) {
            idx += 1;
            if (idx == limit) {
                idx = wrapTo;
            }

            sum = f1 * coef[0];
            sum += f2 * coef[1];
            sum += f3 * coef[2];
            sum += f4 * coef[3];

            f1 = f2;
            f2 = f3;
            f3 = f4;
            *out++ = (s32) sum;
            f4 = (f32)(s32) src[idx];
        } else {
            sum = f1 * coef[0];
            sum += f2 * coef[1];
            sum += f3 * coef[2];
            sum += f4 * coef[3];
            *out++ = (s32) sum;
        }
    }

    hist[0] = (s32) f1;
    hist[1] = (s32) f2;
    hist[2] = (s32) f3;
    ch->phase = phase;
    ch->sampleIndex = idx;
}

/**
 * @note Address: 0x8011FC1C
 * @note Size: 0x1EC
 * @note Match: 19% (fuzzy)
 *
 * Sibling of MaybeResampleChannelSingleAdvance above (retail-contiguous, immediately
 * following it): the 4-tap resample kernel for a channel whose per-frame
 * pitch ratio is >=1.0 (UpdateSoundResampleEngine selects this variant whenever
 * `ch->modeSelector != 0`). Same coefficient-table lookup/weighted-sum
 * shape as MaybeResampleChannelSingleAdvance, but the source index always advances by at least
 * 1 sample per output sample (since the ratio is >=1.0), with a SECOND
 * advance+window-shift when the phase accumulator ALSO overflows this
 * step (i.e. up to 2 source samples can be consumed per output sample).
 *
 * Real logic/data-flow confirmed via ground-truth disasm (same basis as
 * MaybeResampleChannelSingleAdvance's own comment above) - NOT yet byte-exact
 * (154/159 instructions mismatch via `elfutil.py diff --full`, retail=492
 * bytes vs ours=448), same 3 open gaps (missing `stmw` register range,
 * un-reproduced branch-duplicated loop-back shape, anonymous-vs-named
 * magic-bias pool constant) as MaybeResampleChannelSingleAdvance; see its
 * comment for detail on each, including what was tried and reverted this
 * session on that sibling function (not independently re-tried here since
 * the same structural class applies - a future pass should permute this
 * function too once/if the shared loop-restructuring approach is found).
 */
void MaybeResampleChannelDoubleAdvance(ResampleChannelState *ch) {
    s32 *src = ch->srcSamples;
    s32 *hist = ch->history;
    s32 *out = ch->outCursor;
    s32 idx = ch->sampleIndex;
    s32 limit = ch->sampleLimit;
    s32 wrapTo = ch->wrapIndex;
    u32 phase = ch->phase;
    u32 step = ch->phaseStep;
    s32 count;

    f32 f1 = (f32)(s32) hist[0];
    f32 f2 = (f32)(s32) hist[1];
    f32 f3 = (f32)(s32) hist[2];
    f32 f4 = (f32)(s32) src[idx];

    for (count = 0xA0; count != 0; count--) {
        u32 oldPhase = phase;
        const f32 *coef = lbl_8025E3D0[(oldPhase >> 11) & 0x7F];
        f32 sum;

        idx += 1;
        phase = oldPhase + step;

        sum = f1 * coef[0];
        sum += f2 * coef[1];
        sum += f3 * coef[2];
        sum += f4 * coef[3];

        if (idx == limit) {
            idx = wrapTo;
        }
        f1 = f2;
        f2 = f3;
        f3 = f4;
        *out++ = (s32) sum;
        f4 = (f32)(s32) src[idx];

        if (phase < oldPhase) {
            idx += 1;
            if (idx == limit) {
                idx = wrapTo;
            }
            f1 = f2;
            f2 = f3;
            f3 = f4;
            f4 = (f32)(s32) src[idx];
        }
    }

    hist[0] = (s32) f1;
    hist[1] = (s32) f2;
    hist[2] = (s32) f3;
    ch->phase = phase;
    ch->sampleIndex = idx;
}

/**
 * @note Address: 0x8011FE08
 * @note Size: 0x2BC
 * @note Match: 100% (fuzzy)
 *
 * Per-frame update for a 3-channel SoundResampleEngine, dispatched with
 * `arg0` acting as an "op" byte (case 0 = run, case 1 = no-op/return -
 * every other value falls through the switch with no effect, matching
 * retail's own irregular switch shape). For case 0: bulk-copies 20
 * 32-byte pending-chunk records per channel (`chunks`) into whichever of
 * each channel's 3 rotating 0x280-byte buffer segments is next in line
 * (`engine->activeSegment`, advanced mod 3 first). Recomputes this
 * frame's integer/fractional phase-step split from `stepRatio`, and
 * periodically (`driftCounter` reaching 0) reloads it from
 * `driftPeriod` and flips `stepRatio`'s sign (a drift-correction
 * ping-pong). Then runs each of the 3 channels' resample kernel in turn
 * (MaybeResampleChannelSingleAdvance or MaybeResampleChannelDoubleAdvance, chosen by `ch->modeSelector`), seeding
 * `ch` from the engine's per-channel buffer/history pointers and the
 * shared phase/index state each time, and folding the last channel's
 * updated phase/index back into that shared state (mod 480) for next
 * frame.
 */
void UpdateSoundResampleEngine(u8 op, SoundResamplePendingChunks *chunks, SoundResampleEngine *engine) {
    s32 seg;
    s32 i;
    u32 chan;
    s32 driftLeft;

    switch (op) {
    case 0:
        {
            u8 localSeg;
            s32 *dstA, *dstB, *dstC;
            s32 *srcA, *srcB, *srcC;

            seg = (engine->activeSegment + 1) % 3;
            localSeg = (u8) seg;

            dstA = (s32 *) engine->chanBuf[0][localSeg];
            srcA = (s32 *) chunks->chan[0];
            dstB = (s32 *) engine->chanBuf[1][localSeg];
            srcB = (s32 *) chunks->chan[1];
            dstC = (s32 *) engine->chanBuf[2][localSeg];
            srcC = (s32 *) chunks->chan[2];

            for (i = 0; i < 0x14; i++) {
                dstA[0] = srcA[0]; dstB[0] = srcB[0]; dstC[0] = srcC[0];
                dstA[1] = srcA[1]; dstB[1] = srcB[1]; dstC[1] = srcC[1];
                dstA[2] = srcA[2]; dstB[2] = srcB[2]; dstC[2] = srcC[2];
                dstA[3] = srcA[3]; dstB[3] = srcB[3]; dstC[3] = srcC[3];
                dstA[4] = srcA[4]; dstB[4] = srcB[4]; dstC[4] = srcC[4];
                dstA[5] = srcA[5]; dstB[5] = srcB[5]; dstC[5] = srcC[5];
                dstA[6] = srcA[6]; dstB[6] = srcB[6]; dstC[6] = srcC[6];
                dstA[7] = srcA[7];
                srcA += 8;
                dstA += 8;
                dstB[7] = srcB[7];
                srcB += 8;
                dstB += 8;
                dstC[7] = srcC[7];
                srcC += 8;
                dstC += 8;
            }

            engine->ch.modeSelector = (engine->stepRatio >> 0x10) + 1;
            engine->ch.phaseStep = (u32) engine->stepRatio << 0x10;
            driftLeft = engine->driftCounter - 1;
            engine->driftCounter = driftLeft;
            if (driftLeft == 0) {
                engine->driftCounter = (s32) engine->driftPeriod;
                engine->stepRatio = -engine->stepRatio;
            }

            for (chan = 0; chan < 3; chan++) {
                engine->ch.sampleIndex = engine->sharedSampleIndex;
                engine->ch.phase = (u32) engine->sharedPhase;

                switch (chan) {
                case 0:
                    engine->ch.srcSamples = (s32 *) engine->chanBuf[0][0];
                    engine->ch.outCursor = (s32 *) chunks->chan[0];
                    engine->ch.history = engine->history[0];
                    break;
                case 1:
                    engine->ch.srcSamples = (s32 *) engine->chanBuf[1][0];
                    engine->ch.outCursor = (s32 *) chunks->chan[1];
                    engine->ch.history = engine->history[1];
                    break;
                case 2:
                    engine->ch.srcSamples = (s32 *) engine->chanBuf[2][0];
                    engine->ch.outCursor = (s32 *) chunks->chan[2];
                    engine->ch.history = engine->history[2];
                    break;
                }

                switch (engine->ch.modeSelector) {
                case 0:
                    MaybeResampleChannelSingleAdvance(&engine->ch);
                    break;
                case 1:
                    MaybeResampleChannelDoubleAdvance(&engine->ch);
                    break;
                }
            }

            engine->sharedSampleIndex = (s32) ((u32) engine->ch.sampleIndex % 480);
            engine->sharedPhase = (s32) engine->ch.phase;
            engine->activeSegment = localSeg;
        }
        /* fallthrough */
    case 1:
        return;
    }
}

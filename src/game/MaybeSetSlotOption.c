#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"
#include "game/MaybeSetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"

extern u8 lbl_8025EC80[4 * 11]; /* see game/TevStagePresets.c/MaybeApplyTevColorPreset */
extern u8 lbl_8025ECEC[4 * 11]; /* see game/TevStagePresets.c/MaybeApplyTevAlphaPreset */
/* Both real sda21 scalars (single-instruction `li rN, sym@sda21` at every
 * real use site) - declared as bare scalars rather than their real backing
 * array size so MWCC's sda21-eligibility check (based on this TU's own
 * declared type size, not the real linked object) keeps picking @sda21
 * addressing, same convention as game/SinCosPoly.c's own oversized-sdata2
 * table. Indexed by `param & 0xF` below, so at least 16 bytes each. */
extern u8 lbl_8029BF90;
extern u8 lbl_8029BF98;

/**
 * @note Address: 0x801328AC
 * @note Size: 0x76C
 * @note Match: 78.25% (fuzzy)
 *
 * A generic "configure one TEV stage's slot option" dispatcher - `code`
 * (0-0x1E, dispatched via a real compiler-emitted jump table, confirmed
 * via disasm not an if-chain) selects which sub-field(s) of the
 * `stageIndex`th TevStageRecord to update from `param`; most `code`
 * values (7-10, 12-25) are real no-ops in retail. Every implemented case
 * follows the same dirty-check shape as game/TevStageSetters.c's own
 * setters (skip the write entirely if the value's already current) and,
 * when it does write, ORs tevStageDirtyMask's own `1<<stageIndex` bit afterward -
 * confirmed via disasm this is done by THIS function uniformly per case,
 * not by game/TevStagePresets.c's two preset installers it calls (cases
 * 1/4 call those directly, passing `param` through as `presetId`).
 *
 * Cases 1/4 also stash `param` itself into `terminator`/`pad0A`
 * respectively - a real, confirmed (not guessed) secondary use of those
 * two fields as a "last installed color/alpha presetId" scratch slot,
 * independent of `terminator`'s other documented role (stage-active
 * flag, see game/DrawEngineFlush.c) and `pad0A`'s (always forced to 0 by
 * SetTevAlphaOp specifically - a different call path touching the same
 * byte for a different reason). Cases 2/3/0x1A and 5/6/0x1B later read
 * that stashed value back to remap already-installed colorIn/alphaIn
 * fields matching one specific encoded category (colorIn: masked-to-
 * 8/0/2 i.e. TEXC-TEXA/CPREV-APREV/C0-A0; alphaIn: exactly 4/0/1)
 * through a small `lbl_8029BF90`/`lbl_8029BF98`-indexed correction
 * table - retail duplicates the whole remap loop 3x (once per category)
 * rather than parameterizing it, so this does too, to keep the source
 * shape close to what -O4 actually emitted.
 *
 * The PHYSICAL case-body layout in retail's own jump table
 * (jumptable_8025ED58's 31 real entries, read directly off the DOL, not
 * guessed) is NOT numeric `code` order - it's 1,2,3,4,5,6,0x1A,0x1B,
 * 0x1C,0xB,0x1D,0x1E; case 0xB (texCoord) is physically emitted AFTER
 * 0x1C, not right after case 6. MWCC lays out a switch's case bodies in
 * SOURCE declaration order, so this is a direct readout of retail's own
 * case order (moving 0xB here cost nothing but fixed every downstream
 * case's alignment against the diff tool, worth ~7 points of fuzzy
 * match on its own). Three more real, confirmed-via-codegen type facts
 * found the same way: `param`'s real declared type is `u32`, not `s32`
 * - every `param`-involving comparison in retail uses `cmplw`/`cmplwi`
 * (unsigned), which an `s32` parameter cannot produce (would compile
 * signed `cmpw`/`cmpwi` instead). Case 0xB's guard is
 * `stage->texCoord != (param & 0xFFFF)`, not a `(u16)` cast of `param`
 * - a cast truncates then re-promotes to a signed `int` before the
 * compare (signed `cmpw`), while masking keeps the value `u32` through
 * the compare (retail's real unsigned `cmplw`). Cases 5/6/0x1B's
 * `lookup` is `s32`, not `u8` - keeping it byte-sized forced MWCC to
 * re-truncate it (`clrlwi`) before every one of the 4 unrolled compares
 * each case does; widening it removes those 4 dead re-truncations per
 * case (matches retail's real -12-byte/case delta) and lets it stay
 * live in one register across all 4 checks. Those same 3 cases' real
 * `entry[i] == N` compares also need an explicit `(s8)` cast
 * (`(s8) entry[i] == 4`, etc.) to reproduce retail's signed `cmpwi` -
 * `entry` is a genuine `u8 *` and the stored bytes are never negative,
 * so this is a pure declared-type codegen effect, not a value one.
 *
 * Together these 4 fixes raised raw_bytes_match length from 2208
 * (61.25% fuzzy) to 2148 (74.30% fuzzy) vs retail's 1900 - verified via
 * `elfutil.py rawdiff`/`diff` and `report.json`'s fuzzy_match_percent,
 * not eyeballed. Cases 1/4/0xB/0x1C-0x1E now match retail instruction-
 * for-instruction (modulo the whole function's overall size still
 * differing, which shifts every later branch-target address but not
 * the actual instructions). Cases 5/6/0x1B still carry one small
 * residual each: retail keeps `lookup` resident in r4 and the `changed`
 * flag in r6 across all 4 unrolled checks; this compiles with the two
 * swapped (r6=lookup, r4=changed) and one `cmpwi stageIndex,0` test
 * scheduled a few instructions later than retail's placement. Tried
 * swapping the `entry`/`lookup` declaration order and the
 * `changed=FALSE`/stageIndex-adjustment statement order - neither
 * helped (the statement-order swap made it measurably worse) - a pure
 * register/scheduling tie-break, unresolved.
 *
 * Remaining gap was, until 2026-09-12, entirely inside the 3 duplicated
 * colorIn-remap loops (cases 2/3/0x1A): retail keeps `stage` resident and
 * uses pure indexed loads/stores (`lbzx/stbx r3,r10` with a small integer
 * index recomputed per branch, still under a real `mtctr`/`bdnz`
 * counted-loop prologue/tail), while every C form tried here (a moving
 * field pointer, plain `((u8*)stage)[6+i]` indexing, a separate `u8 *rec`
 * local, a fresh index temp recomputed per branch) made MWCC materialize
 * a moving pointer instead (`add`/`lbzu` chains). A first decomp-permuter
 * run against this gap (2026-09-05, single-function base.c, GC/2.7,
 * `-use_lmw_stmw on -lang=c`, 13,801 iterations, -j8) found nothing real
 * - its best-scoring (12690) candidate silently deleted case 1's real
 * `if (stage->terminator != param)` guard, and other near-best candidates
 * (12700-14165) just added dead locals that reshuffled the whole
 * function's register allocation without fixing anything.
 *
 * A second, larger rerun (2026-09-12, same target/flags, `-j 20` instead
 * of the undersized `-j8`, genetic mode, ~50,000+ iterations) found a
 * REAL improvement: raw_bytes_match length 2148 -> 2072, `report.json`
 * fuzzy_match_percent 74.30316 -> 78.25053 (verified via a real
 * `ninja build/GKREB2/src/game/MaybeSetSlotOption.o` +
 * `ninja build/GKREB2/report.json` rebuild, not the permuter's own
 * score). The winning candidate wraps every `== 0` comparison that feeds
 * a `stageIndex == 0 && lookup == 0` guard or a loop's `rascMask == 0`
 * check through a real function-call boundary (`IsZero`, below) instead
 * of writing the comparison inline, plus rewrites case
 * `SLOT_OPTION_REMAP_COLOR_TEXC_TEXA`'s loop bound as `(i + 1) <= 4`
 * (arithmetically identical to `i < 4`) and combines
 * `SLOT_OPTION_RESET_OUTPUT_REGS`'s two field writes into one chained
 * assignment. All three are confirmed semantically identical to the
 * prior form (`IsZero(x)` always equals `x == 0`; the loop bound change
 * can't affect iteration count or overflow for this domain; the chained
 * assignment writes both fields to the same value in the same order) -
 * this is a register-allocation perturbation, same technique already
 * landed on `MaybeUpdateHolePreviewState` (a real function-call boundary
 * changes MWCC's register/scheduling choices even when the C source is
 * logically a no-op change), not a literal claim about retail's own
 * source text. `SLOT_OPTION_REMAP_COLOR_CPREV_APREV`'s loop (only) now
 * gets a real `mtctr`/`bdnz` counted-loop shape matching retail's own
 * loop mechanism, though its body still uses direct `lbz`/`stb` off a
 * moving pointer rather than retail's `lbzx`/`stbx` indexed addressing -
 * a partial, not full, structural win. Cases 5/6/0x1B's `lookup`/`changed`
 * r4/r6 register swap (see above) is UNCHANGED by this fix, still open.
 *
 * CAUTION for any future rerun: this same search's genetic population
 * also independently found a dangerous false-positive lineage (best
 * score down to ~9775, all descended from one candidate at 11145) that
 * scores BETTER than the real 12390 fix above by overwriting the loop
 * induction variable itself (`i = 1; rascMask <<= i;` inside the
 * `for (i = 0; i < 4; i++)` body) - this breaks the loop's real iteration
 * (i gets stuck bouncing between 1 and 2, never reaching 3, never
 * terminating normally) while still LOOKING like a scheduling nudge in
 * the diff. Confirmed via control-flow reading, not caught by score or a
 * clean compile alone - do not resurrect that lineage. The real fix
 * landed here is the 12390-scored candidate specifically, not the
 * search's actual best score.
 */

/* Register-allocation perturbation only, see this file's own history
 * above - not a claim that retail's real source calls an equivalent
 * helper function here. */
static inline BOOL IsZero(s32 val) {
    return val == 0;
}

s32 MaybeSetSlotOption(s32 stageIndex, s32 code, u32 param) {
    RenderState *rs = &g_renderState;
    TevStageRecord *stage = &rs->tevStages[stageIndex];
    u8 chanMask = 1 << stageIndex;
    BOOL changed;
    s32 i;

    switch (code) {
    case SLOT_OPTION_COLOR_PRESET:
        if (stage->terminator != param) {
            stage->terminator = param;
            stage->dirty |= 0x13;
            MaybeApplyTevColorPreset(stage, param, stageIndex);
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_REMAP_COLOR_TEXC_TEXA: {
        u8 *entry = lbl_8025EC80 + (stage->terminator & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF90)[param & 0xF];
        u8 rascMask = 0;

        changed = FALSE;
        if (IsZero(stageIndex) && IsZero(lookup)) lookup = 0xA;

        for (i = 0; (i + 1) <= 4; i++) {
            if ((entry[i] & ~1) == 8) {
                u8 newVal = entry[i] + lookup - 8;
                if ((&stage->colorInA)[i] != newVal) {
                    (&stage->colorInA)[i] = newVal;
                    changed = TRUE;
                }
            }
            if (((&stage->colorInA)[i] & ~1) == 0xA) rascMask |= 1;
            rascMask <<= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (IsZero(rascMask) && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_COLOR_CPREV_APREV: {
        u8 *entry = lbl_8025EC80 + (stage->terminator & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF90)[param & 0xF];
        u8 rascMask = 0;

        changed = FALSE;
        if (IsZero(stageIndex) && IsZero(lookup)) lookup = 0xA;

        for (i = 0; i < 4; i++) {
            if (IsZero(entry[i] & ~1)) {
                u8 newVal = entry[i] + lookup;
                if ((&stage->colorInA)[i] != newVal) {
                    (&stage->colorInA)[i] = newVal;
                    changed = TRUE;
                }
            }
            if (((&stage->colorInA)[i] & ~1) == 0xA) rascMask |= 1;
            rascMask <<= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (IsZero(rascMask) && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_ALPHA_PRESET:
        if (stage->alphaPreset != param) {
            stage->alphaPreset = param;
            stage->dirty |= 0xC;
            MaybeApplyTevAlphaPreset(stage, param, stageIndex);
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_REMAP_ALPHA_TEXA: {
        u8 *entry = lbl_8025ECEC + (stage->alphaPreset & 0x7F) * 4;
        s32 lookup = (&lbl_8029BF98)[param & 0xF];

        changed = FALSE;
        if (IsZero(stageIndex) && IsZero(lookup)) lookup = 5;

        if ((s8) entry[0] == 4 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if ((s8) entry[1] == 4 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if ((s8) entry[2] == 4 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if ((s8) entry[3] == 4 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->alphaPreset |= 0x80;
            stage->dirty |= 8;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_ALPHA_APREV: {
        u8 *entry = lbl_8025ECEC + (stage->alphaPreset & 0x7F) * 4;
        s32 lookup = (&lbl_8029BF98)[param & 0xF];

        changed = FALSE;
        if (IsZero(stageIndex) && IsZero(lookup)) lookup = 5;

        if ((s8) entry[0] == 0 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if ((s8) entry[1] == 0 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if ((s8) entry[2] == 0 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if ((s8) entry[3] == 0 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->alphaPreset |= 0x80;
            stage->dirty |= 8;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_COLOR_C0_A0: {
        u8 *entry = lbl_8025EC80 + (stage->terminator & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF90)[param & 0xF];
        u8 rascMask = 0;

        changed = FALSE;
        if (IsZero(stageIndex) && IsZero(lookup)) lookup = 0xA;

        for (i = 0; i < 4; i++) {
            if ((entry[i] & ~1) == 2) {
                u8 newVal = entry[i] + lookup - 2;
                if ((&stage->colorInA)[i] != newVal) {
                    (&stage->colorInA)[i] = newVal;
                    changed = TRUE;
                }
            }
            if (((&stage->colorInA)[i] & ~1) == 0xA) rascMask |= 1;
            rascMask <<= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (IsZero(rascMask) && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_REMAP_ALPHA_A0: {
        u8 *entry = lbl_8025ECEC + (stage->alphaPreset & 0x7F) * 4;
        s32 lookup = (&lbl_8029BF98)[param & 0xF];

        changed = FALSE;
        if (IsZero(stageIndex) && IsZero(lookup)) lookup = 5;

        if ((s8) entry[0] == 1 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if ((s8) entry[1] == 1 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if ((s8) entry[2] == 1 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if ((s8) entry[3] == 1 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->alphaPreset |= 0x80;
            stage->dirty |= 8;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    case SLOT_OPTION_RESET_OUTPUT_REGS:
        stage->alphaOutReg = (stage->colorOutReg = 2);
        stage->terminator |= 0x80;
        stage->alphaPreset |= 0x80;
        stage->dirty |= 5;
        rs->tevStageDirtyMask |= chanMask;
        break;

    case SLOT_OPTION_TEX_COORD:
        if (stage->texCoord != (param & 0xFFFF)) {
            stage->texCoord = param;
            stage->dirty |= 0x10;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_K_COLOR_SEL:
        if (stage->kColorSel != param) {
            stage->kColorSel = param;
            stage->dirty |= 0x20;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;

    case SLOT_OPTION_K_ALPHA_SEL:
        if (stage->kAlphaSel != param) {
            stage->kAlphaSel = param;
            stage->dirty |= 0x40;
            rs->tevStageDirtyMask |= chanMask;
        }
        break;
    }

    return 0;
}

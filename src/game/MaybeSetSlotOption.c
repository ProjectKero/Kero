#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"

extern u8 lbl_8029A810[0x1420];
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
 *
 * A generic "configure one TEV stage's slot option" dispatcher - `code`
 * (0-0x1E, dispatched via a real compiler-emitted jump table, confirmed
 * via disasm not an if-chain) selects which sub-field(s) of the
 * `stageIndex`th TevStageRecord to update from `param`; most `code`
 * values (7-10, 12-25) are real no-ops in retail. Every implemented case
 * follows the same dirty-check shape as game/TevStageSetters.c's own
 * setters (skip the write entirely if the value's already current) and,
 * when it does write, ORs `unk6E4`'s own `1<<stageIndex` bit afterward -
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
 * byte for a different reason). Cases 2/3/26 and 5/6/27 later read that
 * stashed value back to remap already-installed colorIn/alphaIn fields
 * matching one specific encoded category (colorIn: masked-to-8/0/2 i.e.
 * TEXC-TEXA/CPREV-APREV/C0-A0; alphaIn: exactly 4/0/1) through a small
 * `lbl_8029BF90`/`lbl_8029BF98`-indexed correction table - retail
 * duplicates the whole remap loop 3x (once per category) rather than
 * parameterizing it, so this does too, to keep the source shape close
 * to what -O4 actually emitted. First attempt via disasm (m2c can't
 * decode the missing jump table data), not yet diffed against retail.
 */
s32 MaybeSetSlotOption(s32 stageIndex, s32 code, s32 param) {
    TevStageRecord *stage = (TevStageRecord *) (lbl_8029A810 + 0x6F4) + stageIndex;
    u8 chanMask = 1 << stageIndex;
    BOOL changed;
    s32 i;

    switch (code) {
    case 1:
        if (stage->terminator != param) {
            stage->terminator = param;
            stage->dirty |= 0x13;
            MaybeApplyTevColorPreset(stage, param, stageIndex);
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;

    case 2: {
        u8 *entry = lbl_8025EC80 + (stage->terminator & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF90)[param & 0xF];
        u8 rascMask = 0;

        changed = FALSE;
        if (stageIndex == 0 && lookup == 0) lookup = 0xA;

        for (i = 0; i < 4; i++) {
            u8 *field = (u8 *) stage + 6 + i;
            if ((entry[i] & ~1) == 8) {
                u8 newVal = entry[i] + lookup - 8;
                if (*field != newVal) {
                    *field = newVal;
                    changed = TRUE;
                }
            }
            rascMask <<= 1;
            if ((*field & ~1) == 0xA) rascMask |= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (rascMask == 0 && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;
    }

    case 3: {
        u8 *entry = lbl_8025EC80 + (stage->terminator & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF90)[param & 0xF];
        u8 rascMask = 0;

        changed = FALSE;
        if (stageIndex == 0 && lookup == 0) lookup = 0xA;

        for (i = 0; i < 4; i++) {
            u8 *field = (u8 *) stage + 6 + i;
            if ((entry[i] & ~1) == 0) {
                u8 newVal = entry[i] + lookup;
                if (*field != newVal) {
                    *field = newVal;
                    changed = TRUE;
                }
            }
            rascMask <<= 1;
            if ((*field & ~1) == 0xA) rascMask |= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (rascMask == 0 && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;
    }

    case 4:
        if (stage->pad0A != param) {
            stage->pad0A = param;
            stage->dirty |= 0xC;
            MaybeApplyTevAlphaPreset(stage, param, stageIndex);
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;

    case 5: {
        u8 *entry = lbl_8025ECEC + (stage->pad0A & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF98)[param & 0xF];

        changed = FALSE;
        if (stageIndex == 0 && lookup == 0) lookup = 5;

        if (entry[0] == 4 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if (entry[1] == 4 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if (entry[2] == 4 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if (entry[3] == 4 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->pad0A |= 0x80;
            stage->dirty |= 8;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;
    }

    case 6: {
        u8 *entry = lbl_8025ECEC + (stage->pad0A & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF98)[param & 0xF];

        changed = FALSE;
        if (stageIndex == 0 && lookup == 0) lookup = 5;

        if (entry[0] == 0 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if (entry[1] == 0 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if (entry[2] == 0 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if (entry[3] == 0 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->pad0A |= 0x80;
            stage->dirty |= 8;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;
    }

    case 0xB:
        if (stage->texCoord != (u16) param) {
            stage->texCoord = param;
            stage->dirty |= 0x10;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;

    case 0x1A: {
        u8 *entry = lbl_8025EC80 + (stage->terminator & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF90)[param & 0xF];
        u8 rascMask = 0;

        changed = FALSE;
        if (stageIndex == 0 && lookup == 0) lookup = 0xA;

        for (i = 0; i < 4; i++) {
            u8 *field = (u8 *) stage + 6 + i;
            if ((entry[i] & ~1) == 2) {
                u8 newVal = entry[i] + lookup - 2;
                if (*field != newVal) {
                    *field = newVal;
                    changed = TRUE;
                }
            }
            rascMask <<= 1;
            if ((*field & ~1) == 0xA) rascMask |= 1;
        }

        if ((param & 0xF) == 4) {
            stage->channel = 5;
        } else if (rascMask == 0 && stage->channel == 4) {
            stage->channel = 0xFF;
        }

        if (changed) {
            stage->terminator |= 0x80;
            stage->dirty |= 2;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;
    }

    case 0x1B: {
        u8 *entry = lbl_8025ECEC + (stage->pad0A & 0x7F) * 4;
        u8 lookup = (&lbl_8029BF98)[param & 0xF];

        changed = FALSE;
        if (stageIndex == 0 && lookup == 0) lookup = 5;

        if (entry[0] == 1 && stage->alphaInA != lookup) { stage->alphaInA = lookup; changed = TRUE; }
        if (entry[1] == 1 && stage->alphaInB != lookup) { stage->alphaInB = lookup; changed = TRUE; }
        if (entry[2] == 1 && stage->alphaInC != lookup) { stage->alphaInC = lookup; changed = TRUE; }
        if (entry[3] == 1 && stage->alphaInD != lookup) { stage->alphaInD = lookup; changed = TRUE; }

        if (changed) {
            stage->pad0A |= 0x80;
            stage->dirty |= 8;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;
    }

    case 0x1C:
        stage->colorOutReg = 2;
        stage->alphaOutReg = 2;
        stage->terminator |= 0x80;
        stage->pad0A |= 0x80;
        stage->dirty |= 5;
        lbl_8029A810[0x6E4] |= chanMask;
        break;

    case 0x1D:
        if (stage->kColorSel != param) {
            stage->kColorSel = param;
            stage->dirty |= 0x20;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;

    case 0x1E:
        if (stage->kAlphaSel != param) {
            stage->kAlphaSel = param;
            stage->dirty |= 0x40;
            lbl_8029A810[0x6E4] |= chanMask;
        }
        break;
    }

    return 0;
}

#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"

extern u8 lbl_8025EC80[4 * 11]; /* 11 presets, 4 bytes each - see MaybeApplyTevColorPreset */
extern u8 lbl_8025ECEC[4 * 11]; /* 11 presets, 4 bytes each - see MaybeApplyTevAlphaPreset */

/**
 * @note Address: 0x80133018
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * The alpha-stage sibling of MaybeApplyTevColorPreset immediately
 * above it in retail (called from the same MaybeSetSlotOption, right
 * after the color-preset call, same `stage`/`presetId`/`stageIndex`
 * args) - writes alphaInA-D from `lbl_8025ECEC`'s own 4-byte table
 * entry, alphaOp/alphaBias/alphaScale (same presetId-driven table as
 * the color preset's own colorBias/colorScale), forces alphaClamp=1/
 * alphaOutReg=0. At `stageIndex == 0`, any table byte that's exactly 0
 * is substituted with 5 instead of copied raw - real behavior, not
 * guessed. Does not touch texCoord/texMap/channel (those are the
 * color preset's job). Same "no dirty bits, no old-value check" shape
 * as MaybeApplyTevColorPreset - confirmed via m2c + ground-truth
 * disasm; table contents (`lbl_8025ECEC`) not independently decoded.
 * Not yet independently byte-diffed against retail.
 */
void MaybeApplyTevAlphaPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex) {
    u8 *entry = lbl_8025ECEC + presetId * 4;
    s8 alphaInFlag, alphaBias, alphaScale;
    s32 val;

    if (stageIndex == 0) {
        val = entry[0];
        if (val == 0) val = 5;
        stage->alphaInA = val;

        val = entry[1];
        if (val == 0) val = 5;
        stage->alphaInB = val;

        val = entry[2];
        if (val == 0) val = 5;
        stage->alphaInC = val;

        val = entry[3];
        if (val == 0) val = 5;
        stage->alphaInD = val;
    } else {
        stage->alphaInA = entry[0];
        stage->alphaInB = entry[1];
        stage->alphaInC = entry[2];
        stage->alphaInD = entry[3];
    }

    alphaInFlag = 0;
    alphaBias = 0;
    alphaScale = 0;
    switch (presetId) {
    case 5:
        alphaScale = 1;
        break;
    case 6:
        alphaScale = 2;
        break;
    case 8:
        alphaBias = 2;
        break;
    case 9:
        alphaBias = 2;
        alphaScale = 1;
        break;
    case 10:
        alphaInFlag = 1;
        break;
    }

    stage->alphaOp = alphaInFlag;
    stage->alphaBias = alphaBias;
    stage->alphaScale = alphaScale;
    stage->alphaClamp = 1;
    stage->alphaOutReg = 0;
}

/**
 * @note Address: 0x8013312C
 * @note Size: 0x1F0
 * @note Match: 100% (fuzzy)
 *
 * A canned "TEV color-stage preset" installer, called from
 * game/sweep's still-unclaimed MaybeSetSlotOption (0x801328AC, its own
 * caller-computed `stage` pointer already includes the stage-index
 * offset - see that function's own disasm, `r31 = &g_renderState`,
 * `r3 = r31 + (stageIndex<<6) + 0x6F4`, matching
 * game/DrawEngineFlush.c's own TevStageRecord array shape exactly).
 * Unlike every SetTev* setter in game/TevStageSetters.c, writes
 * unconditionally (no old-value check) and does NOT touch `unk6E4`/
 * the record's own `dirty` field itself - confirmed via disasm that
 * MaybeSetSlotOption's caller does that uniformly after every case,
 * for every preset it installs.
 *
 * `presetId` (0-10) indexes a 4-byte `lbl_8025EC80` table entry
 * copied into colorInA-D; at `stageIndex == 0` each raw table byte is
 * remapped 0->0xA (GX_CC_RASC)/1->0xB (GX_CC_RASA) instead of copied
 * directly - real behavior, not guessed, confirmed via disasm.
 * `presetId` also drives a small colorBias/colorScale table (matching
 * SetTevColorOp's own bias/scale param shape) and forces colorClamp=1/
 * colorOutReg=0/texCoord=texMap=channel=0xFF, then sets channel=4
 * instead if any of the 4 resolved colorIn fields is GX_CC_RASC/RASA -
 * i.e. this preset also picks which rasterized color channel (if any)
 * the stage reads from. Confirmed via m2c + ground-truth disasm
 * (build/GKREB2/asm/auto_01_801328AC_text.s); table contents
 * (`lbl_8025EC80`) not independently decoded. Not yet independently
 * byte-diffed against retail.
 */
void MaybeApplyTevColorPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex) {
    u8 *entry = lbl_8025EC80 + presetId * 4;
    s8 colorInFlag, colorBias, colorScale;
    u8 val;

    if (stageIndex == 0) {
        val = entry[0];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInA = val;

        val = entry[1];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInB = val;

        val = entry[2];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInC = val;

        val = entry[3];
        switch (val) {
        case 0: val = 0xA; break;
        case 1: val = 0xB; break;
        }
        stage->colorInD = val;
    } else {
        stage->colorInA = entry[0];
        stage->colorInB = entry[1];
        stage->colorInC = entry[2];
        stage->colorInD = entry[3];
    }

    colorInFlag = 0;
    colorBias = 0;
    colorScale = 0;
    switch (presetId) {
    case 5:
        colorScale = 1;
        break;
    case 6:
        colorScale = 2;
        break;
    case 8:
        colorBias = 2;
        break;
    case 9:
        colorBias = 2;
        colorScale = 1;
        break;
    case 10:
        colorInFlag = 1;
        break;
    }

    stage->colorOp = colorInFlag;
    stage->colorBias = colorBias;
    stage->colorScale = colorScale;
    stage->colorClamp = 1;
    stage->colorOutReg = 0;
    stage->texCoord = 0xFF;
    stage->texMap = 0xFF;
    stage->channel = 0xFF;

    if ((stage->colorInA & ~1) == 0xA) {
        stage->channel = 4;
        return;
    }
    if ((stage->colorInB & ~1) == 0xA) {
        stage->channel = 4;
        return;
    }
    if ((stage->colorInC & ~1) == 0xA) {
        stage->channel = 4;
        return;
    }
    if ((stage->colorInD & ~1) == 0xA) {
        stage->channel = 4;
    }
}

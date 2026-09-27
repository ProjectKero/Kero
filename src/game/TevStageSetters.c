#include <dolphin/types.h>
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"


/**
 * @note Address: 0x801324AC
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the active TexCoordGen count (numTexGens, fed to GXSetNumTexGens by
 * MaybeFlushChannelState), dirtying RENDER_DIRTY_TEX_COORD_GEN only when the
 * value actually changes. Called from game/DrawGradientQuad.c,
 * game/thp/ThpDraw.c, and game/SetTexturedBlendState.c.
 */
void SetTexCoordGenCount(s32 count) {
    if (g_renderState.numTexGens != count) {
        g_renderState.numTexGens = (u8) count;
        g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEX_COORD_GEN;
    }
}

/**
 * @note Address: 0x801324D4
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TexCoordGenRecord's `value` field, dirtying texGenDirtyMask bit
 * `1<<slot` only when the value actually changes.
 */
void SetTexCoordGenValue(s32 slot, s32 value) {
    RenderState *rs = &g_renderState;
    TexCoordGenRecord *rec = &rs->texGens[slot];

    if (rec->value != value) {
        rec->value = (u8) value;
        rs->texGenDirtyMask |= 1 << slot;
    }
}

/**
 * @note Address: 0x80132510
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets a full TexCoordGenRecord (compCode/shapeCode/value, always
 * forcing `mode = 0xFF` - the struct's own documented "disabled"
 * sentinel), dirtying texGenDirtyMask bit `1<<slot` only when any field
 * actually changes. Called from game/thp/ThpDraw.c (twice, slots
 * 0/1) and game/SetTexturedBlendState.c.
 */
void DisableTexCoordGen(s32 slot, s32 compCode, s32 shapeCode, s32 value) {
    RenderState *rs = &g_renderState;
    TexCoordGenRecord *rec = &rs->texGens[slot];

    if (rec->compCode != compCode || rec->shapeCode != shapeCode || rec->value != value || rec->mode != 0xFF) {
        rec->compCode = (u8) compCode;
        rec->shapeCode = (u8) shapeCode;
        rec->value = (u8) value;
        rec->mode = 0xFF;
        rs->texGenDirtyMask |= 1 << slot;
    }
}

/**
 * @note Address: 0x8013257C
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevStageRecord's `rasSwap`/`texSwap` fields (matches the real
 * GXSetTevSwapMode(stage, rasSwap, texSwap) API shape exactly), dirtying
 * tevStageDirtyMask bit `1<<stage` plus the record's
 * own `dirty` bit 0x80 only when a field actually changes.
 */
void SetTevSwapMode(s32 stage, s32 rasSwap, s32 texSwap) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->rasSwap != rasSwap || rec->texSwap != texSwap) {
        rec->rasSwap = (u8) rasSwap;
        rec->texSwap = (u8) texSwap;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 0x80;
    }
}

/**
 * @note Address: 0x801325D4
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevStageRecord's `channel` field only (the same field
 * SetTevOrder's 4th argument writes), dirtying tevStageDirtyMask bit `1<<stage` plus
 * the record's own `dirty` bit 0x10 (same dirty bit as SetTevOrder) only when
 * the value actually changes. A single-field fast path, always called
 * immediately before MaybeFlushChannelState in its 3 real call sites.
 */
void SetTevOrderChannel(s32 stage, s32 channel) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->channel != channel) {
        rec->channel = (u8) channel;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 0x10;
    }
}

/**
 * @note Address: 0x8013261C
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevStageRecord's `texCoord`/`texMap`/`channel` fields
 * (matches the real GXSetTevOrder(stage, texCoord, texMap, channel) API
 * shape exactly; `0xFF` for texMap is the SDK's real GX_TEXMAP_NULL
 * sentinel, confirming the match), dirtying tevStageDirtyMask bit
 * `1<<stage` plus the record's own `dirty` bit 0x10 only when a field
 * actually changes. Called from game/DrawGradientQuad.c,
 * game/thp/ThpDraw.c (4x), and game/SetTexturedBlendState.c.
 */
void SetTevOrder(s32 stage, s32 texCoord, s32 texMap, s32 channel) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->texCoord != texCoord || rec->texMap != texMap || rec->channel != channel) {
        rec->texCoord = (u8) texCoord;
        rec->texMap = (u8) texMap;
        rec->channel = (u8) channel;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 0x10;
    }
}

/**
 * @note Address: 0x80132684
 * @note Size: 0x78
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevStageRecord's `alphaInA/B/C/D` fields (matches the real
 * GXSetTevAlphaIn(stage, a, b, c, d) API shape exactly), dirtying
 * tevStageDirtyMask bit `1<<stage` plus the record's own
 * `dirty` bit 8 only when a field actually changes.
 */
void SetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->alphaInA != a || rec->alphaInB != b || rec->alphaInC != c || rec->alphaInD != d) {
        rec->alphaInA = (u8) a;
        rec->alphaInB = (u8) b;
        rec->alphaInC = (u8) c;
        rec->alphaInD = (u8) d;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 8;
    }
}

/**
 * @note Address: 0x801326FC
 * @note Size: 0x9C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevStageRecord's `alphaOp/alphaBias/alphaScale/
 * alphaClamp/alphaOutReg` fields (matches the real
 * GXSetTevAlphaOp(stage, op, bias, scale, clamp, outReg) API shape exactly),
 * always forcing `pad0A` to 0 as part of the write (not pure padding: it's
 * read as a real "needs init" check here and explicitly cleared).
 * Dirties tevStageDirtyMask bit `1<<stage` plus the record's
 * own `dirty` bit 4.
 */
void SetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->alphaPreset != 0 || rec->alphaOp != op || rec->alphaBias != bias || rec->alphaScale != scale || rec->alphaClamp != clamp || rec->alphaOutReg != outReg) {
        rec->alphaPreset = 0;
        rec->alphaOp = (u8) op;
        rec->alphaBias = (u8) bias;
        rec->alphaScale = (u8) scale;
        rec->alphaClamp = (u8) clamp;
        rec->alphaOutReg = (u8) outReg;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 4;
    }
}

/**
 * @note Address: 0x80132798
 * @note Size: 0x78
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevStageRecord's `colorInA/B/C/D` fields (matches the real
 * GXSetTevColorIn(stage, a, b, c, d) API shape exactly), dirtying
 * tevStageDirtyMask bit `1<<stage` plus the record's own
 * `dirty` bit 2 only when a field actually changes.
 */
void SetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->colorInA != a || rec->colorInB != b || rec->colorInC != c || rec->colorInD != d) {
        rec->colorInA = (u8) a;
        rec->colorInB = (u8) b;
        rec->colorInC = (u8) c;
        rec->colorInD = (u8) d;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 2;
    }
}

/**
 * @note Address: 0x80132810
 * @note Size: 0x9C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevStageRecord's `colorOp/colorBias/colorScale/
 * colorClamp/colorOutReg` fields (matches the real
 * GXSetTevColorOp(stage, op, bias, scale, clamp, outReg) API shape exactly),
 * always forcing `terminator` to 0 as part of the write - i.e. this call is
 * what marks a TEV stage "active" in the flush loop's own terminator scan.
 * Dirties tevStageDirtyMask bit `1<<stage` plus the record's own `dirty` bit 1.
 */
void SetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    RenderState *rs = &g_renderState;
    TevStageRecord *rec = &rs->tevStages[stage];

    if (rec->terminator != 0 || rec->colorOp != op || rec->colorBias != bias || rec->colorScale != scale || rec->colorClamp != clamp || rec->colorOutReg != outReg) {
        rec->terminator = 0;
        rec->colorOp = (u8) op;
        rec->colorBias = (u8) bias;
        rec->colorScale = (u8) scale;
        rec->colorClamp = (u8) clamp;
        rec->colorOutReg = (u8) outReg;
        rs->tevStageDirtyMask |= 1 << stage;
        rec->dirty |= 1;
    }
}

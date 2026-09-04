#include <dolphin/types.h>
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x801324AC
 * @note Size: 0x28
 *
 * Sets the active TexCoordGen count (`lbl_8029A810+0x6E7`, the same
 * field game/DrawEngineFlush.c's own MaybeFlushChannelState comment
 * already documents as feeding `GXSetNumTexGens`), dirtying
 * pendingRenderFlags bit 0x100000 (the GXSetTexCoordGen2 loop +
 * GXSetNumTexGens flush trigger) only when the value actually
 * changes. TRUE 100%, confirmed via raw_bytes_match. Called from
 * game/DrawGradientQuad.c, game/TevSlotPresets.c, and
 * game/SetTexturedBlendState.c (all callers confirmed unregressed).
 */
void SetTexCoordGenCount(s32 count) {
    if (*(u8 *) (lbl_8029A810 + 0x6E7) != count) {
        *(u8 *) (lbl_8029A810 + 0x6E7) = (u8) count;
        ((RenderState *) lbl_8029A810)->pendingRenderFlags |= 0x100000;
    }
}

/**
 * @note Address: 0x801324D4
 * @note Size: 0x3C
 *
 * Sets one TexCoordGenRecord's `value` field (`lbl_8029A810+0xB14`,
 * stride 4 - see game/DrawEngineFlush.c's own TexCoordGenRecord),
 * dirtying `unk6E9` bit `1<<slot` only when the value actually
 * changes. TRUE 100%, confirmed via raw_bytes_match.
 */
void SetTexCoordGenValue(s32 slot, s32 value) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + slot * 4 + 0xB14;

    if (rec[2] != value) {
        rec[2] = (u8) value;
        base[0x6E9] |= 1 << slot;
    }
}

/**
 * @note Address: 0x80132510
 * @note Size: 0x6C
 *
 * Sets a full TexCoordGenRecord (compCode/shapeCode/value, always
 * forcing `mode = 0xFF` - the struct's own documented "disabled"
 * sentinel), dirtying `unk6E9` bit `1<<slot` only when any field
 * actually changes. TRUE 100%, confirmed via raw_bytes_match. Called
 * from game/TevSlotPresets.c (twice, slots 0/1) and
 * game/SetTexturedBlendState.c (both confirmed unregressed).
 */
void DisableTexCoordGen(s32 slot, s32 compCode, s32 shapeCode, s32 value) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + slot * 4 + 0xB14;

    if (rec[0] != compCode || rec[1] != shapeCode || rec[2] != value || rec[3] != 0xFF) {
        rec[0] = (u8) compCode;
        rec[1] = (u8) shapeCode;
        rec[2] = (u8) value;
        rec[3] = 0xFF;
        base[0x6E9] |= 1 << slot;
    }
}

/**
 * @note Address: 0x8013257C
 * @note Size: 0x58
 *
 * Sets one TevStageRecord's `rasSwap`/`texSwap` fields (+0x1C/+0x1D -
 * matches the real GXSetTevSwapMode(stage, rasSwap, texSwap) API
 * shape exactly), dirtying `unk6E4` bit `1<<stage` plus the record's
 * own `dirty` bit 0x80 only when a field actually changes. TRUE
 * 100%, confirmed via raw_bytes_match.
 */
void SetTevSwapMode(s32 stage, s32 rasSwap, s32 texSwap) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + (stage << 6) + 0x6F4;

    if (rec[0x1C] != rasSwap || rec[0x1D] != texSwap) {
        rec[0x1C] = (u8) rasSwap;
        rec[0x1D] = (u8) texSwap;
        base[0x6E4] |= 1 << stage;
        rec[0x14] |= 0x80;
    }
}

/**
 * @note Address: 0x801325D4
 * @note Size: 0x48
 *
 * Sets one TevStageRecord's `channel` field only (+0x17 - the same
 * field SetTevOrder's 4th argument writes), dirtying `unk6E4`
 * bit `1<<stage` plus the record's own `dirty` bit 0x10 (same dirty
 * bit as SetTevOrder) only when the value actually changes. A
 * single-field fast path, always called immediately before
 * MaybeFlushChannelState in its 3 real call sites. TRUE 100%,
 * confirmed via raw_bytes_match.
 */
void SetTevOrderChannel(s32 stage, s32 channel) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + (stage << 6) + 0x6F4;

    if (rec[0x17] != channel) {
        rec[0x17] = (u8) channel;
        base[0x6E4] |= 1 << stage;
        rec[0x14] |= 0x10;
    }
}

/**
 * @note Address: 0x8013261C
 * @note Size: 0x68
 *
 * Sets one TevStageRecord's `texCoord`/`texMap`/`channel` fields
 * (+0x15/+0x16/+0x17 - matches the real GXSetTevOrder(stage, texCoord,
 * texMap, channel) API shape exactly; `0xFF` for texMap is the SDK's
 * real GX_TEXMAP_NULL sentinel, confirming the match), dirtying
 * `unk6E4` bit `1<<stage` plus the record's own `dirty` bit 0x10 only
 * when a field actually changes. TRUE 100%, confirmed via
 * raw_bytes_match. Called from game/DrawGradientQuad.c,
 * game/TevSlotPresets.c (4x), and game/SetTexturedBlendState.c (all
 * confirmed unregressed).
 */
void SetTevOrder(s32 stage, s32 texCoord, s32 texMap, s32 channel) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + (stage << 6) + 0x6F4;

    if (rec[0x15] != texCoord || rec[0x16] != texMap || rec[0x17] != channel) {
        rec[0x15] = (u8) texCoord;
        rec[0x16] = (u8) texMap;
        rec[0x17] = (u8) channel;
        base[0x6E4] |= 1 << stage;
        rec[0x14] |= 0x10;
    }
}

/**
 * @note Address: 0x80132684
 * @note Size: 0x78
 *
 * Sets one TevStageRecord's `alphaInA/B/C/D` fields (+0x10-0x13 -
 * matches the real GXSetTevAlphaIn(stage, a, b, c, d) API shape
 * exactly), dirtying `unk6E4` bit `1<<stage` plus the record's own
 * `dirty` bit 8 only when a field actually changes. TRUE 100%,
 * confirmed via raw_bytes_match.
 */
void SetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + (stage << 6) + 0x6F4;

    if (rec[0x10] != a || rec[0x11] != b || rec[0x12] != c || rec[0x13] != d) {
        rec[0x10] = (u8) a;
        rec[0x11] = (u8) b;
        rec[0x12] = (u8) c;
        rec[0x13] = (u8) d;
        base[0x6E4] |= 1 << stage;
        rec[0x14] |= 8;
    }
}

/**
 * @note Address: 0x801326FC
 * @note Size: 0x9C
 *
 * Sets one TevStageRecord's `alphaOp/alphaBias/alphaScale/
 * alphaClamp/alphaOutReg` fields (+0xB-0xF - matches the real
 * GXSetTevAlphaOp(stage, op, bias, scale, clamp, outReg) API shape
 * exactly), always forcing +0xA to 0 as part of the write (the
 * struct's `pad0A` field is NOT pure padding after all - it's read
 * as a real "needs init" check here and explicitly cleared, a
 * correction to game/DrawEngineFlush.c's own TevStageRecord comment).
 * Dirties `unk6E4` bit `1<<stage` plus the record's own `dirty` bit 4.
 * TRUE 100%, confirmed via raw_bytes_match.
 */
void SetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + (stage << 6) + 0x6F4;

    if (rec[0xA] != 0 || rec[0xB] != op || rec[0xC] != bias || rec[0xD] != scale || rec[0xE] != clamp || rec[0xF] != outReg) {
        rec[0xA] = 0;
        rec[0xB] = (u8) op;
        rec[0xC] = (u8) bias;
        rec[0xD] = (u8) scale;
        rec[0xE] = (u8) clamp;
        rec[0xF] = (u8) outReg;
        base[0x6E4] |= 1 << stage;
        rec[0x14] |= 4;
    }
}

/**
 * @note Address: 0x80132798
 * @note Size: 0x78
 *
 * Sets one TevStageRecord's `colorInA/B/C/D` fields (+0x6-0x9 -
 * matches the real GXSetTevColorIn(stage, a, b, c, d) API shape
 * exactly), dirtying `unk6E4` bit `1<<stage` plus the record's own
 * `dirty` bit 2 only when a field actually changes. TRUE 100%,
 * confirmed via raw_bytes_match.
 */
void SetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + (stage << 6) + 0x6F4;

    if (rec[6] != a || rec[7] != b || rec[8] != c || rec[9] != d) {
        rec[6] = (u8) a;
        rec[7] = (u8) b;
        rec[8] = (u8) c;
        rec[9] = (u8) d;
        base[0x6E4] |= 1 << stage;
        rec[0x14] |= 2;
    }
}

/**
 * @note Address: 0x80132810
 * @note Size: 0x9C
 *
 * Sets one TevStageRecord's `colorOp/colorBias/colorScale/
 * colorClamp/colorOutReg` fields (+0x1-0x5 - matches the real
 * GXSetTevColorOp(stage, op, bias, scale, clamp, outReg) API shape
 * exactly), always forcing +0x0 (`terminator`) to 0 as part of the
 * write - i.e. this call is what marks a TEV stage "active" in the
 * flush loop's own terminator scan. Dirties `unk6E4` bit `1<<stage`
 * plus the record's own `dirty` bit 1. TRUE 100%, confirmed via
 * raw_bytes_match.
 */
void SetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg) {
    u8 *base = lbl_8029A810;
    u8 *rec = base + (stage << 6) + 0x6F4;

    if (rec[0] != 0 || rec[1] != op || rec[2] != bias || rec[3] != scale || rec[4] != clamp || rec[5] != outReg) {
        rec[0] = 0;
        rec[1] = (u8) op;
        rec[2] = (u8) bias;
        rec[3] = (u8) scale;
        rec[4] = (u8) clamp;
        rec[5] = (u8) outReg;
        base[0x6E4] |= 1 << stage;
        rec[0x14] |= 1;
    }
}

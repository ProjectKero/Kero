#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <string.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/DrawEngineFlush.h"
#include "game/GetTexCacheEntryPtr.h"
#include "game/RenderPipelineState.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawItemListSetup.h"
#include "game/MtxRowConcat.h"
#include "game/MtxTranspose44.h"

/* MaybeFlushChannelState (the real "apply everything SetRenderOption
 * queued up" pass, called right before real GX draw calls throughout the
 * message/UI rendering path - see its own top comment) plus its setters:
 * MaybeResetTevStage/MaybeSetTevStageParam (vtxDescs), fn_801305D8/
 * fn_80130614 (texObjHandles) and fn_8013069C (drawItemList). */

/* Fog-off defaults, confirmed via MaybeFlushChannelState's own real
 * GXSetFog fallback call. */
extern const f32 lbl_8029FDC0;
extern const f32 lbl_8029FDC4;
extern const f32 lbl_8029FDC8;
extern const f32 lbl_8029FDCC;

/**
 * @note Address: 0x8012F710
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Copies a Vec into RenderState.unk1410 (the point DrawItemListSetup's
 * reflection texgen transforms by chanMtx[2]). No landed caller yet.
 */
void fn_8012F710(Vec *src) {
    g_renderState.unk1410 = *src;
}

/**
 * @note Address: 0x8013048C
 * @note Match: 100% (fuzzy)
 *
 * Clears one vertex-descriptor slot record (the table
 * MaybeSetTevStageParam writes into, consumed by MaybeFlushChannelState's
 * own vtx-desc flush loop) and marks the slot dirty so that flush
 * re-runs GXClearVtxDesc for it.
 */
void MaybeResetTevStage(s32 slot) {
    VtxDescRecord *record = &g_renderState.vtxDescs[slot];

    record->enableMask = 0;
    record->dirtyMask = 0xFFF;
    memset(record->attrs, 0, sizeof(record->attrs));
    g_renderState.vtxDescDirtyMask |= (1 << slot);
}

/**
 * @note Address: 0x80130504
 * @note Match: 94.06% (fuzzy)
 *
 * Sets one vertex attribute's real GXSetVtxDesc/GXSetVtxAttrFmt
 * parameters for the given slot (real attr id range 9-20, i.e.
 * GX_VA_PTNMTXIDX..GX_VA_NBT - the 12-entry attr sub-table
 * MaybeResetTevStage's memset clears) - deduped like every
 * SetRenderOption case, only marks the slot dirty (bit `slot` of
 * vtxDescDirtyMask) if any of the 4 values actually changed. Remaining
 * gap is register allocation in the dirtyMask/enableMask half.
 */
void MaybeSetTevStageParam(s32 slot, s32 attr, u8 type, u8 compCnt, u8 compType, u8 frac) {
    VtxAttrRecord *attrRecord = &g_renderState.vtxDescs[slot].attrs[attr - 9];

    if (attrRecord->type != type || attrRecord->compCnt != compCnt || attrRecord->compType != compType || attrRecord->frac != frac) {
        s32 bit = 1 << (attr - 9);

        g_renderState.vtxDescs[slot].dirtyMask |= bit;
        if (type == 0) {
            g_renderState.vtxDescs[slot].enableMask &= ~bit;
        } else {
            g_renderState.vtxDescs[slot].enableMask |= bit;
        }
        attrRecord->type = type;
        attrRecord->compCnt = compCnt;
        attrRecord->compType = compType;
        attrRecord->frac = frac;
        g_renderState.vtxDescDirtyMask |= (1 << slot);
    }
}

/**
 * @note Address: 0x801305D8
 * @note Match: 100% (fuzzy)
 *
 * Sets texObjHandles[slot] directly (the table MaybeFlushChannelState's
 * own GXLoadTexObj loop reads), marking it dirty (texObjDirtyMask bit
 * `slot`) only if it actually changed.
 */
u32 fn_801305D8(s32 slot, u32 handle) {
    if (g_renderState.texObjHandles[slot] != handle) {
        u32 *handles = g_renderState.texObjHandles;

        handles[slot] = handle;
        g_renderState.texObjDirtyMask |= 1 << slot;
    }
    return handle;
}

/**
 * @note Address: 0x80130614
 * @note Match: 100% (fuzzy)
 *
 * Same texture-object-handle table as fn_801305D8, but resolves the
 * handle indirectly via GetTexCacheEntryPtr when `texCacheIndex >= 0`,
 * or clears the slot to 0 otherwise. Declared as returning `u16` but
 * never actually returns a value - callers should ignore the result.
 */
u16 fn_80130614(s32 slot, s32 texCacheIndex) {
    RenderState *rs = &g_renderState;

    if (texCacheIndex >= 0) {
        u32 handle = (u32) GetTexCacheEntryPtr(g_renderState.texCacheBase, texCacheIndex);

        if (rs->texObjHandles[slot] != handle) {
            rs->texObjHandles[slot] = handle;
            rs->texObjDirtyMask |= (1 << slot);
        }
    } else {
        g_renderState.texObjHandles[slot] = 0;
    }
}

/**
 * @note Address: 0x8012F734
 * @note Size: 0xD58 (real ~975-instruction function)
 * @note Match: 88.00% (fuzzy)
 *
 * The real "apply every pending GX state change" pass - called right
 * before actual draw calls throughout the message/UI rendering path.
 * Walks every dirty mask SetRenderOption/SetChannelParams/
 * MaybeSetTevStageParam/MaybeResetTevStage queue up and issues the
 * matching real GX call, clearing each dirty bit as it's consumed:
 *
 *  - dirtyChannelMask: bits 1-2 -> position/normal matrix reload (with a
 *    mirror-reflection variant gated by mirrorReflection); bit 4 ->
 *    GXSetProjection (the SAME bit RenderOptionCode 0x2F/DEPTH_BIAS ORs
 *    in - depth bias is implemented as part of the projection setup);
 *    bits 0x40-0x2000 -> GXLoadTexMtxImm over texMtx[] (GX_TEXMTX0-9);
 *    bit 0x10000 -> GXLoadTexMtxImm over dttMtx[] (GX_DTTMTX0-19) driven
 *    by its own dttMtxDirtyMask; bit 0x20 -> viewport (jittered when
 *    renderMode.field_rendering is set).
 *  - indMtxDirtyMask -> GXSetIndTexMtx over indMtx[].
 *  - lightMaskDirty -> GXLoadLightObjImm loop: appliedLightMask =
 *    lightingEnabled ? (lightEnableMask & lightRequestMask) : 0, only
 *    re-flushed if that differs from the previous appliedLightMask.
 *  - pendingRenderFlags (RENDER_DIRTY_* bits); its bits 0x10-0x80 (one
 *    per channel) drive GXSetChanCtrl/AmbColor/MatColor from
 *    channelCtrl[] once the TEV stages are flushed.
 *  - texGenDirtyMask -> per-texgen GXSetTexCoordGen2 partial update.
 *  - indStageMask vs appliedIndStageMask -> GXSetNumIndStages(popcount).
 *  - texObjDirtyMask -> GXLoadTexObj over texObjHandles[].
 *  - tevStageDirtyMask -> the tevStages[] table, each with its own dirty
 *    sub-bits driving GXSetTevColorOp/ColorIn/AlphaOp/AlphaIn/Order/
 *    KColorSel/KAlphaSel/SwapMode plus up to 4 GXSetTevIndirect calls;
 *    GXSetNumTevStages only when numTevStages changes.
 *  - vtxDescDirtyMask -> the vtxDescs[] table.
 *
 * Takes no arguments, confirmed via every real call site.
 */
void MaybeFlushChannelState(void) {
    RenderState *rs = &g_renderState;
    s32 dirty;
    s32 flags;
    u32 chanFlags;
    s32 i;

    dirty = rs->dirtyChannelMask;
    if (dirty != 0) {
        if (dirty & 3) {
            Mtx44 viewMtx; /* fn_801401E0 writes a full 4x4 (0x40 bytes) - Mtx (0x30) overflowed the stack here before this fix */

            fn_801402A8(rs->chanMtx[2], rs->chanMtx[0], rs->chanMtx[1]);
            fn_801401E0(viewMtx, rs->chanMtx[2]);
            viewMtx[2][0] = -viewMtx[2][0];
            viewMtx[2][1] = -viewMtx[2][1];
            viewMtx[2][2] = -viewMtx[2][2];
            viewMtx[2][3] = -viewMtx[2][3];
            GXLoadPosMtxImm(viewMtx, 0);
            if (rs->mirrorReflection != 0) {
                /* viewMtxPad is a real separate stack local (set to the
                 * fog-default constant lbl_8029FDC0) - fn_8014257C fully
                 * overwrites all 0x40 bytes of viewMtx itself (it writes
                 * a complete Mtx44), discarding the transpose+mirror
                 * result computed just above and replacing it with the
                 * real inverse of chanMtx[2]. viewMtxPad's own consumer
                 * is unconfirmed - not read anywhere in this function. */
                f32 viewMtxPad[4];

                fn_8014257C(viewMtx, rs->chanMtx[2]);
                viewMtx[2][0] = -viewMtx[2][0];
                viewMtx[2][1] = -viewMtx[2][1];
                viewMtx[2][2] = -viewMtx[2][2];
                viewMtx[2][3] = -viewMtx[2][3];
                viewMtxPad[0] = lbl_8029FDC0;
                viewMtxPad[1] = lbl_8029FDC0;
                viewMtxPad[2] = lbl_8029FDC0;
                viewMtxPad[3] = lbl_8029FDC0;
            }
            GXLoadNrmMtxImm(viewMtx, 0);
            GXSetCurrentMtx(0);
            dirty &= ~3;
        }
        if (dirty & 4) {
            if (lbl_8029FDC4 == rs->chanMtx[3][3][2]) {
                GXSetProjection(rs->chanMtx[3], 0);
            } else {
                GXSetProjection(rs->chanMtx[3], 1);
            }
            dirty &= ~4;
        }
        flags = dirty & 0x7FC0;
        if (flags != 0) {
            s32 mtxId = 0x1E; /* GX_TEXMTX0 */

            dirty ^= flags;
            for (i = 0; i < 0xA && flags != 0; i++) {
                u32 bit = 1 << (i + 6);

                if (flags & bit) {
                    Mtx44 loopMtx; /* fn_801401E0 writes a full 4x4 (0x40 bytes) - Mtx (0x30) overflowed the stack here before this fix */

                    fn_801401E0(loopMtx, rs->texMtx[i]);
                    GXLoadTexMtxImm(loopMtx, mtxId, 0);
                    flags &= ~bit;
                }
                mtxId += 3;
            }
        }
        if (dirty & 0x10000) {
            u32 dttFlags = rs->dttMtxDirtyMask;
            s32 mtxId = 0x40; /* GX_DTTMTX0 */

            dirty &= ~0x10000;
            rs->dttMtxDirtyMask = 0;
            for (i = 0; i < 0x14 && dttFlags != 0; i++) {
                if (dttFlags & 1) {
                    Mtx44 loopMtx; /* fn_801401E0 writes a full 4x4 (0x40 bytes) - Mtx (0x30) overflowed the stack here before this fix */

                    fn_801401E0(loopMtx, rs->dttMtx[i]);
                    GXLoadTexMtxImm(loopMtx, mtxId, 0);
                }
                dttFlags >>= 1U;
                mtxId += 3;
            }
        }
        if (dirty & 0x20) {
            /* GXSetViewportJitter vertically offsets the projection per
             * VIGetNextField()'s odd/even field for interlaced output. */
            if (rs->renderMode.field_rendering != 0) {
                u32 field = VIGetNextField();
                GXSetViewportJitter(rs->viewportX, rs->viewportY, rs->viewportWidth, rs->viewportHeight, rs->viewportNear, rs->viewportFar, field);
            } else {
                GXSetViewport(rs->viewportX, rs->viewportY, rs->viewportWidth, rs->viewportHeight, rs->viewportNear, rs->viewportFar);
            }
        }
        rs->dirtyChannelMask = 0;
    }

    {
        u16 indMtxFlags = rs->indMtxDirtyMask;

        if (indMtxFlags != 0) {
            IndTexMtxRecord *indMtx = rs->indMtx;
            s32 mtxIdx = 1;

            while (indMtxFlags != 0) {
                if (indMtxFlags & 1) {
                    GXSetIndTexMtx(mtxIdx, indMtx->mtx, indMtx->scaleExp);
                }
                if (mtxIdx & 3) {
                    indMtx += 1;
                }
                indMtxFlags = (u16) (indMtxFlags >> 1U);
                mtxIdx += 1;
            }
            rs->indMtxDirtyMask = 0;
        }
    }

    if (rs->lightMaskDirty != 0) {
        u8 appliedMask;

        if (rs->lightingEnabled != 0) {
            appliedMask = rs->lightEnableMask & rs->lightRequestMask;
        } else {
            appliedMask = 0;
        }
        if (appliedMask != rs->appliedLightMask) {
            rs->appliedLightMask = appliedMask;
            if (appliedMask != 0) {
                u32 bit = 1;

                for (i = 0; i < 8 && appliedMask != 0; i++) {
                    if (appliedMask & bit) {
                        GXLoadLightObjImm(&rs->lights[i].obj, (GXLightID) bit);
                        appliedMask &= ~bit;
                    }
                    bit *= 2;
                }
            }
        }
        rs->lightMaskDirty = 0;
    }

    flags = rs->pendingRenderFlags;
    chanFlags = flags & 0xF0;
    if (flags & 0xFFFFFF0F) {
        if (flags & RENDER_DIRTY_Z_MODE) {
            if (rs->zCompareEnable == 0) {
                GXSetZMode(GX_FALSE, GX_ALWAYS, rs->zUpdateEnable);
            } else {
                GXSetZMode(GX_TRUE, rs->zCompareFunc, rs->zUpdateEnable);
            }
        }
        if (flags & RENDER_DIRTY_CULL_MODE) {
            GXSetCullMode(rs->cullModeValue);
        }
        if (flags & RENDER_DIRTY_CLIP_MODE) {
            GXSetClipMode(rs->clipModeValue);
        }
        if (flags & RENDER_DIRTY_ALPHA_COMPARE) {
            if (rs->alphaCompareEnable != 0) {
                GXSetAlphaCompare(rs->alphaCompareComp0, rs->alphaCompareRef0, rs->alphaCompareOp, rs->alphaCompareComp1, rs->alphaCompareRef1);
            } else {
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
            }
        }
        if (flags & RENDER_DIRTY_BLEND_MODE) {
            if (rs->blendEnable == 0) {
                GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
            } else {
                GXSetBlendMode(rs->blendType, rs->blendSrcFactor & 7, rs->blendDstFactor & 7, rs->blendLogicOp);
            }
        }
        if (flags & RENDER_DIRTY_Z_COMP_LOC) {
            GXSetZCompLoc(rs->zCompLoc);
        }
        if (flags & RENDER_DIRTY_FOG) {
            if (rs->fogEnable != 0) {
                GXSetFog(rs->fogType, rs->fogStartZ, rs->fogEndZ, rs->fogNearZ, rs->fogFarZ, *(GXColor *) &rs->fogColor);
            } else {
                GXSetFog(GX_FOG_NONE, lbl_8029FDC0, lbl_8029FDC8, lbl_8029FDCC, lbl_8029FDC8, *(GXColor *) &rs->fogColor);
            }
        }
        if (flags & 0x1E00) {
            if (flags & RENDER_DIRTY_TEV_COLOR0) {
                GXSetTevColor(GX_TEVREG0, *(GXColor *) &rs->tevColorCache[0]);
            }
            if (flags & (RENDER_DIRTY_TEV_COLOR0 << 1)) {
                GXSetTevColor(GX_TEVREG1, *(GXColor *) &rs->tevColorCache[1]);
            }
            if (flags & (RENDER_DIRTY_TEV_COLOR0 << 2)) {
                GXSetTevColor(GX_TEVREG2, *(GXColor *) &rs->tevColorCache[2]);
            }
            if (flags & (RENDER_DIRTY_TEV_COLOR0 << 3)) {
                GXSetTevColor(GX_TEVPREV, *(GXColor *) &rs->tevColorCache[3]);
            }
        }
        if (flags & 0x1E000) {
            if (flags & RENDER_DIRTY_TEV_KCOLOR0) {
                GXSetTevKColor(GX_KCOLOR0, *(GXColor *) &rs->tevKColorCache[0]);
            }
            if (flags & (RENDER_DIRTY_TEV_KCOLOR0 << 1)) {
                GXSetTevKColor(GX_KCOLOR1, *(GXColor *) &rs->tevKColorCache[1]);
            }
            if (flags & (RENDER_DIRTY_TEV_KCOLOR0 << 2)) {
                GXSetTevKColor(GX_KCOLOR2, *(GXColor *) &rs->tevKColorCache[2]);
            }
            if (flags & (RENDER_DIRTY_TEV_KCOLOR0 << 3)) {
                GXSetTevKColor(GX_KCOLOR3, *(GXColor *) &rs->tevKColorCache[3]);
            }
        }
        if (flags & RENDER_DIRTY_SCISSOR_OFFSET) {
            GXSetScissorBoxOffset(rs->scissorOffsetX, rs->scissorOffsetY);
        }
        if (flags & RENDER_DIRTY_TEX_COORD_GEN) {
            TexCoordGenRecord *p = rs->texGens;
            s32 count = rs->numTexGens;

            for (i = 0; i < count; i++) {
                if (p->mode == 0xFF) {
                    GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, GX_FALSE, 0x7D);
                } else {
                    GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, (p->mode >> 7U) & 1, p->mode & 0x7F);
                }
                p += 1;
            }
            rs->texGenDirtyMask = 0;
            GXSetNumTexGens((u8) count);
        }
        if (flags & RENDER_DIRTY_Z_TEXTURE) {
            GXSetZTexture(rs->zTexFmt, rs->zTexOp, rs->zTexBias);
        }
        flags = rs->pendingRenderFlags & 0x3C000000;
        if (flags != 0) {
            TevSwapModeRecord *p = rs->tevSwapTables;

            for (i = 0; i < 4 && flags != 0; i++) {
                u32 bit = RENDER_DIRTY_TEV_SWAP0 << i;

                if (flags & bit) {
                    GXSetTevSwapModeTable(i, p->red, p->green, p->blue, p->alpha);
                    flags &= ~bit;
                }
                p += 1;
            }
        }
        flags = (rs->pendingRenderFlags & 0x03C00000) >> 0x16;
        if (flags != 0) {
            IndTexOrderRecord *p = rs->indTexOrder;

            for (i = 0; i < 4 && flags != 0; i++) {
                if (flags & 1) {
                    GXSetIndTexOrder(i, p->texCoord, p->texMap);
                    GXSetIndTexCoordScale(i, p->sScale, p->tScale);
                }
                flags >>= 1U;
                p += 1;
            }
        }
        rs->pendingRenderFlags = 0;
    }

    /* TexCoordGen partial-update path - separate from the
     * RENDER_DIRTY_TEX_COORD_GEN full reload above, driven by its own
     * persistent texGenDirtyMask rather than a one-shot dirty bit. */
    {
        u8 texGenMask = rs->texGenDirtyMask;

        if (texGenMask != 0) {
            TexCoordGenRecord *p = rs->texGens;
            s32 count = rs->numTexGens;

            for (i = 0; i < count && texGenMask != 0; i++) {
                u32 bit = 1 << i;

                if (texGenMask & bit) {
                    if (p->mode == 0xFF) {
                        GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, GX_FALSE, 0x7D);
                    } else {
                        GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, (p->mode >> 7U) & 1, p->mode & 0x7F);
                    }
                    texGenMask &= ~bit;
                }
                p += 1;
            }
            rs->texGenDirtyMask = texGenMask;
        }
    }

    {
        u8 indStageMask = rs->indStageMask;

        if (indStageMask != rs->appliedIndStageMask) {
            u8 count = 0;

            rs->appliedIndStageMask = indStageMask;
            while (indStageMask != 0) {
                if (indStageMask & 1) {
                    count += 1;
                }
                indStageMask = (u8) (indStageMask >> 1U);
            }
            rs->numIndStages = count;
            GXSetNumIndStages(count);
        }
    }

    {
        u8 texObjMask = rs->texObjDirtyMask;

        for (i = 0; i < 8 && texObjMask != 0; i++) {
            if (texObjMask & 1) {
                u32 handle = rs->texObjHandles[i];

                if (handle != 0) {
                    GXLoadTexObj((GXTexObj *) (handle + 0x20), i);
                }
            }
            texObjMask = (u8) (texObjMask >> 1U);
        }
    }

    {
        u8 stageMask = rs->tevStageDirtyMask;
        TevStageRecord *stage = rs->tevStages;
        u32 chanTypeMask = 0;
        s32 stageCount = 0;

        for (stageCount = 0; stageCount < 0x10; stageCount++) {
            if (stage->terminator == 1) {
                break;
            }
            if (stageMask & (1 << stageCount)) {
                u8 subDirty = stage->dirty;

                if (subDirty & 1) {
                    GXSetTevColorOp(stageCount, stage->colorOp, stage->colorBias, stage->colorScale, stage->colorClamp, stage->colorOutReg);
                }
                if (subDirty & 2) {
                    GXSetTevColorIn(stageCount, stage->colorInA, stage->colorInB, stage->colorInC, stage->colorInD);
                }
                if (subDirty & 4) {
                    GXSetTevAlphaOp(stageCount, stage->alphaOp, stage->alphaBias, stage->alphaScale, stage->alphaClamp, stage->alphaOutReg);
                }
                if (subDirty & 8) {
                    GXSetTevAlphaIn(stageCount, stage->alphaInA, stage->alphaInB, stage->alphaInC, stage->alphaInD);
                }
                if (subDirty & 0x10) {
                    GXSetTevOrder(stageCount, stage->texCoord, stage->texMap, stage->channel);
                }
                if (subDirty & 0x20) {
                    GXSetTevKColorSel(stageCount, stage->kColorSel);
                }
                if (subDirty & 0x40) {
                    GXSetTevKAlphaSel(stageCount, stage->kAlphaSel);
                }
                if (subDirty & 0x80) {
                    GXSetTevSwapMode(stageCount, stage->rasSwap, stage->texSwap);
                }
                stage->dirty = 0;
            }
            if (rs->numIndStages != 0) {
                u8 indMask = stage->indMaskA & stage->indMaskB;

                if (indMask != 0) {
                    for (i = 0; i < 4 && indMask != 0; i++) {
                        if (indMask & 1) {
                            TevIndirectRecord *ind = &stage->indirects[i];

                            GXSetTevIndirect(stageCount, i, ind->format, ind->bias, ind->mtxId, ind->sWrap, ind->tWrap, ind->doAddPrev, ind->isIndLOD, ind->alphaSel);
                        }
                        indMask >>= 1U;
                    }
                } else if (stage->indMaskA != 0) {
                    GXSetTevDirect(stageCount);
                }
            } else if (stage->indMaskB != 0 || stage->indMaskA != 0) {
                GXSetTevDirect(stageCount);
                stage->indMaskB = 0;
            }
            stage->indMaskA = 0;
            switch (stage->channel) {
            case 4:
                chanTypeMask |= 1;
                break;
            case 1:
            case 3:
            case 5:
                chanTypeMask |= 2;
                break;
            }
            stage += 1;
        }
        rs->tevStageDirtyMask = 0;
        rs->texObjDirtyMask = 0;
        if (stageCount != rs->numTevStages) {
            rs->numTevStages = (u8) stageCount;
            GXSetNumTevStages((u8) stageCount);
        }

        /* Real literal values, not rationalized into "clean" per-channel
         * IDs: GXSetChanCtrl only ever targets GX_COLOR0(0) for records
         * 0/1 and GX_ALPHA0(2) for records 2/3, while GXSetChanAmbColor/
         * MatColor use channel ids 0,1,2,3 for records 0,1,2,3. */
        if (chanFlags != 0) {
            if (chanFlags & 0x10) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[0];

                GXSetChanCtrl(GX_COLOR0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_COLOR0, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_COLOR0, rec->matColor);
                }
            }
            if (chanFlags & 0x20) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[1];

                GXSetChanCtrl(GX_COLOR0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_COLOR1, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_COLOR1, rec->matColor);
                }
            }
            if (chanFlags & 0x40) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[2];

                GXSetChanCtrl(GX_ALPHA0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_ALPHA0, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_ALPHA0, rec->matColor);
                }
            }
            if (chanFlags & 0x80) {
                ChannelCtrlRecord *rec = &rs->channelCtrl[3];

                GXSetChanCtrl(GX_ALPHA0, rec->enable != 0, rec->ambSrc, rec->matSrc, rec->enable, rec->diffFn, rec->attnFn);
                if (rec->ambSrc == GX_SRC_REG) {
                    GXSetChanAmbColor(GX_ALPHA1, rec->ambColor);
                }
                if (rec->matSrc == GX_SRC_REG) {
                    GXSetChanMatColor(GX_ALPHA1, rec->matColor);
                }
            }
        }
        GXSetNumChans((u8) (((chanTypeMask >> 1U) & 1) + (chanTypeMask & 1)));
    }

    if (rs->vtxDescDirtyMask != 0) {
        u8 slotMask = rs->vtxDescDirtyMask;
        VtxDescRecord *rec = rs->vtxDescs;

        for (i = 0; i < 8 && slotMask != 0; i++) {
            if ((slotMask & 1) && rec->dirtyMask != 0) {
                u16 attrMask = rec->enableMask;
                s32 va;

                GXClearVtxDesc();
                for (va = 9; va <= 0x14 && attrMask != 0; va++) {
                    VtxAttrRecord *attr = &rec->attrs[va - 9];

                    if (attrMask & 1) {
                        GXSetVtxDesc(va, attr->type);
                        if (attr->type != 0) {
                            GXSetVtxAttrFmt(i, va, attr->compCnt, attr->compType, attr->frac);
                        }
                    }
                    attrMask = (u16) (attrMask >> 1);
                }
                rec->dirtyMask = 0;
            }
            slotMask = (u8) (slotMask >> 1);
            rec += 1;
        }
        rs->vtxDescDirtyMask = 0;
    }
}

/**
 * @note Address: 0x8013069C
 * @note Match: 100% (fuzzy)
 *
 * A "draw item list changed" handler: when RenderState.drawItemList
 * actually changes, invalidates the cached bound text-texture ID
 * (cachedTextureId = 0xFFFF) and either re-runs the draw-item-list setup
 * (fn_80130930) for a non-NULL list, or resets a fixed default slot
 * configuration (11 MaybeSetSlotOption calls) when cleared to NULL.
 */
void fn_8013069C(void *list) {
    if (g_renderState.drawItemList != list) {
        g_renderState.drawItemList = list;
        g_renderState.cachedTextureId = 0xFFFF;
        if (list != NULL) {
            fn_80130930(&g_renderState, list);
            return;
        }
        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_RESET_OUTPUT_REGS, 1);
        MaybeSetSlotOption(0, 0xD, 0);
        MaybeSetSlotOption(0, 0xE, 0);
        MaybeSetSlotOption(0, SLOT_OPTION_TEX_COORD, 0);
        MaybeSetSlotOption(0, 0x18, 0);
        MaybeSetSlotOption(0, 0x10, 1);
        MaybeSetSlotOption(0, 0x11, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
        if (g_renderState.tevStages[0].indMaskB != 0) {
            g_renderState.tevStages[0].indMaskA = g_renderState.tevStages[0].indMaskB;
            g_renderState.tevStages[0].indMaskB = 0;
        }
        g_renderState.indStageMask = 0;
    }
}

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
#include "game/GetTextureCacheSlot.h"
#include "game/SetChannelMtx.h"
#include "game/GetReflectionAngle.h"
#include "game/TransformPoint.h"
#include "game/Vec3NormalizeH.h"
#include "game/MessageChannelParams.h"
#include <stdarg.h>
#include "game/AlignedMtx44.h"
#include "game/PsVec.h"
#include "game/fn_80140DE4.h"
#include "game/RotatePoint.h"
#include "game/SetTexCacheBase.h"
#include "game/SetTexBindingCacheBase.h"
#include "game/TevStageSetters.h"
#include "game/BuildOrthoMtx44.h"
#include "game/SetWindingFlipped.h"
#include <dolphin/os.h>
#include "game/GameHeap.h"

/* MaybeFlushChannelState (the real "apply everything SetRenderOption
 * queued up" pass, called right before real GX draw calls throughout the
 * message/UI rendering path - see its own top comment) plus its setters:
 * MaybeResetTevStage/MaybeSetTevStageParam (vtxDescs), fn_801305D8/
 * fn_80130614 (texObjHandles) and fn_8013069C (drawItemList). */

/* Fog-off defaults, confirmed via MaybeFlushChannelState's own real
 * GXSetFog fallback call. */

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
                 * fog-default constant 0.0f) - fn_8014257C fully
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
                viewMtxPad[0] = 0.0f;
                viewMtxPad[1] = 0.0f;
                viewMtxPad[2] = 0.0f;
                viewMtxPad[3] = 0.0f;
            }
            GXLoadNrmMtxImm(viewMtx, 0);
            GXSetCurrentMtx(0);
            dirty &= ~3;
        }
        if (dirty & 4) {
            if (-1.0f == rs->chanMtx[3][3][2]) {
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
                GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, *(GXColor *) &rs->fogColor);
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

/* Same shared 0x1420-byte blob as SetChannelParams, see
 * game/MessageChannelParams.c's own comment. This function's own 2 fields
 * (+0x1CE/+0x1D0) are now modeled as RenderState.cachedTextureId/
 * drawItemList (include/game/RenderPipelineState.h) - CONFIRMED to be that
 * same struct's fields (not a separate, unrelated pair) via game/
 * RenderPipelineState.c's own ResetRenderState and game/
 * DrawEngineFlush.c's own fn_8013069C, both of which invalidate this
 * function's `cachedId` (0xFFFF) whenever the active draw-item-list
 * pointer changes. +0x1168 is likewise RenderState.texBindingCache,
 * now accessed via a RenderState* cast - re-verified byte-for-byte
 * identical via raw_bytes_match after the retype. +0x1CE/+0x1D0 are kept
 * as raw offset casts: this function genuinely stores/compares +0x1D0 as
 * a pointer (drawItemList is deliberately typed s32 in the struct, same
 * reasoning as game/RenderPipeline.c's fn_8013069C), and +0x1CE is
 * accessed through a locally cached `u16*` rather than a single
 * expression. Other confirmed-but-still-raw offsets in sibling files, for a
 * future consolidation pass: +0x4D8+chan*0xD (13-byte per-channel record,
 * see SetChannelParams), +0x6B0 (u32 "changed" flags), +0x1040 (u8
 * indirect-stage bitmask, also read by DrawEngineFlush.c), +0x116C
 * (RenderState.texCacheBase, a SEPARATE pointer from texBindingCache -
 * see game/SetTexCacheBase.c), +0x70C/+0x70D (a byte pair
 * shuffled the same way here and in DrawEngineFlush.c/
 * DrawItemListSetup.c - NOW RESOLVED: 0x70C/0x70D are exactly
 * 0x6F4+0x18/0x6F4+0x19, i.e. this is TevStageRecord[0].indMaskA/indMaskB
 * (game/RenderPipeline.c's own TevStageRecord, already modeled in
 * include/game/DrawEngineFlush.h) - not a separate blob region, just
 * stage 0's indirect-mask fields addressed via a raw computed offset
 * instead of `((TevStageRecord*)(base+0x6F4))[0].indMaskA`. Kept as a raw
 * cast here since this function is a TRUE 100% match. */

/* real body at 0x8012D54C - see game/GetTextureCacheSlot.c (TRUE
 * 100% match): returns base + index*0x24 + 0x14. */

/**
 * @note Address: 0x801307D0
 * @note Size: 0x160
 * @note Match: 92.89% (fuzzy)
 *
 * Text-message texture-ID cache: no-ops if texId already matches the
 * cached ID (+0x1CE of the shared RenderState blob, g_renderState). A
 * negative texId unbinds - resets the cached ID/draw-item-list pointer
 * and 11 slot render options via MaybeSetSlotOption (color/alpha preset,
 * output-reg reset, tex-coord, and 2 indirect-stage fields), and also
 * clears the shared indMaskA/indMaskB byte pair (TevStageRecord[0]'s
 * indirect-mask fields at RenderState+0x6F4+0x18/0x19) and the indirect-
 * stage bitmask at +0x1040 if it's set. A non-negative texId instead looks
 * up the slot via GetTextureCacheSlot(RenderState.texBindingCache,
 * texId), caches it, and if found, hands it to fn_80130930 (the real
 * DrawItemListSetup.c draw-item-list binder) along with the cache blob.
 */
void BindTextTexture(s32 texId) {
    if (g_renderState.cachedTextureId == texId) {
        return;
    }

    if (texId < 0) {
        g_renderState.cachedTextureId = (u16) -1;
        g_renderState.drawItemList = NULL;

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
    } else {
        void *slot;

        g_renderState.cachedTextureId = (u16) texId;
        slot = GetTextureCacheSlot(g_renderState.texBindingCache, texId);
        g_renderState.drawItemList = slot;
        if (slot != NULL) {
            fn_80130930(&g_renderState, slot);
        }
    }
}

/* Shared render/message-channel state blob - see game/RenderPipelineState.c's
 * own comment on g_renderState (the same object, g_renderState). This
 * file is the OTHER "fn_80130930" (real address 0x80130930) - NOT to be
 * confused with game/RenderPipeline.c's MaybeFlushChannelState, which
 * sits at a similar-looking but different address (0x8012F734). Found
 * while tracing what calls fn_80130930 (game/RenderPipeline.c's own
 * fn_8013069C, which passes &g_renderState as arg0 - confirmed via raw
 * disasm at its own call site, not guessed). */

/* real body at 0x80132290 - see game/SetChannelMtx.c: `colorPtr` is
 * actually a full Mtx44, not a color. Declared in game/SetChannelMtx.h. */
extern Mtx44 lbl_8025EC40;


#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Real span 0x801317B4-0x801317D8. Computes a dot-product-style gate
 * value from a normalized 3-float direction (dir[0..1] paired, dir[2]
 * scalar - the output of TransformPoint+fn_80140E6C) against one row of a
 * camera-relative matrix (mtxRow[0..1] paired, mtxRow[2] scalar) -
 * ps_mul + ps_madd + ps_sum0 chain, real Gekko paired-single SIMD m2c
 * can't decode. Hand-transcribed directly from disasm (not derived) -
 * `register f32 ps_N` locals let MWCC's own allocator pick the physical
 * f-regs, matching the project's existing asm-block idiom (see
 * dolphin/gx/GXTransform.c's WriteProjPS and neighbors). Caller compares
 * the f32 result against 1.0f in plain C. */
static f32 ComputeReflectionGate(register f32 *dir, register f32 *mtxRow) {
    register f32 ps_1, ps_2, ps_3, ps_4;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l   ps_1, 0(dir), 0, 0
        psq_l   ps_4, 8(dir), 1, 0
        psq_l   ps_3, 0(mtxRow), 0, 0
        psq_l   ps_2, 8(mtxRow), 1, 0
        ps_mul  ps_1, ps_1, ps_3
        ps_madd ps_4, ps_4, ps_2, ps_1
        ps_sum0 ps_1, ps_4, ps_1, ps_1
    }
#endif // clang-format on
    return ps_1;
}

/* Real span 0x801317E0-0x80131810 (the RENDER_OPTION_..gated body,
 * entered only when ComputeReflectionGate's result compares below
 * 1.0f). Computes a 3-float reflection-style output (out[0]
 * single, out[1..2] paired - AxisAngleToMtx44's own real input shape) from
 * the same direction vector and matrix row as the gate check - reloads
 * mtxRow itself (f3 in the real disasm is NOT live across the real
 * function-call boundary between the gate check and this body in
 * retail's own single-function version; safe to reload here since
 * that's the exact same source data, unchanged in between). Real Gekko
 * paired-single SIMD (ps_merge10/ps_muls0/ps_msub/ps_merge11/
 * ps_merge01/ps_neg), hand-transcribed directly from disasm. */
static void ComputeReflectionVectors(register f32 *dir, register f32 *mtxRow, register f32 *out) {
    register f32 ps_0, ps_2, ps_3, ps_4, ps_30, ps_31;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs        ps_30, 8(dir)
        psq_l      ps_3, 0(mtxRow), 0, 0
        ps_merge10 ps_0, ps_3, ps_3
        psq_l      ps_4, 0(dir), 0, 0
        ps_mul     ps_30, ps_3, ps_30
        lfs        ps_31, 8(mtxRow)
        ps_muls0   ps_2, ps_3, ps_4
        ps_msub    ps_30, ps_4, ps_31, ps_30
        ps_msub    ps_4, ps_4, ps_0, ps_2
        ps_merge11 ps_2, ps_30, ps_30
        ps_merge01 ps_4, ps_30, ps_4
        psq_st     ps_2, 0(out), 1, 0
        ps_neg     ps_4, ps_4
        psq_st     ps_4, 4(out), 0, 0
    }
#endif // clang-format on
}


/* One item in a DrawItemList's items array - real field layout only
 * partially confirmed (this function only reads the fields below; the
 * ~0xE-byte gap and remaining tail are unconfirmed). */
typedef struct DrawItemRecord {
    u8 type;   /* +0x0 - 0x16 selects the indirect-texture-matrix path below; 0 vs nonzero also branches the slot color setup */
    u8 unk1;   /* +0x1 - src blend-ish factor slot A when type != 0 */
    u8 unk2;   /* +0x2 - dst blend-ish factor slot A when type != 0 */
    u8 pad3;
    u8 unk4;   /* +0x4 - second mode byte, same shape as type/unk1/unk2 for a 2nd slot pair */
    u8 unk5;   /* +0x5 */
    u8 unk6;   /* +0x6 */
    u8 pad7;
    s16 unk8;  /* +0x8 - signed, >=0 selects an active-texgen path; ALSO the real 2nd param to GetTexCacheEntryPtr's texture lookup */
    u8 padA;
    u8 texGenMode; /* +0xB - hi-nibble dispatch (0x20 no-op / 0 static / 0x10,0x30 reflection), confirmed via fn_8013148C */
    u8 padC;
    u8 wrapS;      /* +0xD - GXInitTexObjWrapMode's own param, confirmed via fn_8013148C */
    u8 wrapT;      /* +0xE */
    u8 magFilt;    /* +0xF - GXInitTexObjLOD's own param, confirmed via fn_8013148C */
    u8 minFilt;    /* +0x10 */
    u8 pad11;
    u8 maxAniso;   /* +0x12 - GXInitTexObjLOD's real maxAniso arg. Was mislabeled `lodBias` - fn_8013148C's
                    * GXInitTexObjLOD call site had swapped this field with `lodBias` below (args 4-6 vs
                    * 7-9 were passed as two whole swapped groups) - a real bug, confirmed and fixed via
                    * ground-truth disasm at the real call site (0x801315a0-0x801315b8): retail loads
                    * `lfs f1,0x14(item)`/`lfs f2,0x18(tex)`.../`lbz r8,0x12(item)` in that exact order,
                    * not the field order this file previously used. */
    u8 pad13;
    f32 lodBias;   /* +0x14 - GXInitTexObjLOD's real (float) lodBias arg. Was mislabeled `lodParam` - see
                    * `maxAniso` above for the real call-site evidence. */
    f32 unk18; /* +0x18 - indirect-texture-matrix source data (see the type==0x16 path below) */
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} DrawItemRecord; /* 0x28 bytes */

/* The list descriptor itself - real field layout only partially
 * confirmed; offset 4 through 0x18 unconfirmed/unused here. */
typedef struct DrawItemList {
    /* CONFIRMED via fn_80130930's own real disasm (3 separate real call
     * sites: 2 SetChannelParams(..., 0x7F, ...) calls' `lwz r9/r6,
     * 0(r30)` va_arg reads, and 2 SetChannelParams(..., 0x18, ...)
     * calls' own `lwz r6, 0(r30)`) - a packed GXColor default fed to
     * SetChannelParams's own matColor-default vararg slot (bit
     * 0x10, record+9) whenever a channel gets (re)configured. An
     * earlier draft had wrongly substituted `unk18` (a genuinely
     * DIFFERENT field, see below) at all 4 of these call sites - a real
     * missing/wrong-field bug, not a register-allocation residual. */
    u32 defaultChanColor;
    u8 pad4[0x18 - 4];
    /* CONFIRMED real u32 (packed GXColor), NOT f32 - retail's own
     * SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, ...) call site
     * loads this via a plain `lwz`, never `lfs`/any float-conversion
     * instruction (ground-truth disasm at 0x8013135c). An earlier draft
     * had this typed `f32` and cast the read with `(u32)`, which
     * compiles to a real (and wrong) float-to-int numeric conversion
     * instead of retail's simple integer load. */
    u32 unk18;              /* +0x18 - fed to SetRenderOption(0x3C, ...) (tevColorCache[0]) when any item's slot 2/6 field == 3 */
    u16 unk1C;              /* +0x1C - flags, tested against 0x10/0x20/0x400/0x800/0x1000/0x1800 */
    u8 itemCount;           /* +0x1E */
    u8 blendFactors;        /* +0x1F - packed nibbles: >>4 = blendSrcFactor default, &0xF = blendDstFactor default */
    DrawItemRecord *items;  /* +0x20 */
} DrawItemList;

/**
 * @note Address: 0x8013148C
 * @note Size: 0x4B4
 * @note Match: 76.25% (fuzzy)
 *
 * Per-item texture-object setup (GXInitTexObjWrapMode/GXInitTexObjLOD,
 * then texObjHandles[itemIndex] + its texObjDirtyMask bit when either
 * changed - the table MaybeFlushChannelState's own GXLoadTexObj loop
 * reads) plus a texGen-mode dispatch on item->texGenMode's high nibble:
 * 0x20 is a real no-op; 0 writes a static texGens[] entry (value=0x3C,
 * mode=0xFF disabled, shapeCode=lo-nibble+4) and clears the item's
 * unk6EB pending bit; 0x10/0x30 compute a reflection-based texture
 * matrix (real Gekko paired-single math, hand-transcribed from disasm -
 * see ComputeReflectionGate/ComputeReflectionVectors's own comments) and
 * a dynamic texGens[] entry (shapeCode=1, value/mode packed from
 * itemIndex). Called from fn_80130930 once per draw-item.
 *
 * Retail addresses texCacheBase and texGens/texGenDirtyMask through
 * g_renderState directly, but everything else through the `rs` param.
 * The `color[16]` local in the 0x10/0x30 case needs real 16-byte
 * alignment, which is what makes MWCC emit retail's dynamic realignment
 * prologue (`clrlwi/subfic/stwux`). Known remaining gap: retail keeps
 * `itemIndex` live across the GetTexCacheEntryPtr call with one fewer
 * callee-saved register (its `stmw` starts at r27, ours at r26).
 */
s32 fn_8013148C(RenderState *rs, s32 itemIndex, DrawItemRecord *item, s16 texGenId, DrawItemList *list) {
    void *texObj = GetTexCacheEntryPtr(g_renderState.texCacheBase, item->unk8);
    u8 *tex = (u8 *) texObj;
    u8 wrapS = item->wrapS;
    u8 wrapT = item->wrapT;
    s32 changed = 0;
    u8 mode;
    s32 hiNibble, loNibble;

    (void) list;
    if (((tex[6] >> 4) & 0xF) != wrapS || (tex[6] & 0xF) != wrapT) {
        tex[6] = (u8) ((tex[6] & ~0xF0) | ((wrapS << 4) & 0xF0));
        tex[6] = (u8) ((tex[6] & ~0xF) | (wrapT & 0xF));
        GXInitTexObjWrapMode((GXTexObj *) (tex + 0x20), wrapS, wrapT);
        changed = 1;
    }
    if (tex[0x10] != item->minFilt || tex[0x11] != item->magFilt || *(f32 *) (tex + 0x1C) != item->lodBias || tex[0x12] != item->maxAniso) {
        u8 *lodBiasAddr = tex + 0x1C;

        tex[0x10] = item->minFilt;
        tex[0x11] = item->magFilt;
        *(f32 *) lodBiasAddr = item->lodBias;
        tex[0x12] = item->maxAniso;
        GXInitTexObjLOD((GXTexObj *) (tex + 0x20), item->minFilt, item->magFilt, *(f32 *) (tex + 0x14), *(f32 *) (tex + 0x18), item->lodBias, tex[0x13], tex[7], item->maxAniso);
        changed = 1;
    }
    if (changed != 0 || rs->texObjHandles[itemIndex] != (u32) texObj) {
        rs->texObjDirtyMask |= (u8) (1 << itemIndex);
        rs->texObjHandles[itemIndex] = (u32) texObj;
    }

    mode = item->texGenMode;
    hiNibble = mode & 0xF0;
    loNibble = mode & 0xF;
    switch (hiNibble) {
    case 0x20:
        break;
    case 0: {
        u8 pendingMask = rs->unk6EB;
        s32 bit = 1 << itemIndex;
        TexCoordGenRecord *texGen;

        if (pendingMask & bit) {
            rs->unk6EB = (u8) (pendingMask & ~bit);
        }
        texGen = &g_renderState.texGens[itemIndex];
        if (texGen->compCode != 0 || texGen->shapeCode != loNibble + 4 || texGen->value != 0x3C || texGen->mode != 0xFF) {
            texGen->compCode = 0;
            texGen->shapeCode = (u8) (loNibble + 4);
            texGen->value = 0x3C;
            texGen->mode = 0xFF;
            g_renderState.texGenDirtyMask |= (u8) bit;
        }
        break;
    }
    case 0x30:
    case 0x10: {
        s32 bit = 1 << itemIndex;
        f32 color[16] __attribute__((aligned(16)));
        TexCoordGenRecord *texGen;
        s32 texGenBase;

        rs->unk6EB |= (u8) bit;
        if (rs->dirtyChannelMask & 3) {
            fn_801402A8(rs->chanMtx[2], rs->chanMtx[0], rs->chanMtx[1]);
        }
        memcpy(color, rs->chanMtx[2], sizeof(Mtx44));
        color[12] = 0.0f;
        color[13] = 0.0f;
        color[14] = 0.0f;
        if (list->unk1C & 0x2000) {
            f32 dir[3];
            f32 gate;

            TransformPoint(dir, &rs->unk1410, rs->chanMtx[2]);
            fn_80140E6C(dir);
            gate = ComputeReflectionGate(dir, lbl_8025EC40[2]);
            if (gate < 1.0f) {
                f32 reflectRaw[3];
                Mtx44 reflected;
                f32 angle;

                ComputeReflectionVectors(dir, lbl_8025EC40[2], reflectRaw);
                angle = GetReflectionAngle(gate);
                AxisAngleToMtx44(reflected, reflectRaw, angle);
                fn_801402A8(color, color, reflected);
            }
        }
        SetChannelMtx(itemIndex + 6, (f32 (*)[4]) color);

        memset(color, 0, 0x40);
        color[0] = 0.5f;
        color[5] = -0.5f;
        color[12] = 0.5f;
        color[13] = 0.5f;
        color[14] = 1.0f;
        color[15] = 1.0f;
        SetChannelMtx(itemIndex + 0x10, (f32 (*)[4]) color);

        texGen = &g_renderState.texGens[itemIndex];
        texGenBase = itemIndex * 3;
        if (texGen->compCode != 0 || texGen->shapeCode != 1 || texGen->value != texGenBase + 0x1E || (texGen->mode & 0x7F) != texGenBase + 0x40 || ((texGen->mode >> 7) & 1) != 1) {
            texGen->compCode = 0;
            texGen->shapeCode = 1;
            texGen->value = (u8) (texGenBase + 0x1E);
            texGen->mode = (u8) ((texGenBase + 0x40) | 0x80);
            g_renderState.texGenDirtyMask |= (u8) bit;
        }
        break;
    }
    }
    return itemIndex;
}

/**
 * @note Address: 0x80130930
 * @note Size: 0xB5C
 * @note Match: 83.40% (fuzzy)
 *
 * A per-frame "configure the draw-item list's render/channel/slot state"
 * pass - called from game/RenderPipeline.c's fn_8013069C and game/
 * MessageTextureCache.c's BindTextTexture whenever the active draw-item
 * list changes (rs is &g_renderState at every real call site). Iterates a
 * DrawItemList (up to 8 real items): items of type 0x16 get an indMtx[]
 * record (consumed by MaybeFlushChannelState's GXSetIndTexMtx loop via
 * indMtxDirtyMask) built from their unk18/1C/20/24 floats plus a TEV
 * indirect record and indTexOrder[] entry; all other items get
 * MaybeSetSlotOption color/alpha calls plus a tevStages[] texCoord/
 * texMap/channel update. Both paths run fn_8013148C for the item's
 * texture object/texgen. Afterwards clears unused texObjHandles[], seeds
 * each unk6EB-pending slot with an identity texture matrix and a default
 * texGens[] entry, and applies the list's own blend-factor/flag bits via
 * SetRenderOption(0x13/0x14/0x1B/0xF/0x19/0x18/0x103) +
 * SetChannelParams.
 *
 * Variable names still follow the m2c decompile (var_rXX/temp_rXX) - a
 * renaming pass once introduced bugs here. Retail reaches most render
 * state through g_renderState directly; only the light scan, the
 * indStageMask reset, texObjHandles[0], unk1CC/drawListNumTexGens and the
 * fn_8013148C argument go through `rs`.
 *
 * All 4 SetChannelParams(..., 0x7F, ...)/(..., 0x18, ...) calls pass the
 * full vararg set their fieldMask selects (confirmed via each call's own
 * `lwz r9/r6, 0(r30)` + `stw r8, 8(r1)`), including
 * DrawItemList.defaultChanColor as the matColor default.
 */
void fn_80130930(RenderState *rs, DrawItemList *list) {
    s32 sp8;
    LightRecord *var_r7;
    f32 temp_f2, temp_f3, temp_f4, temp_f5;
    s32 temp_r0_2;
    s32 temp_r19;
    s32 temp_r3_2, temp_r3_6;
    s32 temp_r4_2;
    s32 var_r15, var_r15_2;
    s32 var_r20;
    s32 var_r21;
    s32 var_r23;
    s32 var_r25;
    s32 var_r26;
    s32 var_r31;
    s32 var_r4;
    s32 var_r4_3, var_r4_4;
    s32 var_r5;
    s32 var_r8;
    s8 var_r21_2;
    s8 var_r24;
    u16 temp_r0;
    u16 temp_r3;
    u32 temp_r17;
    u32 var_r16;
    u8 temp_r0_3, temp_r0_4, temp_r0_5;
    u8 temp_r3_4, temp_r3_5;
    u8 var_r20_2;
    u8 var_r6;
    TevIndirectRecord *temp_r4;
    TexCoordGenRecord *temp_r6_2;
    DrawItemRecord *var_r22;
    IndTexMtxRecord *var_r4_2;

    var_r8 = 2;
    var_r5 = 0;
    var_r16 = 0;
    var_r7 = rs->lights;
    var_r15 = 0;
    rs->unk1CC = 1;
    temp_r17 = ((list->unk1C & 0x800) | 0x1000) != 0;
    if (rs->lightingEnabled != 0) {
        var_r6 = rs->lightRequestMask;
    } else {
        var_r6 = 0;
    }
    var_r4 = 1;
    while (var_r6 != 0 && var_r4 < 0x100) {
        if (var_r6 & var_r4) {
            temp_r3 = var_r7->flags;
            if (temp_r3 & 1) {
                var_r16 += var_r7->unk1C;
            }
            temp_r0 = var_r7->type;
            switch ((s32) temp_r0) {
            case 3:
                if (temp_r3 & 4) {
                    var_r8 = 0;
                }
                var_r5 |= var_r4;
                break;
            case 1:
                var_r5 |= var_r4;
                var_r8 = 1;
                break;
            case 2:
                var_r15 |= var_r4;
                break;
            }
            var_r6 &= ~var_r4;
        }
        var_r4 *= 2;
        var_r7 += 1;
    }
    if (var_r5 != 0) {
        sp8 = var_r8;
        SetChannelParams(0, 0x7F, var_r5, 0U, var_r16, temp_r17, list->defaultChanColor, 2U, sp8);
        if (var_r15 != 0) {
            sp8 = 1;
            SetChannelParams(1, 0x7F, var_r15, 0U, var_r16, temp_r17, list->defaultChanColor, 1, sp8);
        }
    } else if (var_r15 != 0) {
        sp8 = 1;
        SetChannelParams(0, 0x7F, var_r15, 0U, var_r16, temp_r17, list->defaultChanColor, 1, sp8);
    } else {
        SetChannelParams(0, 1, 0);
        SetChannelParams(2, 1, 0);
        if (temp_r17 == 1) {
            SetChannelParams(0, 8, 1);
        }
    }

    var_r26 = 0;
    var_r31 = 0;
    rs->indStageMask = 0;
    var_r20 = 0;
    var_r23 = 0;
    var_r24 = 0;
    var_r15_2 = 0;
    if (list->itemCount == 0) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
        if (g_renderState.numTexGens != 0) {
            g_renderState.numTexGens = 0;
            g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEX_COORD_GEN;
        }
        rs->texObjHandles[0] = 0;
        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 3U);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 3U);
        if (g_renderState.tevStages[0].indMaskB != 0) {
            g_renderState.tevStages[0].indMaskA = g_renderState.tevStages[0].indMaskB;
            g_renderState.tevStages[0].indMaskB = 0;
        }
        if (g_renderState.tevStages[0].texCoord != 0xFF || g_renderState.tevStages[0].texMap != 0xFF || g_renderState.tevStages[0].channel != 4) {
            g_renderState.tevStages[0].texCoord = 0xFF;
            g_renderState.tevStages[0].texMap = 0xFF;
            g_renderState.tevStages[0].channel = 4;
            g_renderState.tevStageDirtyMask |= 1;
            g_renderState.tevStages[0].dirty |= 0x10;
        }
        if (!(list->unk1C & 0x1800)) {
            var_r31 = 1;
        }
        var_r25 = 1;
        rs->drawListNumTexGens = 0;
    } else {
        var_r22 = list->items;
        var_r25 = 0;
        while (var_r26 < list->itemCount) {
            var_r21 = 0xFF;
            if (var_r22->type == 0x16) {
                temp_r0_2 = 1 << var_r23;
                temp_r4 = &g_renderState.tevStages[var_r25].indirects[var_r23];
                if (!(g_renderState.tevStages[var_r25].indMaskB & temp_r0_2) || temp_r4->format != 0 || temp_r4->bias != 7 || temp_r4->mtxId != var_r23 + 1 || temp_r4->sWrap != 0 || temp_r4->tWrap != 0 || temp_r4->doAddPrev != 0 || temp_r4->isIndLOD != 0 || temp_r4->alphaSel != 0) {
                    g_renderState.tevStages[var_r25].indMaskA |= (u8) temp_r0_2;
                    g_renderState.tevStages[var_r25].indMaskB |= (u8) temp_r0_2;
                    temp_r4->format = 0;
                    temp_r4->bias = 7;
                    temp_r4->mtxId = (u8) (var_r23 + 1);
                    temp_r4->sWrap = 0;
                    temp_r4->tWrap = 0;
                    temp_r4->doAddPrev = 0;
                    temp_r4->isIndLOD = 0;
                    temp_r4->alphaSel = 0;
                }
                temp_r4_2 = var_r23 + 1;
                g_renderState.indStageMask |= (u8) temp_r0_2;
                temp_f2 = var_r22->unk18;
                temp_f5 = -var_r22->unk24;
                temp_f3 = var_r22->unk20;
                temp_f4 = var_r22->unk1C;
                var_r4_2 = NULL;
                if (temp_r4_2 != 4 && temp_r4_2 != 8) {
                    if (temp_r4_2 > 0 && temp_r4_2 < 4) {
                        var_r4_2 = &g_renderState.indMtx[var_r23];
                    } else if (temp_r4_2 >= 8 && temp_r4_2 < 0xC) {
                        var_r4_2 = &g_renderState.indMtx[var_r23 - 2];
                    } else if (temp_r4_2 >= 4 && temp_r4_2 < 8) {
                        var_r4_2 = &g_renderState.indMtx[var_r23 - 1];
                    }
                }
                if (var_r4_2 != NULL) {
                    if (var_r4_2->scaleExp != 0) {
                        var_r4_2->scaleExp = 0;
                        g_renderState.indMtxDirtyMask |= (u16) temp_r0_2;
                    }
                    if (var_r4_2->mtx[0][0] != temp_f2 || var_r4_2->mtx[0][1] != temp_f3 || var_r4_2->mtx[0][2] != 0.0f || var_r4_2->mtx[1][0] != temp_f4 || var_r4_2->mtx[1][1] != temp_f5 || var_r4_2->mtx[1][2] != 0.0f) {
                        g_renderState.indMtxDirtyMask |= (u16) temp_r0_2;
                        var_r4_2->mtx[0][0] = temp_f2;
                        var_r4_2->mtx[0][1] = temp_f3;
                        var_r4_2->mtx[0][2] = 0.0f;
                        var_r4_2->mtx[1][0] = temp_f4;
                        var_r4_2->mtx[1][1] = temp_f5;
                        var_r4_2->mtx[1][2] = 0.0f;
                    }
                }
                temp_r3_2 = fn_8013148C(rs, var_r26, var_r22, (s8) var_r24, list);
                if (g_renderState.indTexOrder[var_r23].texCoord != var_r24 || g_renderState.indTexOrder[var_r23].texMap != var_r24) {
                    g_renderState.pendingRenderFlags |= (RENDER_DIRTY_IND_TEX_ORDER0 << var_r23);
                    g_renderState.indTexOrder[var_r23].texCoord = (u8) var_r24;
                    g_renderState.indTexOrder[var_r23].texMap = (u8) var_r24;
                }
                if (g_renderState.indTexOrder[var_r23].sScale != 0 || g_renderState.indTexOrder[var_r23].tScale != 0) {
                    g_renderState.pendingRenderFlags |= (RENDER_DIRTY_IND_TEX_ORDER0 << var_r23);
                    g_renderState.indTexOrder[var_r23].sScale = 0;
                    g_renderState.indTexOrder[var_r23].tScale = 0;
                }
                if (var_r20 < temp_r3_2) {
                    var_r20 = temp_r3_2;
                }
                var_r26 += 1;
                var_r23 += 1;
                var_r24 += 1;
                if (var_r26 >= list->itemCount) {
                    break;
                }
                var_r22 = (DrawItemRecord *) ((u8 *) var_r22 + 0x28);
                goto handle_item;
            } else {
handle_item:
                temp_r0_3 = g_renderState.tevStages[var_r25].indMaskB;
                if (temp_r0_3 != 0) {
                    g_renderState.tevStages[var_r25].indMaskA = temp_r0_3;
                    g_renderState.tevStages[var_r25].indMaskB = 0;
                }
                if (var_r22->type == 0) {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 4U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 1U);
                    if (var_r25 == 0) {
                        var_r21 = 4;
                        if (!(list->unk1C & 0x1800)) {
                            var_r31 |= 1;
                        }
                    }
                } else {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 0U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, var_r22->unk1);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, var_r22->unk2);
                    temp_r3_4 = var_r22->unk1;
                    temp_r0_4 = var_r22->unk2;
                    if (temp_r3_4 == 0 || temp_r0_4 == 0 || (var_r25 == 0 && (temp_r3_4 == 1 || temp_r0_4 == 1))) {
                        var_r21 = 4;
                        if (!(list->unk1C & 0x1800)) {
                            var_r31 |= 1;
                        }
                    }
                    if (temp_r3_4 == 3 || var_r22->unk2 == 3) {
                        var_r15_2 = 1;
                    }
                }
                if (var_r22->unk4 == 0) {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_ALPHA_PRESET, 2U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_ALPHA_TEXA, 2U);
                } else {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_ALPHA_PRESET, 0U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_ALPHA_TEXA, var_r22->unk5);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_ALPHA_APREV, var_r22->unk6);
                    temp_r3_5 = var_r22->unk5;
                    temp_r0_5 = var_r22->unk6;
                    if (temp_r3_5 == 0 || temp_r0_5 == 0 || (var_r25 == 0 && (temp_r3_5 == 1 || temp_r0_5 == 1))) {
                        var_r21 = 4;
                        if (!(list->unk1C & 0x1800)) {
                            var_r31 |= 2;
                        }
                    }
                    if (temp_r3_5 == 3 || var_r22->unk6 == 3) {
                        var_r15_2 = 1;
                    }
                }
                if (var_r22->unk8 >= 0) {
                    temp_r3_6 = fn_8013148C(rs, var_r26, var_r22, (s8) var_r24, list);
                    if (g_renderState.tevStages[var_r25].texCoord != var_r24 || g_renderState.tevStages[var_r25].texMap != var_r24 || g_renderState.tevStages[var_r25].channel != var_r21) {
                        g_renderState.tevStages[var_r25].texCoord = (u8) var_r24;
                        g_renderState.tevStages[var_r25].texMap = (u8) var_r24;
                        g_renderState.tevStages[var_r25].channel = (u8) var_r21;
                        g_renderState.tevStageDirtyMask |= (1 << var_r25);
                        g_renderState.tevStages[var_r25].dirty |= 0x10;
                    }
                    if (var_r20 < temp_r3_6) {
                        var_r20 = temp_r3_6;
                    }
                    var_r24 += 1;
                } else {
                    if (g_renderState.tevStages[var_r25].texCoord != 0xFF || g_renderState.tevStages[var_r25].texMap != 0xFF || g_renderState.tevStages[var_r25].channel != var_r21) {
                        g_renderState.tevStages[var_r25].texCoord = 0xFF;
                        g_renderState.tevStages[var_r25].texMap = 0xFF;
                        g_renderState.tevStages[var_r25].channel = (u8) var_r21;
                        g_renderState.tevStageDirtyMask |= (1 << var_r25);
                        g_renderState.tevStages[var_r25].dirty |= 0x10;
                    }
                }
                var_r25 += 1;
                var_r26 += 1;
                var_r22 = (DrawItemRecord *) ((u8 *) var_r22 + 0x28);
            }
        }
        if (g_renderState.numTexGens != var_r24) {
            g_renderState.numTexGens = (u8) var_r24;
            g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEX_COORD_GEN;
        }
        rs->drawListNumTexGens = (u8) (var_r20 + 1);
    }
    if (var_r25 < 0x10) {
        MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 1U);
        MaybeSetSlotOption(var_r25, SLOT_OPTION_ALPHA_PRESET, 1U);
    }
    var_r21_2 = var_r24;
    var_r20_2 = g_renderState.unk6EB;
    while (var_r21_2 < 8) {
        /* Retail skips the whole slot when its handle is already 0, then
         * re-tests the handle before clearing it (a second branch on the
         * same condition - the fn_801305D8(slot, 0) setter shape). */
        if (g_renderState.texObjHandles[var_r21_2] != 0) {
            if (g_renderState.texObjHandles[var_r21_2] != 0) {
                g_renderState.texObjHandles[var_r21_2] = 0;
                g_renderState.texObjDirtyMask |= (u8) (1 << var_r21_2);
            }
            temp_r19 = 1 << var_r21_2;
            if (var_r20_2 & temp_r19) {
                SetChannelMtx(var_r21_2 + 6, lbl_8025EC40);
                SetChannelMtx(var_r21_2 + 0x10, lbl_8025EC40);
                temp_r6_2 = &g_renderState.texGens[var_r21_2];
                if (temp_r6_2->compCode != 0 || temp_r6_2->shapeCode != 4 || temp_r6_2->value != 0x3C || temp_r6_2->mode != 0xFF) {
                    temp_r6_2->compCode = 0;
                    temp_r6_2->shapeCode = 4;
                    temp_r6_2->value = 0x3C;
                    temp_r6_2->mode = 0xFF;
                    g_renderState.texGenDirtyMask |= (u8) temp_r19;
                }
                var_r20_2 &= (u8) ~temp_r19;
            }
        }
        var_r21_2 += 1;
    }
    g_renderState.unk6EB = var_r20_2;
    if (var_r15_2 != 0) {
        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, list->unk18);
    }
    if (list->unk1C & 0x10) {
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        var_r4_3 = list->blendFactors >> 4;
        if (var_r4_3 == 0) {
            var_r4_3 = 4;
        }
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, var_r4_3);
        var_r4_4 = list->blendFactors & 0xF;
        if (var_r4_4 == 0) {
            var_r4_4 = 5;
        }
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, var_r4_4);
        if (!(list->unk1C & 0x400)) {
            var_r31 |= 2;
        }
    } else {
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    }
    if (list->unk1C & 0x20) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (!(list->unk1C & 0x400)) {
            var_r31 |= 2;
        }
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 0);
    } else {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
    }
    if (var_r31 & 1) {
        SetChannelParams(0, 0x18, 0, list->defaultChanColor);
    }
    if (var_r31 & 2) {
        SetChannelParams(2, 0x18, 0, list->defaultChanColor);
    }
}

#define _var_arg_typeof(e) 1

/* real global, size 0x1420, confirmed via disasm (g_renderState) - shared by
 * BindTextTexture (0x801307D0) too, not yet independently landed */

/**
 * @note Address: 0x80131940
 * @note Size: 0x200
 * @note Match: 100% (fuzzy)
 *
 * Genuine MWCC varargs function (real __va_arg runtime call, va_list's
 * initial gpr=2 matches the 2 named params). Selectively updates the
 * per-channel record for `chan` (a 13-byte-stride entry at
 * g_renderState+0x4D8+chan*0xD: 5 packed bytes at offsets 0-4, then 2
 * unaligned u32 words at offsets 5 and 9) - `fieldMask` bit N (N=0..6)
 * gates whether the Nth optional vararg is read and, if it differs from
 * the record's current value, written and OR'd into a per-channel dirty
 * bit (0x10 << chan). Any channel that actually changed has its dirty bit
 * OR'd into the shared RenderState.pendingRenderFlags word (+0x6B0).
 */
void SetChannelParams(s32 chan, u32 fieldMask, ...) {
    ChannelCtrlRecord *record = &g_renderState.channelCtrl[chan];
    u32 changed = 0;
    u32 chanBit = 0x10 << chan;
    va_list args;

    va_start(args, fieldMask);

    if (fieldMask & 1) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->enable) {
            record->enable = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 2) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->ambSrc) {
            record->ambSrc = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 4) {
        u32 val = (u32) va_arg(args, s32);
        if (val != *(u32 *) &record->ambColor) {
            *(u32 *) &record->ambColor = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 8) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->matSrc) {
            record->matSrc = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x10) {
        u32 val = (u32) va_arg(args, s32);
        if (val != *(u32 *) &record->matColor) {
            *(u32 *) &record->matColor = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x20) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->diffFn) {
            record->diffFn = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x40) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->attnFn) {
            record->attnFn = val;
            changed |= chanBit;
        }
    }

    g_renderState.pendingRenderFlags |= changed;
}


static inline void DisableLight(s32 index) {
    s32 bit = 1 << index;

    if (g_renderState.lightEnableMask & bit) {
        g_renderState.lightEnableMask &= ~bit;
        g_renderState.lightRequestMask &= ~bit;
        g_renderState.lightMaskDirty |= bit;
    }
}

/* Takes light `index`'s position and direction into camera space
 * (channel 1's matrix; GX looks down -z) and marks it for reloading. */
static void UpdateLightView(s32 index) {
    RenderState *rs = &g_renderState;
    LightRecord *rec = &rs->lights[index];
    s32 bit = 1 << index;
    Vec v;

    if (rec->type == 1 || rec->type == 2) {
        TransformPoint(&v, &rec->pos, g_renderState.chanMtx[1]);
        GXInitLightPos(&rec->obj, v.x, v.y, -v.z);
    }
    RotatePoint(&v, &rec->dir, g_renderState.chanMtx[1]);
    v.z = -v.z;
    if (rec->type == 3 && (rec->flags & 4)) {
        GXInitSpecularDir(&rec->obj, v.x, v.y, v.z);
    } else {
        if (rec->type == 3) {
            Vec far;

            ScaleVec(&far, &v, -1048576.0f);
            GXInitLightPos(&rec->obj, far.x, far.y, far.z);
        }
        GXInitLightDir(&rec->obj, v.x, v.y, v.z);
    }
    rs->lightMaskDirty |= bit;
    rs->appliedLightMask &= ~bit;
}

/**
 * @note Address: 0x80131B40
 * @note Size: 0xBC
 * @note Match: 68.02% (fuzzy)
 *
 * Turns off all 8 hardware lights.
 */
void ClearLights(void) {
    RenderState *rs = &g_renderState;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (rs->lightEnableMask & (1 << i)) {
            DisableLight(i);
        }
    }
}

/**
 * @note Address: 0x80131BFC
 * @note Size: 0x350
 * @note Match: 98.42% (fuzzy)
 *
 * Loads light `index` from `desc` and turns it on. Point lights get
 * GX distance attenuation from `range`, spot lights `desc`'s attenuation
 * and a cos^2 cone of `spotAngle`, and directional lights either act as a
 * specular light (flags bit 2) or sit 2^20 units back along their
 * direction. Then UpdateLightView takes it into camera space.
 */
void SetLight(s32 index, LightDesc *desc) {
    RenderState *rs = &g_renderState;
    s32 bit = 1 << index;
    LightRecord *rec;

    DisableLight(index);
    rs->lightEnableMask |= bit;
    rec = &rs->lights[index];
    rec->unk1C = 0;

    switch (desc->type) {
    case 1:
        rec->flags = desc->flags & 7;
        rec->pos = desc->pos;
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        fn_80140DE4(&rec->dir, (f32 *) &desc->dir);
        GXInitLightAttnA(&rec->obj, 0.0f, 0.0f, 1.0f);
        GXInitLightDistAttn(&rec->obj, desc->range * 0.5f, 0.25f, GX_DA_STEEP);
        rec->type = 1;
        break;
    case 2:
        rec->pos = desc->pos;
        fn_80140DE4(&rec->dir, (f32 *) &desc->dir);
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        GXInitLightAttnK(&rec->obj, desc->attnK[0], desc->attnK[1], desc->attnK[2]);
        GXInitLightSpot(&rec->obj, 180.0f * desc->spotAngle / 3.1415927f, GX_SP_COS2);
        rec->flags = desc->flags & 7;
        rec->type = 2;
        break;
    case 3:
        fn_80140DE4(&rec->dir, (f32 *) &desc->dir);
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        if (!(desc->flags & 4)) {
            GXInitLightAttnK(&rec->obj, 1.0f, 0.0f, 0.0f);
            GXInitLightAttnA(&rec->obj, 1.0f, 0.0f, 0.0f);
        }
        rec->flags = desc->flags & 7;
        rec->type = 3;
        break;
    }

    GXInitLightColor(&rec->obj, desc->color);
    rs->lightRequestMask |= bit;
    UpdateLightView(index);
}

/**
 * @note Address: 0x80131F4C
 * @note Size: 0x144
 *
 * Copies channel `chan`'s current matrix (see SetChannelMtx) into `out`.
 */
void GetChannelMtx(s32 chan, Mtx44 out) {
    Mtx44 *src = NULL;

    switch (chan) {
    case 0:
        src = &g_renderState.chanMtx[0];
        break;
    case 1:
        src = &g_renderState.chanMtx[1];
        break;
    case 2:
        src = &g_renderState.chanMtx[3];
        break;
    case 3:
        src = &g_renderState.chanMtx[4];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            src = &g_renderState.texMtx[chan - 6];
        } else if (chan >= 0x10 && chan <= 0x23) {
            src = &g_renderState.dttMtx[chan - 0x10];
        }
        break;
    }
    *(AlignedMtx44 *) out = *(AlignedMtx44 *) src;
}

/**
 * @note Address: 0x80132090
 * @note Size: 0x200
 * @note Match: 100.00% (fuzzy)
 *
 * SetChannelMtx for objects that can render mirrored: the position
 * matrix (chan 0) also sets RenderState.mirrorReflection from
 * `mirrored`; every other channel clears it. All of its callers pass
 * chan 0.
 */
s32 SetChannelMtxMirrored(s32 chan, Mtx44 mtx, s32 mirrored) {
    f32 *dst = NULL;
    s32 i;

    g_renderState.mirrorReflection = 0;

    switch (chan) {
    case 0:
        if (mirrored != 0) {
            g_renderState.mirrorReflection = 1;
        }
        dst = &g_renderState.chanMtx[0][0][0];
        break;
    case 1:
        dst = &g_renderState.chanMtx[1][0][0];
        break;
    case 2:
        g_renderState.unk1C4 = mtx[2][2];
        dst = &g_renderState.chanMtx[3][0][0];
        break;
    case 3:
        dst = &g_renderState.chanMtx[4][0][0];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            dst = &g_renderState.texMtx[chan - 6][0][0];
        } else if (chan >= 0x10 && chan <= 0x23) {
            g_renderState.dttMtxDirtyMask |= 1 << (chan - 0x10);
            dst = &g_renderState.dttMtx[chan - 0x10][0][0];
            chan = 0x10;
        }
        break;
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            *(AlignedMtx44 *) dst = *(AlignedMtx44 *) mtx;
            g_renderState.dirtyChannelMask |= 1 << chan;
            if (chan == 2 && g_renderState.depthBiasRaw != 0) {
                *(f32 *) (((u8 *) &g_renderState) + 0xE8) = g_renderState.unk1C4 + g_renderState.depthBiasRaw;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80132290
 * @note Size: 0x1FC
 * @note Match: 100.00% (fuzzy)
 *
 * Stores `mtx` into channel `chan` if it differs from the current matrix,
 * marks the channel in dirtyChannelMask for MaybeFlushChannelState, and
 * returns whether it changed. Channels: 0 position (also clears
 * mirrorReflection), 1 normal, 2 projection (caches mtx[2][2] in unk1C4
 * for the depth bias), 3 chanMtx[4], 6-15 texMtx, 0x10-0x23 dttMtx (which
 * also sets its bit in dttMtxDirtyMask and share dirty bit 0x10). Other
 * channels leave `dst` NULL, as in retail.
 */
s32 SetChannelMtx(s32 chan, Mtx44 mtx) {
    f32 *dst = NULL;
    s32 i;

    switch (chan) {
    case 0:
        dst = &g_renderState.chanMtx[0][0][0];
        g_renderState.mirrorReflection = 0;
        break;
    case 1:
        dst = &g_renderState.chanMtx[1][0][0];
        break;
    case 2:
        g_renderState.unk1C4 = mtx[2][2];
        dst = &g_renderState.chanMtx[3][0][0];
        break;
    case 3:
        dst = &g_renderState.chanMtx[4][0][0];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            dst = &g_renderState.texMtx[chan - 6][0][0];
        } else if (chan >= 0x10 && chan <= 0x23) {
            g_renderState.dttMtxDirtyMask |= 1 << (chan - 0x10);
            dst = &g_renderState.dttMtx[chan - 0x10][0][0];
            chan = 0x10;
        }
        break;
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            *(AlignedMtx44 *) dst = *(AlignedMtx44 *) mtx;
            g_renderState.dirtyChannelMask |= 1 << chan;
            if (chan == 2 && g_renderState.depthBiasRaw != 0) {
                *(f32 *) (((u8 *) &g_renderState) + 0xE8) = g_renderState.unk1C4 + g_renderState.depthBiasRaw;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x8013248C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets g_renderState.texCacheBase, the base of the texture cache
 * (0x40-byte entries, see GetTexCacheEntryPtr).
 */
void SetTexCacheBase(void *base) {
    g_renderState.texCacheBase = base;
}

/**
 * @note Address: 0x8013249C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets g_renderState.texBindingCache, the base of the message-texture cache
 * (0x24-byte entries, see GetTextureCacheSlot).
 */
void SetTexBindingCacheBase(void *base) {
    g_renderState.texBindingCache = base;
}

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
 * flag, see game/RenderPipeline.c) and `pad0A`'s (always forced to 0 by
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
        if (stage->texCoord != (u16) param) {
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
 * game/RenderPipeline.c's own TevStageRecord array shape exactly).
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

/**
 * @note Address: 0x8013331C
 * @note Size: 0x70
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevSwapModeRecord (`g_renderState+0x1150`, stride 4 - see
 * game/RenderPipeline.c's own TevSwapModeRecord, consumed there by a real
 * `GXSetTevSwapModeTable(i, p->red, p->green, p->blue, p->alpha)` flush loop
 * over 4 slots), matches GXSetTevSwapModeTable(index, red, green, blue,
 * alpha)'s own argument shape exactly, dirtying pendingRenderFlags bit
 * `0x4000000 << index` (one of the 4 bits in the documented 0x3C000000 range)
 * only when a field actually changes. Called from game/thp/ThpDraw.c.
 */
void SetTevSwapModeTable(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    TevSwapModeRecord *p = &g_renderState.tevSwapTables[index];

    if (p->red != red || p->green != green || p->blue != blue || p->alpha != alpha) {
        p->red = (u8) red;
        p->green = (u8) green;
        p->blue = (u8) blue;
        p->alpha = (u8) alpha;
        g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEV_SWAP0 << index;
    }
}

/* BuildOrthoMtx44's near/far-clip values (0.0f/10000.0f, confirmed via the
 * retail DOL's own .sdata2 constant pool) - was previously modeled as
 * private `static f32` locals (silently defaulting to 0.0f/0.0f, wrong
 * for the far value and only "working" for near by accident), when
 * retail actually references the same real shared 0.0f constant
 * (0.0f, already used this way by DrawEngineFlush.c/
 * DrawItemListSetup.c/RenderEngine.c) and a 10000.0f far-clip
 * constant. Fixing this, combined with `__attribute__((aligned(16)))` on
 * SetTextRenderState's own `Mtx44 box` local (matches retail's real
 * dynamic stack-realignment prologue, same fix as fn_8013148C's/
 * OpForwardAxisAngleToSceneRotation's `Mtx44`/`color[16]`
 * locals elsewhere in this project), closed SetTextRenderState from
 * 53 raw diffs to TRUE 100%. */
static u8 lbl_8029C881;
/* one-shot "screen un-black is pending" flag - real setter is
 * RenderEngine_init (src/game/RenderEngine.c), which sets it to 1 at boot
 * alongside g_videoInitialized (a separate, permanent init-done guard byte).
 * Consumed (read-and-cleared) below. Can't be `static` since the real
 * setter lives in a different TU. */
extern u8 g_pendingUnblack; /* sign never observable: only ever set to 1 (RenderEngine_init), cleared to 0, and compared != 0 - u8/s8 are codegen-identical here, u8 kept */

/* real body at 0x80132290 - see game/SetChannelMtx.c: `colorPtr` is
 * actually a full Mtx44, not a color. Declared in game/SetChannelMtx.h. */

/**
 * @note Address: 0x8013338C
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the render state's windingFlipped byte to 0 or 1 and, when it
 * changes, re-applies the cull mode so the front/back swap takes effect.
 * Any other value is ignored.
 */
void SetWindingFlipped(s32 flipped) {
    if (g_renderState.windingFlipped != flipped) {
        switch (flipped) {
        case 0:
            SetRenderOption(RENDER_OPTION_CULL_MODE, g_renderState.cullModeValue);
            g_renderState.windingFlipped = (u8) flipped;
            break;
        case 1:
            g_renderState.windingFlipped = (u8) flipped;
            SetRenderOption(RENDER_OPTION_CULL_MODE, g_renderState.cullModeValue);
            break;
        }
    }
}

/**
 * @note Address: 0x8013340C
 * @note Size: 0x350
 * @note Match: 100.00% (fuzzy)
 *
 * Reads back the value SetRenderOption last stored for `code` into
 * `value`. Returns TRUE for a code SetRenderOption accepts (some of
 * which have nothing to read back), FALSE otherwise.
 *
 * TRUE 100% Matching. The tevColorCache/tevKColorCache reads needed a
 * raw `(u8 *) rs + index*4 + offset` cast instead of a real
 * `rs->tevColorCache[index]` array subscript - retail computes
 * `index*4 + fieldOffset` as one combined value THEN indexes off the
 * base (`addi`+`lwzx`), where the struct subscript form computes
 * `rs + fieldOffset` as a pointer first and loads with an immediate
 * offset off THAT (`add`+`lwz`) - same final address, different
 * instruction shape. The struct-typed writes in SetRenderOption
 * (this file's own sibling) already match using the normal subscript
 * form, so only these 2 read sites needed it.
 */
BOOL GetRenderOption(RenderOptionCode code, s32 *value) {
    RenderState *rs = &g_renderState;
    s32 tevColorIndex;
    s32 tevKColorIndex;

    switch (code) {
    case RENDER_OPTION_Z_COMPARE_ENABLE:
        *value = rs->zCompareEnable;
        break;
    case RENDER_OPTION_Z_UPDATE_ENABLE:
        *value = rs->zUpdateEnable;
        break;
    case RENDER_OPTION_Z_COMPARE_FUNC:
        *value = rs->zCompareFunc;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_ENABLE:
        *value = rs->alphaCompareEnable;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF0:
        *value = rs->alphaCompareRef0;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF1:
        *value = rs->alphaCompareRef1;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP0:
        *value = rs->alphaCompareComp0;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP1:
        *value = rs->alphaCompareComp1;
        break;
    case RENDER_OPTION_ALPHA_COMPARE_OP:
        *value = rs->alphaCompareOp;
        break;
    case RENDER_OPTION_Z_COMP_LOC:
        *value = rs->zCompLoc;
        break;
    case RENDER_OPTION_CULL_MODE:
        *value = rs->cullModeValue;
        break;
    case RENDER_OPTION_BLEND_ENABLE:
        *value = rs->blendEnable;
        break;
    case RENDER_OPTION_BLEND_TYPE:
        if (rs->blendType == 2) {
            *value = (rs->blendLogicOp << 8) | 2;
        } else {
            *value = rs->blendType;
        }
        break;
    case RENDER_OPTION_BLEND_SRC_FACTOR:
        *value = rs->blendSrcFactor;
        break;
    case RENDER_OPTION_BLEND_DST_FACTOR:
        *value = rs->blendDstFactor;
        break;
    case RENDER_OPTION_LIGHTING_ENABLED:
        *value = rs->lightingEnabled;
        break;
    case RENDER_OPTION_DITHER_ENABLE:
        *value = rs->ditherEnable;
        break;
    case RENDER_OPTION_0x1D:
        *value = rs->unk6B7;
        break;
    case RENDER_OPTION_FOG_ENABLE_ALIAS:
    case RENDER_OPTION_FOG_ENABLE:
        *value = rs->fogEnable;
        break;
    case RENDER_OPTION_FOG_COLOR:
        *value = rs->fogColor;
        break;
    case RENDER_OPTION_FOG_TYPE:
    case RENDER_OPTION_FOG_TYPE_ALIAS:
        *value = rs->fogType;
        break;
    case RENDER_OPTION_FOG_START_Z:
        *value = *(s32 *) &rs->fogStartZ;
        break;
    case RENDER_OPTION_FOG_END_Z:
        *value = *(s32 *) &rs->fogEndZ;
        break;
    case RENDER_OPTION_FOG_NEAR_Z:
        *value = *(s32 *) &rs->fogNearZ;
        break;
    case RENDER_OPTION_FOG_FAR_Z:
        *value = *(s32 *) &rs->fogFarZ;
        break;
    case RENDER_OPTION_DEPTH_BIAS:
        *value = rs->depthBiasRaw;
        break;
    case RENDER_OPTION_0x8B:
        *value = rs->unk6AC;
        break;
    case RENDER_OPTION_COLOR_ALPHA_UPDATE:
        *value = rs->colorAlphaUpdate;
        break;
    case RENDER_OPTION_TEV_COLOR0_ALIAS:
        *value = rs->tevColorCache[0];
        break;
    case RENDER_OPTION_TEV_COLOR0:
    case RENDER_OPTION_TEV_COLOR1:
    case RENDER_OPTION_TEV_COLOR2:
    case RENDER_OPTION_TEV_COLOR3:
        tevColorIndex = code - RENDER_OPTION_TEV_COLOR0;
        *value = *(u32 *) ((u8 *) rs + tevColorIndex * 4 + 0xaf4);
        break;
    case RENDER_OPTION_TEV_KCOLOR0:
    case RENDER_OPTION_TEV_KCOLOR1:
    case RENDER_OPTION_TEV_KCOLOR2:
    case RENDER_OPTION_TEV_KCOLOR3:
        tevKColorIndex = code - RENDER_OPTION_TEV_KCOLOR0;
        *value = *(u32 *) ((u8 *) rs + tevKColorIndex * 4 + 0xb04);
        break;
    case RENDER_OPTION_SCISSOR_OFFSET:
        *value = (rs->scissorOffsetY << 16) | (rs->scissorOffsetX & 0xFFFF);
        break;
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case RENDER_OPTION_CLIP_MODE:
    case RENDER_OPTION_NOP:
    case 0xA1:
    case 0xA2:
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

/**
 * @note Address: 0x8013375C
 * @note Size: 0x6B8
 * @note Match: 48.28% (fuzzy)
 *
 * Retail's real source IS a plain `switch (arg0)` over every value in the
 * RenderOptionCode enum below (found 2026-09-05: the full set of case
 * values this function actually distinguishes is EXACTLY the enum, no
 * more no less) - MWCC -O4 lowers this specific sparse switch to a full
 * cmpwi/beq/bge binary-search branch chain, not a jump table, confirmed
 * instruction-by-instruction against ground-truth disasm
 * (build/GKREB2/asm/game/RenderPipelineState.s / the real retail DOL). An
 * earlier draft of this function hand-wrote that exact branch chain as
 * nested if/else (claiming a real switch caused MWCC to jump-table
 * instead) - that claim was never actually re-tested after other bugs
 * were fixed and turned out to be backwards: writing this as a genuine
 * switch is what makes MWCC place case bodies out-of-line after the
 * comparison run, matching retail's real STRUCTURE (comparisons bunched
 * up front, every case body deferred to later in the function) - the
 * nested-if/else version placed the `==` branch's body INLINE right after
 * its own compare instead, a structurally different (and wrong) shape.
 *
 * KNOWN REMAINING GAP, not yet closed: MWCC's specific choice of binary-
 * search PIVOT VALUES for this switch (which case value it tests first,
 * second, etc.) does not yet match retail's real pivot sequence (retail's
 * root test is `arg0==0x3C`; this file's compile currently roots on
 * `arg0==0x30`) even though the exact SET of 43 case values is confirmed
 * identical (cross-checked against a from-scratch enumeration of the real
 * RenderOptionCode enum, twice). Empirically isolated via 2 standalone
 * test switches (same 43 case values, compiled with the same real
 * mwcceppc flags, outside this file): an isolated switch with uniform
 * dummy bodies (`g = N;` per case) picks yet a THIRD different root pivot
 * (0x88) regardless of whether the switch expression is typed as plain
 * `s32` or the real `RenderOptionCode` enum - proving MWCC's pivot choice
 * for a sparse switch is sensitive to the actual CASE BODIES' relative
 * compiled size/weight, not purely to the sorted case-value list. Closing
 * this fully would require this function's per-case C bodies to already
 * individually compile to the exact same size retail's real bodies did -
 * a chicken-and-egg problem, since case body correctness was verified
 * field-by-field against ground truth (dirty-bit values, struct offsets)
 * but each case's own remaining register-allocation residuals still
 * shift its compiled size slightly. Left as an open lead for whoever next
 * pushes on this function - each case's own OWN diff should be inspected
 * individually now that the overall dispatch shape is finally correct.
 *
 * THREE REAL STRUCTURAL BUGS fixed here (found 2026-09-05 by comparing
 * against real ground-truth disasm word-for-word - this function was
 * previously at ~47% fuzzy match, by far the worst in the file):
 *
 * 1. `depthBiasFloat` (RENDER_OPTION_DEPTH_BIAS's (f32)(u8)arg1 term) was
 *    computed UNCONDITIONALLY at function entry - real disasm has NO
 *    float instructions anywhere near the prologue; the u8->f32 magic-
 *    double conversion only appears once, inline, inside the
 *    RENDER_OPTION_DEPTH_BIAS case itself (0x80133c68 in retail). The
 *    unconditional top-of-function computation fabricated an entire extra
 *    lfd/lis/stw sequence before the very first branch, corrupting every
 *    single instruction address/scheduling decision for the rest of the
 *    function - the single largest contributor to this function's low
 *    match. An earlier comment claimed this was permuter-confirmed to
 *    help scheduling; that claim was never re-checked against real disasm
 *    and was simply wrong.
 *
 * 2. RENDER_OPTION_FOG_START_Z/FOG_END_Z/FOG_NEAR_Z/FOG_FAR_Z's arg1 is
 *    NOT a plain integer that needs numeric int->float conversion - the
 *    caller already packs the float's raw bits into arg1 (confirmed both
 *    by retail's disasm, which does a plain `lfs` load directly from
 *    arg1's stack copy with no conversion instructions at all, AND by
 *    game/SetupActorFogCurveParams.c's own real call sites,
 *    `SetRenderOption(RENDER_OPTION_FOG_NEAR_Z, M2C_FIELD(actor, u32*,
 *    0x168))` - reading a u32 through a pointer, not converting a float).
 *    `(f32) sp8` (numeric conversion) was wrong; the fix is a bit
 *    reinterpretation of sp8's own stack slot, `*(f32*)&sp8` - which also
 *    requires `sp8` to have a real, address-taken stack slot (matching
 *    retail's own `stw r4,8(r1)` then `lfs ...,8(r1)` shape) rather than
 *    living only in a register.
 *
 * 3. The whole dispatch was hand-written as nested if/else instead of the
 *    real `switch` - see this comment's own opening paragraph. */
s32 SetRenderOption(RenderOptionCode code, u32 value) {
    /* Materialized once and kept live across every case, as retail does;
     * re-deriving `&g_renderState` per access re-emits lis/addi per case. */
    RenderState *rs = &g_renderState;
    /* sp8 is arg1's mutable working copy - only RENDER_OPTION_CULL_MODE
     * (which swaps it) and RENDER_OPTION_SCISSOR_OFFSET's high-16-bits store (see
     * that case's own comment) ever read a different value from arg1
     * itself; every other case's compare/store uses whichever of the two
     * retail's own real disasm reads at that exact point (this matters
     * for byte-match, not just readability). Also reinterpreted as
     * raw float bits (`*(f32*)&sp8`) by the 4 fog-Z cases - see this
     * function's own top comment, bug #2. */
    u32 sp8;
    s32 colorAlphaChanged; /* RENDER_OPTION_COLOR_ALPHA_UPDATE's old^new changed-bits mask */
    s32 tevColorIndex;     /* RENDER_OPTION_TEV_COLOR0..3's (arg0 - 0x104) */
    s32 tevKColorIndex;    /* RENDER_OPTION_TEV_KCOLOR0..3's (arg0 - 0x10B) */

    sp8 = value;

    switch (code) {
    case RENDER_OPTION_Z_COMPARE_ENABLE:
        if (rs->zCompareEnable != (u8) value) {
            rs->zCompareEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_Z_UPDATE_ENABLE:
        if (rs->zUpdateEnable != (u8) value) {
            rs->zUpdateEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_ENABLE:
        if (rs->alphaCompareEnable != (u8) value) {
            rs->alphaCompareEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_BLEND_SRC_FACTOR:
        if (rs->blendSrcFactor != (u8) value) {
            rs->blendSrcFactor = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_BLEND_DST_FACTOR:
        if (rs->blendDstFactor != (u8) value) {
            rs->blendDstFactor = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_0x15:
        /* real, empty RenderOptionCode - no-op */
        break;
    case RENDER_OPTION_CULL_MODE:
        /* A flipped winding swaps which GXCullMode literal means front vs back. */
        if (rs->windingFlipped == 1) {
            switch ((s32) value) {
            case GX_CULL_FRONT:
                sp8 = GX_CULL_BACK;
                break;
            case GX_CULL_BACK:
                sp8 = GX_CULL_FRONT;
                break;
            }
        }
        if (rs->cullModeValue != (u8) sp8) {
            rs->cullModeValue = (u8) sp8;
            rs->pendingRenderFlags |= RENDER_DIRTY_CULL_MODE;
        }
        break;
    case RENDER_OPTION_Z_COMPARE_FUNC:
        if (rs->zCompareFunc != (u8) value) {
            rs->zCompareFunc = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF0:
        if (rs->alphaCompareRef0 != (u8) value) {
            rs->alphaCompareRef0 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP0:
        if (rs->alphaCompareComp0 != (u8) value) {
            rs->alphaCompareComp0 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_DITHER_ENABLE:
        if (rs->ditherEnable != (u8) value) {
            GXSetDither((u8) value);
            rs->ditherEnable = (u8) sp8;
        }
        break;
    case RENDER_OPTION_BLEND_ENABLE:
        if (rs->blendEnable != (u8) value) {
            rs->blendEnable = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_FOG_ENABLE_ALIAS:
        if (rs->fogEnable != (u8) sp8) {
            rs->fogEnable = (u8) sp8;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_0x1D:
        rs->unk6B7 = (s8) value;
        break;
    case RENDER_OPTION_FOG_COLOR:
        if (rs->fogColor != value) {
            rs->fogColor = value;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_TYPE:
        if (rs->fogType != (u8) sp8) {
            rs->fogType = (u8) sp8;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_START_Z: {
        f32 float0x24 = *(f32*)&sp8;
        if (rs->fogStartZ != float0x24) {
            rs->fogStartZ = float0x24;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_FOG_END_Z: {
        f32 float0x25 = *(f32*)&sp8;
        if (rs->fogEndZ != float0x25) {
            rs->fogEndZ = float0x25;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_DEPTH_BIAS:
        if (rs->depthBiasRaw != (u8) value) {
            f32 depthBiasFloat = (f32) (u8) value;
            rs->depthBiasRaw = (u8) value;
            rs->dirtyChannelMask |= 4;
            rs->chanMtx[3][2][2] = rs->unk1C4 + depthBiasFloat;
        }
        break;
    case RENDER_OPTION_FOG_ENABLE:
        if (rs->fogEnable != (u8) sp8) {
            rs->fogEnable = (u8) sp8;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_TEV_COLOR0_ALIAS:
        if (rs->tevColorCache[0] != value) {
            rs->tevColorCache[0] = value;
            rs->pendingRenderFlags |= RENDER_DIRTY_TEV_COLOR0;
        }
        break;
    case RENDER_OPTION_CLIP_MODE:
        if (rs->clipModeValue != (u8) value) {
            rs->clipModeValue = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_CLIP_MODE;
        }
        break;
    case RENDER_OPTION_LIGHTING_ENABLED:
        if (rs->lightingEnabled != (u8) value) {
            rs->lightingEnabled = (u8) value;
            rs->lightMaskDirty = rs->lightRequestMask;
        }
        break;
    case RENDER_OPTION_0x8B:
        if (rs->unk6AC != value) {
            rs->unk6AC = value;
        }
        break;
    case RENDER_OPTION_FOG_TYPE_ALIAS:
        if (rs->fogType != (u8) sp8) {
            rs->fogType = (u8) sp8;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_NOP:
        /* real, empty RenderOptionCode - no-op */
        break;
    case RENDER_OPTION_COLOR_ALPHA_UPDATE:
        if (rs->colorAlphaUpdate != (u8) value) {
            colorAlphaChanged = rs->colorAlphaUpdate ^ (u8) value;
            if (colorAlphaChanged & 7) {
                GXSetColorUpdate((value & 7) != 0);
            }
            if (colorAlphaChanged & 8) {
                GXSetAlphaUpdate((sp8 >> 3) & 1);
            }
            rs->colorAlphaUpdate = (u8) sp8;
        }
        break;
    case RENDER_OPTION_BLEND_TYPE:
        if (rs->blendType != (u8) value) {
            if ((u8) value == 2) {
                rs->blendType = 2;
                rs->blendLogicOp = (u8) (value >> 8);
            } else {
                rs->blendType = (u8) value;
            }
            rs->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_OP:
        if (rs->alphaCompareOp != (u8) value) {
            rs->alphaCompareOp = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF1:
        if (rs->alphaCompareRef1 != (u8) value) {
            rs->alphaCompareRef1 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP1:
        if (rs->alphaCompareComp1 != (u8) value) {
            rs->alphaCompareComp1 = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_Z_COMP_LOC:
        if (rs->zCompLoc != (u8) value) {
            rs->zCompLoc = (u8) value;
            rs->pendingRenderFlags |= RENDER_DIRTY_Z_COMP_LOC;
        }
        break;
    case RENDER_OPTION_TEV_COLOR0:
    case RENDER_OPTION_TEV_COLOR1:
    case RENDER_OPTION_TEV_COLOR2:
    case RENDER_OPTION_TEV_COLOR3:
        tevColorIndex = code - 0x104;
        if (rs->tevColorCache[tevColorIndex] != value) {
            rs->tevColorCache[tevColorIndex] = value;
            rs->pendingRenderFlags |= (RENDER_DIRTY_TEV_COLOR0 << tevColorIndex);
        }
        break;
    case RENDER_OPTION_FOG_NEAR_Z: {
        f32 float0x108 = *(f32*)&sp8;
        if (rs->fogNearZ != float0x108) {
            rs->fogNearZ = float0x108;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_FOG_FAR_Z: {
        f32 fogFarZ = *(f32*)&sp8;
        if (rs->fogFarZ != fogFarZ) {
            rs->fogFarZ = fogFarZ;
            rs->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_SCISSOR_OFFSET:
        if (rs->scissorOffsetX != (s16) value || rs->scissorOffsetY != (s16) ((s32) value >> 0x10)) {
            rs->scissorOffsetX = (s16) value;
            rs->scissorOffsetY = (s16) ((s32) sp8 >> 0x10);
            rs->pendingRenderFlags |= RENDER_DIRTY_SCISSOR_OFFSET;
        }
        break;
    case RENDER_OPTION_TEV_KCOLOR0:
    case RENDER_OPTION_TEV_KCOLOR1:
    case RENDER_OPTION_TEV_KCOLOR2:
    case RENDER_OPTION_TEV_KCOLOR3:
        tevKColorIndex = code - 0x10B;
        if (rs->tevKColorCache[tevKColorIndex] != value) {
            rs->tevKColorCache[tevKColorIndex] = value;
            rs->pendingRenderFlags |= (RENDER_DIRTY_TEV_KCOLOR0 << tevKColorIndex);
        }
        break;
    }
    return 0;
}

/**
 * @note Address: 0x8013443C
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * Updates g_renderState's clearMode/clearColor/clearZValue fields
 * (clearMode gets bit 0x80 OR'd in) if any of the 3 computed values
 * differ from what's already cached - `clearZValue` is `16777215.0f * b`
 * truncated to u32.
 */
void SetCopyClearParams(u32 clearMode, f32 b, s32 c) {
    u32 scaled = (u32) (16777215.0f * b);
    if (g_renderState.clearMode != clearMode || g_renderState.clearColor != (u32) c || g_renderState.clearZValue != scaled) {
        g_renderState.clearMode = (u8) (clearMode | CLEAR_PARAM_DIRTY);
        g_renderState.clearColor = (u32) c;
        g_renderState.clearZValue = scaled;
    }
}

/**
 * @note Address: 0x80134124
 * @note Size: 0x318
 * @note Match: 100.00% (fuzzy)
 *
 * Resets g_renderState to the per-frame defaults every game state starts
 * drawing from: Z compare/update on, back-face culling, blending and alpha
 * compare off, all four channels cleared, all 16 TEV stages back to the
 * pass-through presets, indirect stages and matrices cleared, and any
 * texture matrix marked in unk6EB reset to identity. Clears a winding flip
 * (reapplying the cull mode) and forces the next light and stage-count
 * flushes. Always returns 1.
 */
s32 ResetRenderState(void) {
    RenderState *rs = &g_renderState;
    s32 i;

    if ((s8) lbl_8029C881 != 0) {
        GXSetDrawSync(0xFEEB);
        GXClearGPMetric();
    }
    rs->dirtyChannelMask |= 0x20;
    rs->lightMaskDirty = 0;
    rs->appliedLightMask = 0xFF;
    rs->orthoNear = 0.0f;
    rs->depthBiasRaw = 0;
    rs->vtxDescDirtyMask = 0;
    rs->numIndStages = 0xFF;
    rs->numTevStages = 0xFF;
    rs->cachedTextureId = 0xFFFF;
    rs->drawItemList = 0;
    SetWindingFlipped(0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, 3);
    SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_OP, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP1, 7);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF1, 0);
    SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
    SetChannelParams(0, 0x7F, 0, 0, 0, 0, 0, 0, 0);
    SetChannelParams(1, 0x7F, 0, 0, 0, 0, 0, 0, 0);
    SetChannelParams(2, 0x7F, 0, 0, 0, 0, 0, 0, 0);
    SetChannelParams(3, 0x7F, 0, 0, 0, 0, 0, 0, 0);

    for (i = 0; i < 0x10; i++) {
        TevStageRecord *stage;
        u8 flag;

        MaybeSetSlotOption(i, SLOT_OPTION_COLOR_PRESET, 1);
        MaybeSetSlotOption(i, SLOT_OPTION_ALPHA_PRESET, 1);
        MaybeSetSlotOption(i, SLOT_OPTION_K_COLOR_SEL, 0xC);
        MaybeSetSlotOption(i, SLOT_OPTION_K_ALPHA_SEL, 0x1C);

        stage = &g_renderState.tevStages[i];
        flag = stage->indMaskB;
        if (flag != 0) {
            stage->indMaskA = flag;
            stage->indMaskB = 0;
        }
    }

    rs->indTexOrder[0].texCoord = 0xFF;
    rs->indTexOrder[1].texCoord = 0xFF;
    rs->indTexOrder[2].texCoord = 0xFF;
    rs->indTexOrder[3].texCoord = 0xFF;
    rs->appliedIndStageMask = 0;
    rs->indMtxDirtyMask = 0;
    memset(rs->indMtx, 0, sizeof(rs->indMtx));

    if (rs->unk6EB != 0) {
        for (i = 0; i < 0x10; i++) {
            if (rs->unk6EB & (1 << i)) {
                SetChannelMtx(i + 6, lbl_8025EC40);
                SetChannelMtx(i + 0x10, lbl_8025EC40);
            }
        }
        rs->unk6EB = 0;
    }
    rs->unk6EC = 0;
    GXSetNumChans(0);
    return 1;
}

/**
 * @note Address: 0x80133EDC
 * @note Size: 0xE8
 * @note Match: 100.00% (fuzzy)
 *
 * Pure render-state setup (lighting channels, blend/Z render options, and
 * the orthographic projection matrix for the message box's viewport)
 * called right before the real per-line drawing (DrawTextLine) in
 * main.c - issues zero GX draw calls itself (no GXBegin/End, no vertex
 * writes).
 */
void SetTextRenderState(void) {
    AlignedMtx44 box;

    SetChannelMtx(0, lbl_8025EC40);
    SetChannelMtx(1, lbl_8025EC40);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetChannelParams(0, 0x1F, 0, 0, 0, 0, 0);
    SetChannelParams(2, 0x1F, 0, 0, 0, 0, 0);
    BuildOrthoMtx44(box.m, g_renderState.viewportY, g_renderState.viewportY + g_renderState.viewportHeight,
               g_renderState.viewportX, g_renderState.viewportX + g_renderState.viewportWidth, 0.0f, 10000.0f);
    SetChannelMtx(2, box.m);
}

/**
 * @note Address: 0x80133E14
 * @note Size: 0x94
 * @note Match: 100.00% (fuzzy)
 *
 * A generic frame-buffer swap + vsync wait, not message-box specific.
 * Called once per real frame from MainLoop/RunBootSequence, cycling
 * xfbList[]/xfbCount/xfbIndex/curXfb (see their own struct comments).
 */
void SwapFrameBuffer(void) {
    VISetNextFrameBuffer((void*) g_renderState.curXfb);
    if ((s8) g_pendingUnblack != 0) {
        VISetBlack(FALSE);
        g_pendingUnblack = 0;
    }
    VIFlush();
    VIWaitForRetrace();

    {
        s32 *xfbList;
        s32 next = g_renderState.xfbIndex + 1;
        if (next >= (s32) g_renderState.xfbCount) {
            next = 0;
        }
        xfbList = g_renderState.xfbList;
        g_renderState.curXfb = xfbList[next];
        g_renderState.xfbIndex = (u8) next;
    }
}

/**
 * @note Address: 0x80133EA8
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Re-enables Z compare and lighting via SetRenderOption.
 */
void RestoreRenderState(void) {
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}

/**
 * @note Address: 0x80133FC4
 * @note Size: 0x160
 * @note Match: 100.00% (fuzzy)
 *
 * Finishes a frame's copy-to-XFB: if the pending "clear" bit is set,
 * clears it and applies the cached clear color/depth via
 * GXSetCopyClear. Re-applies Z compare/update render options, and if the
 * render-flags dirty bit for Z state is set, sets the real GX Z mode
 * (GXSetZMode) accordingly. Sets the disp-copy Y-scale factor from the
 * EFB/XFB height ratio. If a texture-copy box (texCopyBox) is set, copies
 * to that texture via GXSetTexCopySrc/GXSetTexCopyDst/GXCopyTex instead
 * of the framebuffer; otherwise copies to the display framebuffer via
 * GXCopyDisp and calls GXDrawDone.
 */
void FinishFrameCopy(void) {
    BoxDims* box;

    if ((s8) lbl_8029C881 != 0) {
        return;
    }

    if (g_renderState.clearMode & 0x80) {
        g_renderState.clearMode &= 0x7F;
        GXSetCopyClear(*(GXColor*)&g_renderState.clearColor, g_renderState.clearZValue);
    }
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (g_renderState.clearMode >> 1) & 1);

    if (g_renderState.pendingRenderFlags & RENDER_DIRTY_Z_MODE) {
        if (g_renderState.zCompareEnable == 0) {
            GXSetZMode(GX_FALSE, GX_ALWAYS, g_renderState.zUpdateEnable);
        } else {
            GXSetZMode(GX_TRUE, g_renderState.zCompareFunc, g_renderState.zUpdateEnable);
        }
        g_renderState.pendingRenderFlags &= ~RENDER_DIRTY_Z_MODE;
    }

    GXSetDispCopyYScale(GXGetYScaleFactor(g_renderState.renderMode.efbHeight, g_renderState.renderMode.xfbHeight));

    box = (BoxDims*) g_renderState.texCopyBox;
    if (box != NULL) {
        GXSetTexCopySrc(0, 0, box->width, box->height);
        GXSetTexCopyDst(box->width, box->height, box->format, 0);
        GXCopyTex((void *)box->texturePtr, g_renderState.clearMode != 0);
        return;
    }
    GXCopyDisp((void *)g_renderState.curXfb, g_renderState.clearMode != 0);
    GXDrawDone();
}

/* real global, size 0x1420 - shared render/message-channel state blob (see
 * kero_message_channel_params memory: also holds SetChannelParams'
 * per-channel records far past the offsets used here). Layout confirmed by
 * this function's own disasm:
 *   0x140  void*  gpFifoBuffer          (GameHeapAlloc'd, 0x40000 bytes)
 *   0x144  s32    gxFifoObj             (GXInit's return value)
 *   0x148  GXRenderModeObj          (real render-mode data, adjusted
 *                                        for overscan - 0x3C bytes)
 *   0x184  onward                       RenderState (include/game/
 *                                        RenderPipelineState.h) - xfbList/
 *                                        curXfb/xfbCount/xfbIndex/
 *                                        wideScreen/viewport fields/
 *                                        dirtyChannelMask, all confirmed
 *                                        via this function's own disasm
 *                                        and reconciled against that
 *                                        struct's other confirming files
 *                                        (game/RenderPipelineState.c's
 *                                        SwapFrameBuffer in
 *                                        particular - this function's
 *                                        own earlier-pass names
 *                                        "activeFramebuffer"/
 *                                        "framebuffersReady" for the
 *                                        same 2 fields are stale, kept
 *                                        only in history/commit logs).
 * The 0x140-0x184 span (GP FIFO / GXInit / render-mode data) stays a raw
 * offset cast - genuinely separate GX-init-only data, never touched by
 * RenderState's other confirming files, so not part of that struct. */

/* render-mode data objects: same real globals GXInit.c's __GXInitGX selects
 * between (see its own comment for how the names/addresses were confirmed).
 * Declared in GXFrameBuf.h. */

extern s8 g_videoInitialized;
extern u8 g_pendingUnblack;


/* Both viewport-rect copies below are raw 32-bit word copies (6 contiguous
 * f32 fields = 24 bytes), not per-field f32 assignments and not a real
 * memcpy() call - confirmed via real disasm, which moves each field with
 * plain lwz/stw (integer load/store) rather than lfs/stfs (a genuine
 * per-field float assignment) or a `bl memcpy` (this project's compiler
 * config doesn't inline a 24-byte memcpy - it just calls the real libc
 * function, which retail's disasm does not do here). */
typedef struct ViewportWords {
    u32 w[6];
} ViewportWords;

/**
 * @note Address: 0x801344C0
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Copies the 6-word viewport rect (viewportX and the 5 fields
 * immediately following it in RenderState) out to `dst`.
 */
void GetViewportRect(f32 *dst) {
    RenderState *rs = &g_renderState;

    *(ViewportWords *) dst = *(ViewportWords *) &rs->viewportX;
}

/**
 * @note Address: 0x801344FC
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Copies the 6-word `rect` into RenderState's viewport fields. If
 * `apply` is set, immediately applies it via GXSetViewport; otherwise
 * just marks the render state dirty (bit 0x20) for a later flush.
 */
void SetViewportRect(f32 *rect, s32 apply) {
    RenderState *rs = &g_renderState;

    *(ViewportWords *) &rs->viewportX = *(ViewportWords *) rect;

    if (apply) {
        GXSetViewport(rect[0], rect[1], rect[2], rect[3], rect[4], rect[5]);
    } else {
        rs->dirtyChannelMask |= 0x20;
    }
}

/**
 * @note Address: 0x80134584
 * @note Size: 0x544
 * @note Match: 83.74% (fuzzy)
 *
 * Real confirmed name (was the placeholder "InitVideo") - an OSPanic call
 * inside embeds its own real file+function name verbatim ("render.c",
 * "RenderEngine_init: invalid TV format\n"). One-shot GX/VI video init:
 * guarded by g_videoInitialized so it only ever runs once, allocates the
 * GP FIFO + double-buffered framebuffers out of the game heap, selects a
 * real SDK render-mode table by TV format, adjusts it for overscan, and
 * runs the standard GX display-copy/viewport/scissor setup before showing
 * the first frame.
 *
 * BYTE-LEVEL PASS (2026-09-05, via tools/elfutil.py diff_symbol/
 * raw_bytes_match against the real extracted object - the first one this
 * function has ever had): fuzzy match 65.1% -> 83.7%, raw_bytes_match diff
 * count 310 -> 149 words, real/ours length gap 100 -> 16 bytes. Concrete
 * fixes landed along the way:
 *   - g_videoInitialized is signed (s8) - real disasm sign-extends it
 *     (`extsb.`) rather than zero-extending, for the init-guard check.
 *   - No `oldFbCount` local - real re-reads rs->xfbCount fresh as the
 *     xfbList-clear loop's own bound each iteration instead of hoisting it.
 *   - `base`/`rs` are NOT computed eagerly at function entry - real only
 *     materializes g_renderState's address the first time it's actually
 *     needed (right after the g_videoInitialized early-return check, and
 *     again fresh at several later points) rather than caching it in one
 *     register across the whole function; most single-use raw casts below
 *     reference the global directly rather than through a hoisted `base`.
 *   - The xfbList null check compares as a pointer (`(void*)*fb != NULL`,
 *     -> cmplwi) not a signed int (`*fb != 0` -> cmpwi).
 *   - REAL BUG (was gated on rm->field_rendering): the pixel-format
 *     selection actually reads rm->aa (absolute offset 0x161, not 0x160) -
 *     confirmed via pikmin2's JFWDisplay::preGX, which picks the same
 *     GX_PF_RGB565_Z16/GX_PF_RGB8_Z24 pair by `isAntiAliasing()`.
 *   - REAL BUG: the clear-state guard compared rs->clearZValue against
 *     0x00FEFFFF but the assignment 3 lines below sets it to 0x00FFFFFF -
 *     the guard's constant was simply wrong; fixed to match.
 *   - Both viewport-rect writes call this file's own SetViewportRect
 *     (rather than duplicating its 6 field writes + GXSetViewport call
 *     inline) - matches real disasm exactly for the first occurrence.
 *
 * Residual (149 mismatched words, all register/scheduling permutations,
 * no more identified logic differences): real disasm folds
 * rm (GXRenderModeObj*, = g_renderState+0x148) field reads through
 * whichever register already holds `rs` (rs+0x14c == rm->fbWidth, etc.)
 * at many call sites, and independently recomputes g_renderState's address
 * fresh (rather than reusing an already-live register) at several other
 * points (the GXCopyDisp/VISetNextFrameBuffer area, the final clearMode
 * check). This looks like a register-pressure-driven rematerialization
 * decision specific to MWCC's allocator for this exact 90-line function
 * shape; every plausible source restructuring tried here (deferring rm's
 * derivation to rs instead of a separate cast, folding vs. not folding)
 * shifted registers without closing the gap, and reproducing it exactly
 * would need either a shared RenderPipelineState.h change (nesting a real
 * GXRenderModeObj member into RenderState) or continued trial-and-
 * error - left as an honest open residual rather than force-fit further. */
void RenderEngine_init(void) {
    /* xfbList/curXfb/xfbCount/xfbIndex/wideScreen/viewport fields
     * below are RenderState's own confirmed fields (see this file's top
     * comment) - accessed via a local RenderState* cast, not a global
     * retype, matching this project's established convention for reusing
     * RenderState from a file that doesn't declare g_renderState itself as
     * that type (see kero_message_channel_params memory on why the GLOBAL
     * stays u8[0x1420] everywhere). Deliberately re-cast from the global
     * at each of the few points below rather than threaded through one
     * hoisted variable - matches retail's own disasm, which recomputes
     * g_renderState's SDA-relative address fresh at nearly every site
     * instead of pinning it in a nonvolatile register across calls. */
    RenderState *rs;
    GXRenderModeObj *srcMode;
    GXRenderModeObj palMode;
    GXRenderModeObj *rm;
    f32 rect[6];
    s32 fbSize;
    s32 i;

    if (g_videoInitialized) {
        return;
    }

    memset(&g_renderState, 0, sizeof(g_renderState));
    g_renderState.gpFifoBuffer = GameHeapAlloc(0x40000);
    g_renderState.gxFifo = GXInit(g_renderState.gpFifoBuffer, 0x40000);

    switch (VIGetTvFormat()) {
    case 0: /* VI_NTSC */
        srcMode = &GXNtsc480IntDf;
        break;
    case 1: /* VI_PAL */
    case 5: /* VI_EURGB60 */
        palMode = GXPal528IntDf;
        palMode.efbHeight = 0x1E0;
        srcMode = &palMode;
        break;
    case 2: /* VI_MPAL */
        srcMode = &GXMpal480IntDf;
        break;
    default:
        OSPanic("render.c", 0xC8, "RenderEngine_init: invalid TV format\n");
        return;
    }

    rs = &g_renderState;
    for (i = 0; i < rs->xfbCount; i++) {
        s32 *fb = &rs->xfbList[i];
        if ((void *) *fb != NULL) {
            GameHeapFree((void *) *fb);
        }
        *fb = 0;
    }
    rs->xfbIndex = 0;
    rs->curXfb = 0;

    rm = &g_renderState.renderMode;
    GXAdjustForOverscan(srcMode, rm, 0, 0);
    rs->xfbCount = 2;

    fbSize = ((rm->fbWidth + 0xF) & 0xFFF0) * rm->xfbHeight * 2;
    for (i = 0; i < rs->xfbCount; i++) {
        rs->xfbList[i] = (s32) GameHeapAlloc(fbSize);
    }
    rs->xfbIndex = 1;
    rs->curXfb = rs->xfbList[1];

    VIConfigure(rm);

    /* Both viewport-rect writes below build a real stack rect[6] array and
     * hand it to this file's own SetViewportRect (apply=GX_TRUE)
     * rather than writing straight into RenderState's fields and
     * GXSetViewport's argument registers from freshly-computed values -
     * real disasm stages the 6 floats through stack slots and copies them
     * into RenderState with plain word copies (see SetViewportRect's
     * own comment), exactly like reading back a real rect[] array. */
    rect[0] = 0.0f;
    rect[1] = 0.0f;
    rect[2] = (f32) rm->fbWidth;
    rect[3] = (f32) rm->xfbHeight;
    rect[4] = 0.0f;
    rect[5] = 1.0f;
    SetViewportRect(rect, GX_TRUE);

    GXSetScissor(0, 0, rm->fbWidth, rm->efbHeight);
    GXGetYScaleFactor(rm->efbHeight, rm->xfbHeight);
    GXSetDispCopySrc(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetDispCopyDst(rm->fbWidth, rm->viHeight);
    GXSetCopyFilter(rm->aa, rm->sample_pattern, 1, rm->vfilter);

    /* widescreen re-adjust - re-reads rm->fbWidth/xfbHeight fresh (rather
     * than reusing the values above) since VIConfigure may have mutated
     * them in place; matches the real disasm's redundant-looking re-read. */
    if (rs->wideScreen) {
        rect[0] = 0.0f;
        rect[1] = 0.0f;
        rect[2] = (f32) rm->fbWidth;
        rect[3] = (f32) rm->xfbHeight;
        rect[4] = 0.0f;
        rect[5] = 1.0f;
        SetViewportRect(rect, GX_TRUE);
        GXSetDispCopyYScale(1.0f);
    }

    /* RESOLVED (was gated on the wrong field, rm->field_rendering): real
     * disasm reads absolute offset 0x161 here, i.e. rm->aa, not
     * rm->field_rendering (0x160) - confirmed both by the offset itself and
     * by pikmin2's own JFWDisplay::preGX, which selects the exact same pair
     * of pixel formats (GX_PF_RGB565_Z16 / GX_PF_RGB8_Z24, values 2/0) by
     * `isAntiAliasing()`, not a field-rendering flag. Pixel format codes 2/0
     * kept as the real raw values from disasm since GX_PF_* constants
     * haven't landed in the GX headers yet. */
    if (rm->aa) {
        GXSetPixelFmt(2, 0);
    } else {
        GXSetPixelFmt(0, 0);
    }

    GXCopyDisp((void *) rs->curXfb, GX_TRUE);
    GXSetDispCopyGamma(0);
    VISetNextFrameBuffer((void *) rs->xfbList[0]);
    rs->xfbIndex = 1;
    rs->curXfb = rs->xfbList[1];
    VIFlush();
    VIWaitForRetrace();
    if (rm->viTVmode & 1) {
        VIWaitForRetrace();
    }

    g_renderState.blendType = 1;
    memset(g_renderState.tevStages, 0xFF, sizeof(g_renderState.tevStages));
    memset(g_renderState.texGens, 0xFF, sizeof(g_renderState.texGens));
    for (i = 0; i < 2; i++) {
        TevStageRecord *rec = &g_renderState.tevStages[i * 8];
        rec[0].dirty = 0;
        rec[0].indMaskA = 0;
        rec[0].indMaskB = 0;
        rec[1].dirty = 0;
        rec[1].indMaskA = 0;
        rec[1].indMaskB = 0;
        rec[2].dirty = 0;
        rec[2].indMaskA = 0;
        rec[2].indMaskB = 0;
        rec[3].dirty = 0;
        rec[3].indMaskA = 0;
        rec[3].indMaskB = 0;
        rec[4].dirty = 0;
        rec[4].indMaskA = 0;
        rec[4].indMaskB = 0;
        rec[5].dirty = 0;
        rec[5].indMaskA = 0;
        rec[5].indMaskB = 0;
        rec[6].dirty = 0;
        rec[6].indMaskA = 0;
        rec[6].indMaskB = 0;
        rec[7].dirty = 0;
        rec[7].indMaskA = 0;
        rec[7].indMaskB = 0;
    }

    /* RESOLVED (was "copy-clear-color validation, real meaning
     * unconfirmed"): these 3 offsets are game/RenderPipelineState.c's own
     * RenderState.clearMode (+0x1CD)/clearColor (+0x19C)/clearZValue
     * (+0x1A0) - confirmed by direct offset arithmetic against that
     * struct (texCopyBox ends exactly at 0x19C). Resets the clear state
     * to black/far-Z defaults (clearMode=0x83 - bit7 "needs GXSetCopyClear
     * reapply" pending flag set, clearColor=0, clearZValue=0xFFFFFF) if
     * it isn't already at that combination - GXSetCopyClear itself is
     * issued later by FinishFrameCopy once the pending flag is
     * seen, not here. */
    if ((rs->clearMode != 3) || (rs->clearColor != 0) ||
        ((s32) rs->clearZValue != 0x00FFFFFF)) {
        rs->clearMode = 0x83;
        rs->clearColor = 0;
        rs->clearZValue = 0xFFFFFF;
    }

    g_pendingUnblack = 1;
    g_videoInitialized = 1;
}

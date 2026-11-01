#ifndef GAME_RENDERPIPELINE_H
#define GAME_RENDERPIPELINE_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/TexBindingCache.h"
#include "game/Font.h"
#include "game/RenderEngine.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/TevSlotOption.h"

struct TexBindingCache;

void SetReflectionCenter(Vec *center);
void FlushChannelState(void);

/* See src/game/RenderPipeline.c's own top comment for the full
 * pending-render-state field-by-field breakdown. */
void ClearVtxDesc(s32 fmt);

void SetVtxAttr(s32 fmt, s32 attr, GXAttrType type, GXCompCnt compCnt, GXCompType compType, u8 frac);
TexObjCacheEntry *SetTexObj(s32 slot, TexObjCacheEntry *texObj);
TexObjCacheEntry *SetTexObjByIndex(s32 slot, s32 texCacheIndex);
void SetDrawItemList(void *list);
/* A texture id meaning "none": BindTexture(NO_TEXTURE) unbinds. */
#define NO_TEXTURE (-1)

void BindTexture(s32 texId);
void ApplyDrawItemList(RenderState *rs, DrawItemList *list);
s32 BindDrawItemTexture(RenderState *rs, s32 itemIndex, DrawItemRecord *item, s32 texSlot, DrawItemList *list);
void SetChannelParams(s32 chan, u32 fieldMask, ...);
void ClearLights(void);
void SetLight(s32 index, LightDesc *desc);
void GetChannelMtx(s32 chan, Mtx44 out);
s32 SetChannelMtxMirrored(s32 chan, Mtx44 mtx, s32 mirrored);
s32 SetChannelMtx(s32 chan, Mtx44 mtx);
void SetTexObjCache(TexObjCache *cache);
void SetTexBindingCacheBase(struct TexBindingCache *base);

/* GX-mirroring TevStageRecord/TexCoordGenRecord setters; see src/game/TevStageSetters.c/SetTevSwapModeTable.c for the real
 * field layout and dirty-bit mechanism each one drives. */
void SetTexCoordGenCount(s32 count);

void SetTexCoordGenMtx(s32 slot, s32 mtx);
void DisableTexCoordGen(s32 slot, s32 compCode, s32 shapeCode, s32 value);
void SetTevSwapMode(s32 stage, s32 rasSwap, s32 texSwap);
void SetTevOrderChannel(s32 stage, s32 channel);
void SetTevOrder(s32 stage, s32 texCoord, s32 texMap, s32 channel);
void SetTevAlphaIn(s32 stage, s32 inA, s32 inB, s32 inC, s32 inD);
void SetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
void SetTevColorIn(s32 stage, s32 inA, s32 inB, s32 inC, s32 inD);
void SetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 outReg);
s32 SetSlotOption(s32 stageIndex, s32 code, u32 param);
void ApplyTevAlphaPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex);
void ApplyTevColorPreset(TevStageRecord *stage, s32 presetId, s32 stageIndex);
void SetTevSwapModeTable(s32 index, s32 red, s32 green, s32 blue, s32 alpha);
void SetWindingFlipped(s32 flipped);
BOOL GetRenderOption(RenderOptionCode code, s32 *value);
s32 SetRenderOption(RenderOptionCode code, u32 value);
void SwapFrameBuffer(void);
void RestoreRenderState(void);
void SetScreenRenderState(void);
void FinishFrameCopy(void);
s32 ResetRenderState(void);
void SetCopyClearParams(u32 clearMode, s32 color, f32 depth);
void GetViewportRect(ViewportRect *dst);
void SetViewportRect(ViewportRect *rect, s32 apply);
void RenderEngine_init(void);

/* Set at boot so the first frame copy is skipped; read and cleared by
 * FinishFrameCopy and ResetRenderState. Defined outside this unit. */
extern u8 g_skipFrameCopy;

#endif

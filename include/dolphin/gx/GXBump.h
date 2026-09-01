#ifndef _DOLPHIN_GXBUMP_H
#define _DOLPHIN_GXBUMP_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef f32 Mtx23[2][3];

void GXSetTevOp(s32 stage, s32 mode);
void GXSetTevIndirect(s32 tevStage, s32 texStage, s32 texFmt, s32 biasSel, s32 mtxId, s32 wrapS, s32 wrapT, u8 addPrev, u8 utcLod, s32 alphaSel);
void GXSetIndTexMtx(s32 id, Mtx23 mtx, s8 scaleExp);
void GXSetIndTexOrder(s32 stage, s32 coord, s32 map);
void GXSetNumIndStages(u8 num);
void GXSetIndTexCoordScale(s32 stage, s32 scaleS, s32 scaleT); /* real body not yet ported */
void GXSetTevDirect(s32 stage); /* real body not yet ported */
void __GXSetIndirectMask(u32 mask);
void __GXFlushTextureState(void);

#ifdef __cplusplus
}
#endif

#endif

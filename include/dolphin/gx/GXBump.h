#ifndef _DOLPHIN_GXBUMP_H
#define _DOLPHIN_GXBUMP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetTevOp(GXTevStageID stage, GXTevMode mode);
void GXSetTevIndirect(GXTevStageID tevStage, GXIndTexStageID indStage, GXIndTexFormat format, GXIndTexBiasSel bias, GXIndTexMtxID mtx, GXIndTexWrap sWrap, GXIndTexWrap tWrap, GXBool doAddPrev, GXBool isIndLOD, GXIndTexAlphaSel alpha);
void GXSetIndTexMtx(GXIndTexMtxID mtx, const Mtx23 offsets, s8 scale);
void GXSetIndTexOrder(GXIndTexStageID stage, GXTexCoordID texCoord, GXTexMapID texMap);
void GXSetNumIndStages(u8 num);
void GXSetIndTexCoordScale(GXIndTexStageID stage, GXIndTexScale sScale, GXIndTexScale tScale); /* real body not yet ported */
void GXSetTevDirect(GXTevStageID stage); /* real body not yet ported */
void __GXSetIndirectMask(u32 mask);
void __GXFlushTextureState(void);

#ifdef __cplusplus
}
#endif

#endif

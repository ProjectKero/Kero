#ifndef _DOLPHIN_GXMISC_H
#define _DOLPHIN_GXMISC_H

#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSContext.h>

#ifdef __cplusplus
extern "C" {
#endif

void __GXSetVAT(void);
void GXSetArray(GXAttr attr, void *base_ptr, u8 stride);
void GXInvalidateVtxCache(void);
void GXSetTexCoordGen2(GXTexCoordID slot, GXTexGenType compCode, GXTexGenSrc shapeCode, u32 value, GXBool arg4, u32 arg5);
void GXSetNumTexGens(u8 count);
void GXSetMisc(GXMiscToken token, u32 val);
void GXFlush(void);
void __GXAbort(void);
void GXAbortFrame(void);
void GXTokenInterruptHandler(__OSInterrupt interrupt, OSContext *context);
void GXFinishInterruptHandler(__OSInterrupt interrupt, OSContext *context);
void GXPokeAlphaMode(GXCompare func, u8 threshold);
void GXPokeAlphaRead(GXAlphaReadMode mode);
void GXPokeAlphaUpdate(GXBool doUpdate);
void GXPokeBlendMode(GXBlendMode mode, GXBlendFactor srcFactor, GXBlendFactor destFactor, GXLogicOp op);
void GXPokeColorUpdate(GXBool doUpdate);
void GXPokeDstAlpha(GXBool doEnable, u8 alpha);
void GXPokeDither(GXBool doDither);
void GXPokeZMode(GXBool doCompare, GXCompare func, GXBool doUpdate);
void __GXPEInit(void);

#ifdef __cplusplus
}
#endif

#endif

#ifndef _DOLPHIN_GXMISC_H
#define _DOLPHIN_GXMISC_H

#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSContext.h>

#ifdef __cplusplus
extern "C" {
#endif

void __GXSetVAT(void);
void GXSetArray(s32 attr, void *base_ptr, u8 stride);
void GXInvalidateVtxCache(void);
void GXSetTexCoordGen2(u32 slot, s32 compCode, u32 shapeCode, s32 value, s32 arg4, s32 arg5);
void GXSetNumTexGens(u8 count);
void GXSetMisc(s32 token, u32 val);
void GXFlush(void);
void __GXAbort(void);
void GXAbortFrame(void);
void GXTokenInterruptHandler(__OSInterrupt interrupt, OSContext *context);
void GXFinishInterruptHandler(__OSInterrupt interrupt, OSContext *context);
void GXPokeAlphaMode(s32 func, u8 threshold);
void GXPokeAlphaRead(s32 mode);
void GXPokeAlphaUpdate(u8 doUpdate);
void GXPokeBlendMode(s32 mode, s32 srcFactor, s32 destFactor, s32 op);
void GXPokeColorUpdate(u8 doUpdate);
void GXPokeDstAlpha(u8 doEnable, u8 alpha);
void GXPokeDither(u8 doDither);
void GXPokeZMode(u8 doCompare, s32 func, u8 doUpdate);
void __GXPEInit(void);

#ifdef __cplusplus
}
#endif

#endif

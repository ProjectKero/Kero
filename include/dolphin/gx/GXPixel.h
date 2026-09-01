#ifndef _DOLPHIN_GXPIXEL_H
#define _DOLPHIN_GXPIXEL_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetBlendMode(GXBlendMode type, GXBlendFactor srcFactor, GXBlendFactor dstFactor, GXLogicOp op);
void GXSetColorUpdate(GXBool updateEnable);
void GXSetAlphaUpdate(GXBool updateEnable);
void GXSetZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable);
void GXSetZCompLoc(GXBool beforeTex);
void GXSetPixelFmt(GXPixelFmt pixelFmt, GXZFmt16 zFmt);
void GXSetDither(GXBool dither);
void GXSetDstAlpha(GXBool enable, u8 alpha);
void GXSetFieldMask(GXBool enableEven, GXBool enableOdd); /* real SDK order is (doOddMask, doEvenMask) - see GXPixel_3.c's own comment */
void GXSetFieldMode(GXBool texLOD, GXBool adjustAR);
void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color); /* real body not yet ported */
void GXSetFogRangeAdj(GXBool enable, u16 center, GXFogAdjTable *table); /* real body not yet ported */

#ifdef __cplusplus
}
#endif

#endif

#ifndef _DOLPHIN_GXPIXEL_H
#define _DOLPHIN_GXPIXEL_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetBlendMode(s32 type, s32 srcFactor, s32 dstFactor, s32 op);
void GXSetColorUpdate(u8 updateEnable);
void GXSetAlphaUpdate(u8 updateEnable);
void GXSetZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable);
void GXSetZCompLoc(u8 beforeTex);
void GXSetPixelFmt(s32 pixelFmt, s32 zFmt);
void GXSetDither(u8 dither);
void GXSetDstAlpha(u8 enable, u8 alpha);
void GXSetFieldMask(u8 enableEven, u8 enableOdd);
void GXSetFieldMode(u8 texLOD, u8 adjustAR);
void GXSetFog(s32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color); /* real body not yet ported */
void GXSetFogRangeAdj(u8 enable, u16 center, void *table); /* real body not yet ported */

#ifdef __cplusplus
}
#endif

#endif

#ifndef _DOLPHIN_GXFRAMEBUF_H
#define _DOLPHIN_GXFRAMEBUF_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetDispCopyGamma(s32 gamma);
void GXCopyDisp(void *dest, GXBool doClear);
void GXCopyTex(void *dest, GXBool doClear);
void GXSetDispCopyFrame2Field(s32 mode);
void GXSetCopyClamp(s32 clamp);
void GXClearBoundingBox(void);
void GXAdjustForOverscan(GXRenderModeObjKero *rIn, GXRenderModeObjKero *rOut, u16 horiz, u16 vert);
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetTexCopyDst(u16 width, u16 height, s32 format, GXBool useMIPmap); /* real body not yet ported */
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight); /* real body not yet ported */
void GXSetDispCopyDst(u16 width, u16 height);
u32 GXSetDispCopyYScale(f32 vertScale);
void GXSetCopyClear(GXColor color, u32 clearZ);
void GXSetCopyFilter(u8 useAA, u8 samplePattern[12][2], u8 doVertFilt, u8 vFilt[7]); /* real body not yet ported */

#ifdef __cplusplus
}
#endif

#endif

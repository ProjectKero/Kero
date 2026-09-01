#ifndef _DOLPHIN_GXFRAMEBUF_H
#define _DOLPHIN_GXFRAMEBUF_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

/* real 4 render-mode data objects __GXInitGX selects between via
 * VIGetTvFormat() (see GXInit.c) - shared declaration, was ad-hoc-duplicated
 * as local externs in GXInit.c and RenderEngine.c. */
extern GXRenderModeObjKero GXNtsc480IntDf;
extern GXRenderModeObjKero GXMpal480IntDf;
extern GXRenderModeObjKero GXPal528IntDf;
extern GXRenderModeObjKero GXEurgb60Hz480IntDf;

void GXSetDispCopyGamma(GXGamma gamma);
void GXCopyDisp(void *dest, GXBool doClear);
void GXCopyTex(void *dest, GXBool doClear);
void GXSetDispCopyFrame2Field(GXCopyMode mode);
void GXSetCopyClamp(GXFBClamp clamp);
void GXClearBoundingBox(void);
void GXAdjustForOverscan(GXRenderModeObjKero *rIn, GXRenderModeObjKero *rOut, u16 horiz, u16 vert);
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetTexCopyDst(u16 width, u16 height, GXTexFmt format, GXBool useMIPmap); /* real body not yet ported */
u16 GXGetNumXfbLines(u16 efbHeight, f32 yScale); /* real body not yet ported - distinct from the always-inlined __GXGetNumXfbLines already folded into GXSetDispCopyYScale */
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight); /* real body not yet ported */
void GXSetDispCopyDst(u16 width, u16 height);
u32 GXSetDispCopyYScale(f32 vertScale);
void GXSetCopyClear(GXColor color, u32 clearZ);
void GXSetCopyFilter(u8 useAA, u8 samplePattern[12][2], u8 doVertFilt, u8 vFilt[7]); /* real body not yet ported */
void GXReadBoundingBox(u16 *left, u16 *top, u16 *right, u16 *bottom); /* real body not yet ported */

#ifdef __cplusplus
}
#endif

#endif

#ifndef _DOLPHIN_GXLIGHT_H
#define _DOLPHIN_GXLIGHT_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXInitLightAttnA(GXLightObj *obj, f32 a0, f32 a1, f32 a2);
void GXInitLightAttnK(GXLightObj *obj, f32 k0, f32 k1, f32 k2);
void GXInitLightSpot(GXLightObj *obj, f32 cutoff, GXSpotFn spotFunc);
void GXInitLightDistAttn(GXLightObj *obj, f32 refDist, f32 refBrightness, GXDistAttnFn distFunc);
void GXInitLightPos(GXLightObj *obj, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj *obj, f32 nX, f32 nY, f32 nZ);
void GXInitSpecularDir(GXLightObj *obj, f32 nX, f32 nY, f32 nZ);
void GXInitLightColor(GXLightObj *obj, GXColor color);
void GXLoadLightObjImm(GXLightObj *obj, GXLightID light);
void GXSetChanAmbColor(GXChannelID channel, GXColor color);
void GXSetChanMatColor(GXChannelID channel, GXColor color);
void GXSetNumChans(u8 count);
void GXSetChanCtrl(GXChannelID channel, GXBool doEnable, GXColorSrc ambSrc, GXColorSrc matSrc, u32 mask, GXDiffuseFn diffFunc, GXAttnFn attnFunc);

#ifdef __cplusplus
}
#endif

#endif

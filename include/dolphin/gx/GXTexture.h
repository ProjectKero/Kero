#ifndef _DOLPHIN_GXTEXTURE_H
#define _DOLPHIN_GXTEXTURE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXTypes.h>
#include <dolphin/gx/GXFifo.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GXTexObj/GXTexObjPriv/GXTexRegion/GXTexRegionPriv/GXTlutRegion/
 * GXTlutRegionPriv now come from the real dolphin/gx/GXTypes.h (copied
 * verbatim from pikmin2 - byte-identical SDK build) rather than being
 * hand-redefined here; GXTexObjPriv's format@0x14/flags@0x1F were already
 * independently confirmed via disasm of GXGetTexObjFmt/GXGetTexObjMipMap
 * and matched the real header exactly. */

typedef GXTexRegion *(*GXTexRegionCallback)(const GXTexObj *t_obj, GXTexMapID id);
typedef GXTlutRegion *(*GXTlutRegionCallback)(u32 idx);

void GXInitTexCacheRegion(GXTexRegion *region, GXBool is32bMIPmap, u32 memEven, GXTexCacheSize sizeEven, u32 memOdd, GXTexCacheSize sizeOdd);
void GXInitTlutRegion(GXTlutRegion *region, u32 memAddr, GXTlutSize tlutSize);
void GXInvalidateTexAll(void);
s32 GXGetTexObjFmt(GXTexObj *obj);
BOOL GXGetTexObjMipMap(GXTexObj *obj);
void GXGetTexObjLODAll(GXTexObj *obj, u32 *minFilt, u32 *magFilt, f32 *minLOD, f32 *maxLOD, f32 *lodBias, GXBool *biasClampEnable, GXBool *edgeLODEnable, u32 *maxAniso);
void GXLoadTexObjPreLoaded(GXTexObj *obj, GXTexRegion *region, s32 map);
void __SetSURegs(u32 texImgIndex, u32 setUpRegIndex);
void __GXSetSUTexRegs(void);
void __GXSetTmemConfig(u32 config);
void __GetImageTileCount(GXTexFmt format, u16 width, u16 height, u32 *a, u32 *b, u32 *c);
void GXInitTexObj(GXTexObj *obj, void *imagePtr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode sWrap, GXTexWrapMode tWrap, GXBool useMIPmap);
void GXInitTexObjLOD(GXTexObj *obj, GXTexFilter minFilter, GXTexFilter maxFilter, f32 minLOD, f32 maxLOD, f32 lodBias, GXBool doBiasClamp, GXBool doEdgeLOD, GXAnisotropy maxAniso);
void GXInitTexObjWrapMode(GXTexObj *obj, GXTexWrapMode sWrap, GXTexWrapMode tWrap);
void GXLoadTexObj(GXTexObj *obj, GXTexMapID map);
GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback func); /* real body not yet ported */
GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback func); /* real body not yet ported */

#ifdef __cplusplus
}
#endif

#endif

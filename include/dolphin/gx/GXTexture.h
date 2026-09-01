#ifndef _DOLPHIN_GXTEXTURE_H
#define _DOLPHIN_GXTEXTURE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXFifo.h>

#ifdef __cplusplus
extern "C" {
#endif

/* GXTexObj: opaque (real SDK size 0x20, pikmin2 Dolphin/GX/GXTypes.h) -
 * only ever touched via GXInitTexObj/GXLoadTexObj (still fn_-prefixed). */
typedef struct GXTexObj {
    u8 pad[0x20];
} GXTexObj;

/* GXTexObjPriv: real internal layout (pikmin2 Dolphin/GX/GXTypes.h
 * _GXTexObjPriv) - format@0x14/flags@0x1F independently confirmed via
 * disasm of GXGetTexObjFmt/GXGetTexObjMipMap, matching pikmin2 exactly. */
typedef struct GXTexObjPriv {
    u32 mode0;      /* 0x00 */
    u32 mode1;      /* 0x04 */
    u32 image0;     /* 0x08 */
    u32 image3;     /* 0x0C */
    void *userData; /* 0x10 */
    s32 format;     /* 0x14 - confirmed via GXGetTexObjFmt */
    u32 tlutName;   /* 0x18 */
    u16 loadCount;  /* 0x1C */
    u8 loadFormat;  /* 0x1E */
    u8 flags;       /* 0x1F - confirmed via GXGetTexObjMipMap (bit0 = mipmap) */
} GXTexObjPriv;

typedef enum {
    GX_TLUT_16 = 1,
    GX_TLUT_32 = 2,
    GX_TLUT_64 = 4,
    GX_TLUT_128 = 8,
    GX_TLUT_256 = 16,
    GX_TLUT_512 = 32,
    GX_TLUT_1K = 64,
    GX_TLUT_2K = 128,
    GX_TLUT_4K = 256,
    GX_TLUT_8K = 512,
    GX_TLUT_16K = 1024,
} GXTlutSize;

/* real struct per the reference decomps' Dolphin/GX/GXTypes.h (size 0x10) */
typedef struct _GXTlutRegion {
    u8 padding[0x10];
} GXTlutRegion;

typedef struct _GXTlutRegionPriv {
    u32 unk0;
} GXTlutRegionPriv;

void GXInitTlutRegion(GXTlutRegion *region, u32 memAddr, GXTlutSize tlutSize);

typedef enum {
    GX_TEXCACHE_32K = 0,
    GX_TEXCACHE_128K = 1,
    GX_TEXCACHE_512K = 2,
    GX_TEXCACHE_NONE = 3,
} GXTexCacheSize;

typedef struct _GXTexRegion {
    u8 padding[0x10];
} GXTexRegion;

typedef struct _GXTexRegionPriv {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u8 unkC;
    u8 unkD;
    u8 padding[2];
} GXTexRegionPriv;

void GXInitTexCacheRegion(GXTexRegion *region, GXBool is32bMIPmap, u32 memEven, GXTexCacheSize sizeEven, u32 memOdd, GXTexCacheSize sizeOdd);
void GXInvalidateTexAll(void);
s32 GXGetTexObjFmt(GXTexObj *obj);
BOOL GXGetTexObjMipMap(GXTexObj *obj);
void GXGetTexObjLODAll(GXTexObj *obj, u32 *minFilt, u32 *magFilt, f32 *minLOD, f32 *maxLOD, f32 *lodBias, GXBool *biasClampEnable, GXBool *edgeLODEnable, u32 *maxAniso);
void GXLoadTexObjPreLoaded(GXTexObj *obj, GXTexRegion *region, s32 map);
void __SetSURegs(u32 texImgIndex, u32 setUpRegIndex);
void __GXSetSUTexRegs(void);
void __GXSetTmemConfig(u32 config);
void GXInitTexObj(GXTexObj *obj, void *imagePtr, u16 width, u16 height, s32 format, s32 sWrap, s32 tWrap, u8 useMIPmap); /* real body not yet ported */
void GXLoadTexObj(GXTexObj *obj, s32 map); /* real body not yet ported */
GXTexRegion *(*GXSetTexRegionCallback(GXTexRegion *(*func)(const GXTexObj *, s32)))(const GXTexObj *, s32); /* real body not yet ported */
GXTlutRegion *(*GXSetTlutRegionCallback(GXTlutRegion *(*func)(u32)))(u32); /* real body not yet ported */

#ifdef __cplusplus
}
#endif

#endif

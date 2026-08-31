#ifndef _DOLPHIN_GXTEXTURE_H
#define _DOLPHIN_GXTEXTURE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXFifo.h>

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

#endif

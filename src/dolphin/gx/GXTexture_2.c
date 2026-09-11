#include <dolphin/types.h>
#include <string.h>
#include <dolphin/gx/GXTexture.h>

#define GET_TILE_COUNT(a, b) (((a) + (1 << (b)) - 1) >> (b))

/* Real hw-filter -> GXTexFilter table, immediately before GXGetTexObjLODAll's
 * own lbl_8029BF38 table (dolphin/gx/GXTexture_3.c) - real address
 * 0x8029BF30, still unclaimed data (auto-blob passthrough supplies the real
 * bytes, same as that file's own extern). Matches pikmin2's real
 * `u8 GX2HWFiltConv[6] = {0,4,1,5,2,6}` verbatim (confirmed via
 * GXInitTexObjLOD's own lbzx table lookup below). */
extern const u8 lbl_8029BF30[6];

/**
 * @note Address: N/A
 * @note Size: 0x64
 *
 * Direct port of pikmin2's real __GXGetTexTileShift - inlined into
 * __GetImageTileCount below (no bl relocation at the real call site),
 * matching pikmin2's own `inline` declaration.
 */
static inline void __GXGetTexTileShift(GXTexFmt format, u32 *widthTiles, u32 *heightTiles) {
    switch (format) {
    case GX_TF_I4:
    case GX_TF_C4:
    case GX_TF_CMPR:
    case GX_CTF_R4:
    case GX_CTF_Z4:
        *widthTiles = 3;
        *heightTiles = 3;
        break;

    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_C8:
    case GX_TF_Z8:
    case GX_CTF_RA4:
    case GX_CTF_R8:
    case GX_CTF_G8:
    case GX_CTF_B8:
    case GX_CTF_RG8:
    case GX_CTF_Z8M:
    case GX_CTF_Z8L:
        *widthTiles = 3;
        *heightTiles = 2;
        break;

    case GX_TF_IA8:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
    case GX_TF_RGBA8:
    case GX_TF_C14X2:
    case GX_TF_Z16:
    case GX_TF_Z24X8:
    case GX_CTF_RA8:
    case GX_CTF_GB8:
    case 44:
    case GX_CTF_Z16L:
        *widthTiles = 2;
        *heightTiles = 2;
        break;

    default:
        *heightTiles = 0;
        *widthTiles = 0;
        break;
    }
}

/**
 * @note Address: 0x800EDA14
 * @note Size: 0xC8
 *
 * Direct port of pikmin2's real __GetImageTileCount.
 */
void __GetImageTileCount(GXTexFmt format, u16 width, u16 height, u32 *a, u32 *b, u32 *c) {
    u32 widthTiles, heightTiles;

    __GXGetTexTileShift(format, &widthTiles, &heightTiles);

    if (width <= 0) {
        width = 1;
    }

    if (height <= 0) {
        height = 1;
    }

    *a = GET_TILE_COUNT(width, widthTiles);
    *b = GET_TILE_COUNT(height, heightTiles);
    *c = (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) ? 2 : 1;
}

/**
 * @note Address: 0x800EDADC
 * @note Size: 0x24C
 *
 * Direct port of pikmin2's real GXInitTexObj.
 */
void GXInitTexObj(GXTexObj *obj, void *imagePtr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode sWrap, GXTexWrapMode tWrap, GXBool useMIPmap) {
    u32 imageBase;
    u16 a, b;
    u32 c, d;

    GXTexObjPriv *internal = (GXTexObjPriv *) obj;
    memset(internal, 0, sizeof(*internal));

    GX_SET_REG(internal->mode0, sWrap, 30, 31);
    GX_SET_REG(internal->mode0, tWrap, 28, 29);
    GX_SET_REG(internal->mode0, GX_TRUE, 27, 27);

    if (useMIPmap) {
        u32 maxDimSize;
        internal->flags |= 1;
        if (format == 8 || format == 9 || format == 10) {
            GX_SET_REG(internal->mode0, 5, 24, 26);
        } else {
            GX_SET_REG(internal->mode0, 6, 24, 26);
        }

        maxDimSize = width > height ? 31 - __cntlzw(width) : 31 - __cntlzw(height);

        GX_SET_REG(internal->mode1, (maxDimSize) * 16.f, 16, 23);
    } else {
        GX_SET_REG(internal->mode0, 4, 24, 26);
    }

    internal->format = format;
    GX_SET_REG(internal->image0, width - 1, 22, 31);
    GX_SET_REG(internal->image0, height - 1, 12, 21);

    GX_SET_REG(internal->image0, format & 0xf, 8, 11);
    imageBase = (u32) imagePtr >> 5;
    GX_SET_REG(internal->image3, imageBase, 11, 31);

    switch (format & 0xf) {
    case 0:
    case 8:
        internal->loadFormat = 1;
        a = 3;
        b = 3;
        break;
    case 1:
    case 2:
    case 9:
        internal->loadFormat = 2;
        a = 3;
        b = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 10:
        internal->loadFormat = 2;
        a = 2;
        b = 2;
        break;
    case 6:
        internal->loadFormat = 3;
        a = 2;
        b = 2;
        break;
    case 0xe:
        internal->loadFormat = 0;
        a = 3;
        b = 3;
        break;
    default:
        internal->loadFormat = 2;
        a = 2;
        b = 2;
        break;
    }

    internal->loadCount = (GET_TILE_COUNT(width, a) * GET_TILE_COUNT(height, b)) & 0x7fff;

    internal->flags |= 2;
}

/**
 * @note Address: 0x800EDD28
 * @note Size: 0x164
 *
 * Direct port of pikmin2's real GXInitTexObjLOD. GX2HWFiltConv (real address
 * 0x8029BF30, see lbl_8029BF30 above) is the same minFilt hw-lookup table
 * class as GXGetTexObjLODAll's own lbl_8029BF38 (dolphin/gx/GXTexture_3.c).
 */
void GXInitTexObjLOD(GXTexObj *obj, GXTexFilter minFilter, GXTexFilter maxFilter, f32 minLOD, f32 maxLOD, f32 lodBias, GXBool doBiasClamp, GXBool doEdgeLOD, GXAnisotropy maxAniso) {
    GXTexObjPriv *internal = (GXTexObjPriv *) obj;
    u8 reg1, reg2;
    if (lodBias < -4.0f) {
        lodBias = -4.0f;
    } else if (lodBias >= 4.0f) {
        lodBias = 3.99f;
    }

    GX_SET_REG(internal->mode0, lodBias * 32.0f, 15, 22);
    GX_SET_REG(internal->mode0, maxFilter == 1 ? 1 : 0, 27, 27);
    GX_SET_REG(internal->mode0, lbl_8029BF30[minFilter], 24, 26);
    GX_SET_REG(internal->mode0, doEdgeLOD ? 0 : 1, 23, 23);
    GX_SET_REG(internal->mode0, 0, 14, 14);
    GX_SET_REG(internal->mode0, 0, 13, 13);
    GX_SET_REG(internal->mode0, maxAniso, 11, 12);
    GX_SET_REG(internal->mode0, doBiasClamp, 10, 10);

    if (minLOD < 0.0f) {
        minLOD = 0.0f;
    } else if (minLOD > 10.0f) {
        minLOD = 10.0f;
    }
    reg1 = minLOD * 16.0f;

    if (maxLOD < 0.0f) {
        maxLOD = 0.0f;
    } else if (maxLOD > 10.0f) {
        maxLOD = 10.0f;
    }
    reg2 = maxLOD * 16.0f;

    GX_SET_REG(internal->mode1, reg1, 24, 31);
    GX_SET_REG(internal->mode1, reg2, 16, 23);
}

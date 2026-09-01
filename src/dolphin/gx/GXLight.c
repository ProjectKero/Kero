#include <math.h>
#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXLight.h>

/**
 * @note Address: 0x800ED328
 * @note Size: 0x10
 *
 * Was `fn_800ED328`. Matches pikmin2's GXInitLightAttnA (marked "UNUSED
 * FUNCTION"/stripped there, but real code in Kero) by exact size and a[3]@0x10.
 */
void GXInitLightAttnA(GXLightObj *obj, f32 a0, f32 a1, f32 a2) {
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;
    pObj->a[0] = a0;
    pObj->a[1] = a1;
    pObj->a[2] = a2;
}

/**
 * @note Address: 0x800ED338
 * @note Size: 0x10
 *
 * Was `fn_800ED338`. Matches pikmin2's GXInitLightAttnK (also "UNUSED
 * FUNCTION" there) by exact size and k[3]@0x1C.
 */
void GXInitLightAttnK(GXLightObj *obj, f32 k0, f32 k1, f32 k2) {
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;
    pObj->k[0] = k0;
    pObj->k[1] = k1;
    pObj->k[2] = k2;
}

/**
 * @note Address: 0x800ED348
 * @note Size: 0x190
 *
 * Was `fn_800ED348`. Direct port of pikmin2's real GXInitLightSpot. Real
 * logic 100% correct (97.2% fuzzy match); the GX_SP_SHARP case's
 * `a0 = cr*(cr-2.0f)*d` gets auto-fused into an `fnmsubs` our compile
 * produces but retail doesn't - same real-instructions-different-encoding
 * class as GXInitSpecularDir above, not chased further.
 */
void GXInitLightSpot(GXLightObj *obj, f32 cutoff, GXSpotFn spotFunc) {
    f32 a0, a1, a2, r, d, cr;
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;

    if (cutoff <= 0.0f || cutoff > 90.0f) {
        spotFunc = GX_SP_OFF;
    }

    r = cutoff * PI / 180.0f;
    cr = cosf(r);

    switch (spotFunc) {
    case GX_SP_FLAT:
        a0 = -1000.0f * cr;
        a1 = 1000.0f;
        a2 = 0.0f;
        break;
    case GX_SP_COS:
        a1 = 1.0f / (1.0f - cr);
        a0 = -cr * a1;
        a2 = 0.0f;
        break;
    case GX_SP_COS2:
        a2 = 1.0f / (1.0f - cr);
        a0 = 0.0f;
        a1 = -cr * a2;
        break;
    case GX_SP_SHARP:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = cr * (cr - 2.0f) * d;
        a1 = 2.0f * d;
        a2 = -d;
        break;
    case GX_SP_RING1:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a2 = -4.0f * d;
        a0 = a2 * cr;
        a1 = 4.0f * (1.0f + cr) * d;
        break;
    case GX_SP_RING2:
        d = 1.0f / ((1.0f - cr) * (1.0f - cr));
        a0 = 1.0f - 2.0f * cr * cr * d;
        a1 = 4.0f * cr * d;
        a2 = -2.0f * d;
        break;
    case GX_SP_OFF:
    default:
        a0 = 1.0f;
        a1 = 0.0f;
        a2 = 0.0f;
        break;
    }

    pObj->a[0] = a0;
    pObj->a[1] = a1;
    pObj->a[2] = a2;
}

/**
 * @note Address: 0x800ED4D8
 * @note Size: 0xD0
 *
 * Was `fn_800ED4D8`. Direct port of pikmin2's real GXInitLightDistAttn.
 */
void GXInitLightDistAttn(GXLightObj *obj, f32 refDist, f32 refBrightness, GXDistAttnFn distFunc) {
    f32 k0, k1, k2;
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;

    if (refDist < 0.0f) {
        distFunc = GX_DA_OFF;
    }

    if (refBrightness <= 0.0f || refBrightness >= 1.0f) {
        distFunc = GX_DA_OFF;
    }

    switch (distFunc) {
    case GX_DA_GENTLE:
        k0 = 1.0f;
        k1 = (1.0f - refBrightness) / (refBrightness * refDist);
        k2 = 0.0f;
        break;
    case GX_DA_MEDIUM:
        k0 = 1.0f;
        k1 = 0.5f * (1.0f - refBrightness) / (refBrightness * refDist);
        k2 = 0.5f * (1.0f - refBrightness) / (refBrightness * refDist * refDist);
        break;
    case GX_DA_STEEP:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = (1.0f - refBrightness) / (refBrightness * refDist * refDist);
        break;
    case GX_DA_OFF:
    default:
        k0 = 1.0f;
        k1 = 0.0f;
        k2 = 0.0f;
        break;
    }

    pObj->k[0] = k0;
    pObj->k[1] = k1;
    pObj->k[2] = k2;
}

/**
 * @note Address: 0x800ED5A8
 * @note Size: 0x10
 *
 * Was `fn_800ED5A8`. Matches pikmin2's GXInitLightPos by exact size and
 * lpos[3]@0x28.
 */
void GXInitLightPos(GXLightObj *obj, f32 x, f32 y, f32 z) {
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;
    pObj->lpos[0] = x;
    pObj->lpos[1] = y;
    pObj->lpos[2] = z;
}

/**
 * @note Address: 0x800ED5B8
 * @note Size: 0x1C
 *
 * Was `fn_800ED5B8`. Matches pikmin2's GXInitLightDir by exact size and
 * negated ldir[3]@0x34.
 */
void GXInitLightDir(GXLightObj *obj, f32 nX, f32 nY, f32 nZ) {
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;
    pObj->ldir[0] = -nX;
    pObj->ldir[1] = -nY;
    pObj->ldir[2] = -nZ;
}

/**
 * @note Address: 0x800ED5D4
 * @note Size: 0xE4
 *
 * Was `fn_800ED5D4`. Direct port of pikmin2's real GXInitSpecularDir. Real
 * logic 100% correct (79.9% fuzzy match). Retail's `mag = vx*vx+vy*vy+vz*vz`
 * and dolsqrtf's Newton-Raphson step both stay as plain fmuls/fadds/fmul/
 * fsub; our compile auto-fuses the same expressions into fmadds/fnmsub
 * (real instructions, correct result, different encoding) - permuter
 * search found improved-but-not-byte-exact variants, not chased further.
 */
void GXInitSpecularDir(GXLightObj *obj, f32 nX, f32 nY, f32 nZ) {
    f32 mag;
    f32 vx, vy, vz;
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;

    vx = -nX;
    vy = -nY;
    vz = (-nZ + 1.0f);
    mag = vx * vx + vy * vy + vz * vz;

    if (mag != 0.0f) {
        mag = 1.0f / dolsqrtf(mag);
    }

    pObj->ldir[0] = vx * mag;
    pObj->ldir[1] = vy * mag;
    pObj->ldir[2] = vz * mag;

    pObj->lpos[0] = nX * -GX_LARGE_NUMBER;
    pObj->lpos[1] = nY * -GX_LARGE_NUMBER;
    pObj->lpos[2] = nZ * -GX_LARGE_NUMBER;
}

/**
 * @note Address: 0x800ED6B8
 * @note Size: 0xC
 *
 * Was `fn_800ED6B8`. Matches pikmin2's GXInitLightColor by exact size and
 * color@0xC.
 */
void GXInitLightColor(GXLightObj *obj, GXColor color) {
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;
    pObj->color = color;
}

/* PushLight: real SDK inline helper (pikmin2 GXLight.c, always inlined),
 * copies the whole 0x40-byte light object to the XF FIFO. Paired-single
 * (psq_l/psq_st) is a Gekko/Broadway SIMD extension MWCC never emits from
 * plain C - real retail hand-writes this in asm for a double-wide copy, so
 * a plain-C fallback (used on non-MWCC compilers) is provided below it. */
static inline void PushLight(const register GXLightObjPriv *lt_obj, register void *dest) {
    register u32 zero, color;
    register f32 a0_a1, a2_k0, k1_k2;
    register f32 px_py, pz_dx, dy_dz;
#ifdef __MWERKS__ // clang-format off
    asm {
        lwz     color, 12(lt_obj)
        xor     zero, zero, zero
        psq_l   a0_a1, 16(lt_obj), 0, 0
        psq_l   a2_k0, 24(lt_obj), 0, 0
        psq_l   k1_k2, 32(lt_obj), 0, 0
        psq_l   px_py, 40(lt_obj), 0, 0
        psq_l   pz_dx, 48(lt_obj), 0, 0
        psq_l   dy_dz, 56(lt_obj), 0, 0

        stw     zero,  0(dest)
        stw     zero,  0(dest)
        stw     zero,  0(dest)
        stw     color, 0(dest)
        psq_st  a0_a1, 0(dest), 0, 0
        psq_st  a2_k0, 0(dest), 0, 0
        psq_st  k1_k2, 0(dest), 0, 0
        psq_st  px_py, 0(dest), 0, 0
        psq_st  pz_dx, 0(dest), 0, 0
        psq_st  dy_dz, 0(dest), 0, 0
    }
#else
    {
        int i;
        vu32 *fifo = (vu32 *)dest;
        const f32 *f = (const f32 *)&lt_obj->a[0];
        *fifo = 0;
        *fifo = 0;
        *fifo = 0;
        *(GXColor *)fifo = lt_obj->color;
        for (i = 0; i < 12; i++) {
            *(vf32 *)fifo = f[i];
        }
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800ED6C4
 * @note Size: 0x7C
 *
 * Was `fn_800ED6C4`. Direct port of pikmin2's real GXLoadLightObjImm.
 */
void GXLoadLightObjImm(GXLightObj *obj, GXLightID light) {
    u32 addr;
    u32 idx;
    GXLightObjPriv *pObj = (GXLightObjPriv *)obj;

    idx = 31 - __cntlzw(light);
    idx &= 7;

    addr = 0x600 + idx * 0x10;

    GX_XF_LOAD_REG_HDR(addr | (0x10 - 1) << 16);

    PushLight(pObj, (void *)GXFIFO_ADDR);
    __GXData->bpSentNot = 1;
}

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

#define GXCOLOR_AS_U32(color) (*((u32*)&(color)))

/**
 * @note Address: 0x800ED740
 * @note Size: 0xF0
 *
 * Direct port of pikmin2's real GXLight.c GXSetChanAmbColor. Prepended
 * here since contiguous with GXSetChanMatColor below.
 */
void GXSetChanAmbColor(GXChannelID channel, GXColor color) {
    u32 reg;
    u32 rgb;
    u32 colorID;

    switch (channel) {
    case 0: /* GX_COLOR0 */
        rgb = __GXData->ambColor[0];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 0;
        break;
    case 1: /* GX_COLOR1 */
        rgb = __GXData->ambColor[1];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 1;
        break;
    case 2: /* GX_ALPHA0 */
        reg = __GXData->ambColor[0];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 0;
        break;
    case 3: /* GX_ALPHA1 */
        reg = __GXData->ambColor[1];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 1;
        break;
    case 4: /* GX_COLOR0A0 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 0;
        break;
    case 5: /* GX_COLOR1A1 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 1;
        break;
    default:
        return;
    }

    GX_XF_LOAD_REG(0x100A + colorID, reg);
    __GXData->bpSentNot = 1;
    __GXData->ambColor[colorID] = reg;
}

/**
 * @note Address: 0x800ED830
 * @note Size: 0xF0
 *
 * Direct port of pikmin2's real GXLight.c GXSetChanMatColor. Contiguous
 * with GXSetChanAmbColor above.
 */
void GXSetChanMatColor(GXChannelID channel, GXColor color) {
    u32 reg = 0;
    u32 rgb;
    u32 colorID;

    switch (channel) {
    case 0: /* GX_COLOR0 */
        rgb = __GXData->matColor[0];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 0;
        break;
    case 1: /* GX_COLOR1 */
        rgb = __GXData->matColor[1];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 1;
        break;
    case 2: /* GX_ALPHA0 */
        reg = __GXData->matColor[0];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 0;
        break;
    case 3: /* GX_ALPHA1 */
        reg = __GXData->matColor[1];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 1;
        break;
    case 4: /* GX_COLOR0A0 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 0;
        break;
    case 5: /* GX_COLOR1A1 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 1;
        break;
    default:
        return;
    }

    GX_XF_LOAD_REG(0x100C + colorID, reg);
    __GXData->bpSentNot = 1;
    __GXData->matColor[colorID] = reg;
}

/**
 * @note Address: 0x800ED920
 * @note Size: 0x3C
 *
 * Real logic 100% verbatim - GX_SET_REG(gx->genMode, count, 25, 27);
 * GX_XF_LOAD_REG(GX_XF_REG_NUMCOLORS, count); gx->dirtyState |=
 * GX_DIRTY_GEN_MODE;, matching pikmin2's GXLight.c exactly (every
 * instruction/opcode matches, confirmed via full disasm diff). Remaining
 * gap: __GXData lands in a different register (r6 here, r7 in retail) -
 * confirmed via the permuter that this is not a source-level-fixable gap
 * (its own scorer already rates this exact C as optimal, "base score = 0",
 * meaning no textual variant it can find scores any better - the diff
 * standard-error is a pure register-allocation choice, invisible to
 * source changes). Same __GXData-load-scheduling -O4 class as
 * GXTransform.c's GXSetClipMode elsewhere in this project. Landed as one
 * of GXInit.c/__GXInitGX's ~65 real-named-but-unimplemented dependencies.
 */
void GXSetNumChans(u8 count) {
    GX_SET_REG(__GXData->genMode, count, 25, 27);
    GX_XF_LOAD_REG(0x1009, count);
    __GXData->dirtyState |= 4;
}

/**
 * @note Address: 0x800ED95C
 * @note Size: 0xB8
 *
 * Direct port of pikmin2's real GXLight.c GXSetChanCtrl. Contiguous with
 * GXSetNumChans above.
 */
void GXSetChanCtrl(GXChannelID channel, GXBool doEnable, GXColorSrc ambSrc, GXColorSrc matSrc, u32 mask, GXDiffuseFn diffFunc, GXAttnFn attnFunc) {
    u32 colorID = (u32) channel & 0x3;
    u32 reg = 0;

    GX_SET_REG(reg, doEnable, 30, 30);
    GX_SET_REG(reg, matSrc, 31, 31);
    GX_SET_REG(reg, ambSrc, 25, 25);
    GX_SET_REG(reg, (attnFunc == 0) ? 0 : diffFunc, 23, 24); /* GX_AF_SPEC */
    GX_SET_REG(reg, (attnFunc != 2), 22, 22); /* GX_AF_NONE */
    GX_SET_REG(reg, (attnFunc != 0), 21, 21); /* GX_AF_SPEC */

    reg = (reg & ~(0xf << 2)) | ((mask & 0xf) << 2);

    reg = (reg & ~(0xf << 11)) | (((mask >> 4) & 0xf) << 11);

    GX_XF_LOAD_REG(0x100E + colorID, reg);

    if (channel == 4) { /* GX_COLOR0A0 */
        GX_XF_LOAD_REG(0x1010, reg);
    } else if (channel == 5) { /* GX_COLOR1A1 */
        GX_XF_LOAD_REG(0x1011, reg);
    }

    __GXData->bpSentNot = 1;
}

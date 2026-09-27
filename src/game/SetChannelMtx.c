#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SetChannelMtx.h"
#include "game/RenderPipelineState.h"
#include "game/AlignedMtx44.h"
#include "game/PsVec.h"
#include "game/fn_80140DE4.h"
#include "game/TransformPoint.h"
#include "game/RotatePoint.h"


extern const f32 lbl_8029FDC0; /* 0.0f */
extern const f32 lbl_8029FDC8; /* 1.0f */
extern const f32 lbl_8029FDD8; /* 0.5f */
extern const f32 lbl_8029FDE0; /* -1048576.0f */
extern const f32 lbl_8029FDE4; /* 0.25f */
extern const f32 lbl_8029FDE8; /* 180.0f */
extern const f32 lbl_8029FDEC; /* pi */

static inline void DisableLight(s32 index) {
    s32 bit = 1 << index;

    if (g_renderState.lightEnableMask & bit) {
        g_renderState.lightEnableMask &= ~bit;
        g_renderState.lightRequestMask &= ~bit;
        g_renderState.lightMaskDirty |= bit;
    }
}

/* Takes light `index`'s position and direction into camera space
 * (channel 1's matrix; GX looks down -z) and marks it for reloading. */
static inline void UpdateLightView(s32 index) {
    RenderState *rs = &g_renderState;
    LightRecord *rec = &rs->lights[index];
    s32 bit = 1 << index;
    Vec v;

    if (rec->type == 1 || rec->type == 2) {
        TransformPoint(&v, &rec->pos, g_renderState.chanMtx[1]);
        GXInitLightPos(&rec->obj, v.x, v.y, -v.z);
    }
    RotatePoint(&v, &rec->dir, g_renderState.chanMtx[1]);
    v.z = -v.z;
    if (rec->type == 3 && (rec->flags & 4)) {
        GXInitSpecularDir(&rec->obj, v.x, v.y, v.z);
    } else {
        if (rec->type == 3) {
            Vec far;

            ScaleVec(&far, &v, lbl_8029FDE0);
            GXInitLightPos(&rec->obj, far.x, far.y, far.z);
        }
        GXInitLightDir(&rec->obj, v.x, v.y, v.z);
    }
    rs->lightMaskDirty |= bit;
    rs->appliedLightMask &= ~bit;
}

/**
 * @note Address: 0x80131B40
 * @note Size: 0xBC
 * @note Match: 68.02% (fuzzy)
 *
 * Turns off all 8 hardware lights.
 */
void ClearLights(void) {
    RenderState *rs = &g_renderState;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (rs->lightEnableMask & (1 << i)) {
            DisableLight(i);
        }
    }
}

/**
 * @note Address: 0x80131BFC
 * @note Size: 0x350
 * @note Match: 98.99% (fuzzy)
 *
 * Loads light `index` from `desc` and turns it on. Point lights get
 * GX distance attenuation from `range`, spot lights `desc`'s attenuation
 * and a cos^2 cone of `spotAngle`, and directional lights either act as a
 * specular light (flags bit 2) or sit 2^20 units back along their
 * direction. Then UpdateLightView takes it into camera space.
 */
void SetLight(s32 index, LightDesc *desc) {
    RenderState *rs = &g_renderState;
    s32 bit = 1 << index;
    LightRecord *rec;

    DisableLight(index);
    rs->lightEnableMask |= bit;
    rec = &rs->lights[index];
    rec->unk1C = 0;

    switch (desc->type) {
    case 1:
        rec->flags = desc->flags & 7;
        rec->pos = desc->pos;
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        fn_80140DE4(&rec->dir, (f32 *) &desc->dir);
        GXInitLightAttnA(&rec->obj, lbl_8029FDC0, lbl_8029FDC0, lbl_8029FDC8);
        GXInitLightDistAttn(&rec->obj, desc->range * lbl_8029FDD8, lbl_8029FDE4, GX_DA_STEEP);
        rec->type = 1;
        break;
    case 2:
        rec->pos = desc->pos;
        fn_80140DE4(&rec->dir, (f32 *) &desc->dir);
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        GXInitLightAttnK(&rec->obj, desc->attnK[0], desc->attnK[1], desc->attnK[2]);
        GXInitLightSpot(&rec->obj, lbl_8029FDE8 * desc->spotAngle / lbl_8029FDEC, GX_SP_COS2);
        rec->flags = desc->flags & 7;
        rec->type = 2;
        break;
    case 3:
        fn_80140DE4(&rec->dir, (f32 *) &desc->dir);
        if (desc->flags & 1) {
            rec->unk1C = desc->unk0C;
        }
        if (!(desc->flags & 4)) {
            GXInitLightAttnK(&rec->obj, lbl_8029FDC8, lbl_8029FDC0, lbl_8029FDC0);
            GXInitLightAttnA(&rec->obj, lbl_8029FDC8, lbl_8029FDC0, lbl_8029FDC0);
        }
        rec->flags = desc->flags & 7;
        rec->type = 3;
        break;
    }

    GXInitLightColor(&rec->obj, desc->color);
    rs->lightRequestMask |= bit;
    UpdateLightView(index);
}

/**
 * @note Address: 0x80131F4C
 * @note Size: 0x144
 *
 * Copies channel `chan`'s current matrix (see SetChannelMtx) into `out`.
 */
void GetChannelMtx(s32 chan, Mtx44 out) {
    Mtx44 *src = NULL;

    switch (chan) {
    case 0:
        src = &g_renderState.chanMtx[0];
        break;
    case 1:
        src = &g_renderState.chanMtx[1];
        break;
    case 2:
        src = &g_renderState.chanMtx[3];
        break;
    case 3:
        src = &g_renderState.chanMtx[4];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            src = &g_renderState.texMtx[chan - 6];
        } else if (chan >= 0x10 && chan <= 0x23) {
            src = &g_renderState.dttMtx[chan - 0x10];
        }
        break;
    }
    *(AlignedMtx44 *) out = *(AlignedMtx44 *) src;
}

/**
 * @note Address: 0x80132090
 * @note Size: 0x200
 * @note Match: 100.00% (fuzzy)
 *
 * SetChannelMtx for objects that can render mirrored: the position
 * matrix (chan 0) also sets RenderState.mirrorReflection from
 * `mirrored`; every other channel clears it. All of its callers pass
 * chan 0.
 */
s32 SetChannelMtxMirrored(s32 chan, Mtx44 mtx, s32 mirrored) {
    f32 *dst = NULL;
    s32 i;

    g_renderState.mirrorReflection = 0;

    switch (chan) {
    case 0:
        if (mirrored != 0) {
            g_renderState.mirrorReflection = 1;
        }
        dst = &g_renderState.chanMtx[0][0][0];
        break;
    case 1:
        dst = &g_renderState.chanMtx[1][0][0];
        break;
    case 2:
        g_renderState.unk1C4 = mtx[2][2];
        dst = &g_renderState.chanMtx[3][0][0];
        break;
    case 3:
        dst = &g_renderState.chanMtx[4][0][0];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            dst = &g_renderState.texMtx[chan - 6][0][0];
        } else if (chan >= 0x10 && chan <= 0x23) {
            g_renderState.dttMtxDirtyMask |= 1 << (chan - 0x10);
            dst = &g_renderState.dttMtx[chan - 0x10][0][0];
            chan = 0x10;
        }
        break;
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            *(AlignedMtx44 *) dst = *(AlignedMtx44 *) mtx;
            g_renderState.dirtyChannelMask |= 1 << chan;
            if (chan == 2 && g_renderState.depthBiasRaw != 0) {
                *(f32 *) (((u8 *) &g_renderState) + 0xE8) = g_renderState.unk1C4 + g_renderState.depthBiasRaw;
            }
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80132290
 * @note Size: 0x1FC
 * @note Match: 100.00% (fuzzy)
 *
 * Stores `mtx` into channel `chan` if it differs from the current matrix,
 * marks the channel in dirtyChannelMask for MaybeFlushChannelState, and
 * returns whether it changed. Channels: 0 position (also clears
 * mirrorReflection), 1 normal, 2 projection (caches mtx[2][2] in unk1C4
 * for the depth bias), 3 chanMtx[4], 6-15 texMtx, 0x10-0x23 dttMtx (which
 * also sets its bit in dttMtxDirtyMask and share dirty bit 0x10). Other
 * channels leave `dst` NULL, as in retail.
 */
s32 SetChannelMtx(s32 chan, Mtx44 mtx) {
    f32 *dst = NULL;
    s32 i;

    switch (chan) {
    case 0:
        dst = &g_renderState.chanMtx[0][0][0];
        g_renderState.mirrorReflection = 0;
        break;
    case 1:
        dst = &g_renderState.chanMtx[1][0][0];
        break;
    case 2:
        g_renderState.unk1C4 = mtx[2][2];
        dst = &g_renderState.chanMtx[3][0][0];
        break;
    case 3:
        dst = &g_renderState.chanMtx[4][0][0];
        break;
    default:
        if (chan >= 6 && chan <= 0xF) {
            dst = &g_renderState.texMtx[chan - 6][0][0];
        } else if (chan >= 0x10 && chan <= 0x23) {
            g_renderState.dttMtxDirtyMask |= 1 << (chan - 0x10);
            dst = &g_renderState.dttMtx[chan - 0x10][0][0];
            chan = 0x10;
        }
        break;
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            *(AlignedMtx44 *) dst = *(AlignedMtx44 *) mtx;
            g_renderState.dirtyChannelMask |= 1 << chan;
            if (chan == 2 && g_renderState.depthBiasRaw != 0) {
                *(f32 *) (((u8 *) &g_renderState) + 0xE8) = g_renderState.unk1C4 + g_renderState.depthBiasRaw;
            }
            return 1;
        }
    }
    return 0;
}

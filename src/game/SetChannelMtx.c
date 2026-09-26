#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SetChannelMtx.h"
#include "game/RenderPipelineState.h"
#include "game/AlignedMtx44.h"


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

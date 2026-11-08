#ifndef GAME_COLOREDVERTEXUVARRAYS_H
#define GAME_COLOREDVERTEXUVARRAYS_H

#include <dolphin/types.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/RenderPipeline.h"
#include <dolphin/gx/GXEnum.h>

static inline void SetColoredVertexUvArrays(u8 *vertices, s32 uvSetCount, s32 stride) {
    s32 i;
    s32 uvOffset;

    for (i = 0, uvOffset = 0; i < uvSetCount; i++, uvOffset += 4) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(i + GX_VA_TEX0, &vertices[uvOffset + 0x18], stride);
    }
}

#endif

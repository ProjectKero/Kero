#ifndef _GAME_VERTEXFORMATS
#define _GAME_VERTEXFORMATS

#include <dolphin/types.h>
#include "dolphin/gx/GXEnum.h"
#include "game/RenderPipeline.h"

/* The vertex formats the game's quads and shapes are drawn in, all as vertex
 * format 0. */

/* Float positions and 2.14 fixed-point texture coordinates, sent directly. */
static inline void SetPosTexVtxFormat(void) {
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
}

/* SetPosTexVtxFormat with a direct RGBA colour per vertex, flushed. */
static inline void SetPosTexColorVtxFormat(void) {
    SetPosTexVtxFormat();
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();
}

/* 16-bit integer positions and 2.14 fixed-point texture coordinates, sent
 * directly. */
static inline void SetPosS16TexVtxFormat(void) {
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
}

/* Binds texture `texId` for quads in SetPosS16TexVtxFormat, flushed. */
static inline void BeginS16TexQuads(s32 texId) {
    BindTexture(texId);
    SetPosS16TexVtxFormat();
    FlushChannelState();
}

/* Indexed float positions and indexed 16-bit normals. */
static inline void SetIndexedPosNrmVtxFormat(void) {
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
}

#endif

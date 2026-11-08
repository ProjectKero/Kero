#ifndef _GAME_VERTEXFORMATS
#define _GAME_VERTEXFORMATS

#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>
#include "game/RenderPipeline.h"

/* The game's vertex formats: which GX format slot each kind of draw uses,
 * the attribute layouts they are made of, and the setup of each format. */

/* The format slots. */
#define VTXFMT_MAIN  GX_VTXFMT0 /* quads, text and shapes */
#define VTXFMT_DECAL GX_VTXFMT7 /* decals */

/* The attribute layouts: SetVtxAttr's arguments after the format slot
 * (attribute, how it is sent, components, component type, fraction bits). */
#define VTXATTR_POS_F32         GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0
#define VTXATTR_POS_S16         GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0
#define VTXATTR_POS_F32_INDEXED GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0
#define VTXATTR_NRM_S16         GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0
#define VTXATTR_NRM_S16_INDEXED GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0
#define VTXATTR_TEX_S16_2_14    GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14
#define VTXATTR_TEX_F32         GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0
#define VTXATTR_CLR_RGBA8       GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0

/* The formats. */

/* Float positions and 2.14 fixed-point texture coordinates, sent directly. */
static inline void SetPosTexVtxFormat(void) {
    ClearVtxDesc(VTXFMT_MAIN);
    SetVtxAttr(VTXFMT_MAIN, VTXATTR_POS_F32);
    SetVtxAttr(VTXFMT_MAIN, VTXATTR_TEX_S16_2_14);
}

/* SetPosTexVtxFormat with a direct RGBA colour per vertex, flushed. */
static inline void SetPosTexColorVtxFormat(void) {
    SetPosTexVtxFormat();
    SetVtxAttr(VTXFMT_MAIN, VTXATTR_CLR_RGBA8);
    FlushChannelState();
}

/* 16-bit integer positions and 2.14 fixed-point texture coordinates, sent
 * directly. */
static inline void SetPosS16TexVtxFormat(void) {
    ClearVtxDesc(VTXFMT_MAIN);
    SetVtxAttr(VTXFMT_MAIN, VTXATTR_POS_S16);
    SetVtxAttr(VTXFMT_MAIN, VTXATTR_TEX_S16_2_14);
}

/* Binds texture `texId` for quads in SetPosS16TexVtxFormat, flushed. */
static inline void BeginS16TexQuads(s32 texId) {
    BindTexture(texId);
    SetPosS16TexVtxFormat();
    FlushChannelState();
}

/* Indexed float positions and indexed 16-bit normals. */
static inline void SetIndexedPosNrmVtxFormat(void) {
    ClearVtxDesc(VTXFMT_MAIN);
    SetVtxAttr(VTXFMT_MAIN, VTXATTR_POS_F32_INDEXED);
    SetVtxAttr(VTXFMT_MAIN, VTXATTR_NRM_S16_INDEXED);
}

/* The decals' format: float positions, 16-bit normals and float texture
 * coordinates, sent directly; flushed. */
static inline void SetDecalVtxFormat(void) {
    ClearVtxDesc(VTXFMT_DECAL);
    SetVtxAttr(VTXFMT_DECAL, VTXATTR_POS_F32);
    SetVtxAttr(VTXFMT_DECAL, VTXATTR_NRM_S16);
    SetVtxAttr(VTXFMT_DECAL, VTXATTR_TEX_F32);
    FlushChannelState();
}

#endif

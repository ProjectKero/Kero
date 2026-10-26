#ifndef GAME_SKYDOME_H
#define GAME_SKYDOME_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

struct SceneView;

/* One sky dome vertex: a position and an s16 texture coordinate with 10
 * fraction bits (DrawSkyDome's GX_VA_TEX0 format). */
typedef struct SkyDomeVertex {
    Vec pos;
    s16 texCoord[2];
} SkyDomeVertex; /* size 0x10 */

/* The level's sky dome (Scene.skyDome), a 0xC0-byte heap object.
 *
 * GenerateDomeConeMesh builds one quarter of the dome: `rings` + 1 rings
 * from `topAngle` (the polar angle of the dome's opening) down to the
 * horizon, plus one skirt ring at `skirtY`, each with `segments` + 1
 * vertices over 90 degrees. DrawSkyDome draws that quarter four times,
 * rotated 90 degrees apart, each with its own texture (texCacheSlots[0..3]),
 * then closes the opening with a triangle strip textured by
 * texCacheSlots[4]. */
typedef struct SkyDome {
    f32 unused00;           /* 0x00: set to 0.1f, never read */
    f32 unused04;           /* 0x04: set to 0.25f, never read */
    f32 radius;             /* 0x08 */
    f32 topAngle;           /* 0x0C: polar angle of the ring around the top opening */
    f32 unused10;           /* 0x10: set from the setup argument, never read */
    f32 centerY;            /* 0x14 */
    f32 skirtY;             /* 0x18: height of the extra ring below the horizon */
    u16 rings;              /* 0x1C */
    u16 segments;           /* 0x1E: per 90-degree quarter */
    u8 pad20[0x4];
    s8 visible;             /* 0x24 */
    u8 pad25;
    s8 depthTest;           /* 0x26: RENDER_OPTION_Z_COMPARE_ENABLE while drawing */
    s8 meshBuilt;           /* 0x27 */
    u8 pad28[0x28];
    u32 textureMask;        /* 0x50: bit n set once texture slot n is assigned; nothing is drawn while 0 */
    s32 texCacheSlots[5];   /* 0x54: [0..3] the four quarters, [4] the top cap; -1 = none */
    s32 extraTexCacheSlot;  /* 0x68: a sixth texture slot (SetSkyDomeTexture index 5), not drawn here */
    u16 capTriangleCount;   /* 0x6C */
    u16 extraIndexCount;     /* 0x6E: always 0, extra index-buffer entries */
    u16 capVertexCount;     /* 0x70 */
    u16 quadCount;          /* 0x72: quads in one quarter */
    u16 indexCount;         /* 0x74 */
    u16 quarterVertexCount; /* 0x76 */
    Vec pos;                /* 0x78 */
    Vec capBoundsMin;       /* 0x84 */
    Vec capBoundsMax;       /* 0x90 */
    Vec quarterBoundsMin;   /* 0x9C */
    Vec quarterBoundsMax;   /* 0xA8 */
    SkyDomeVertex *vertices; /* 0xB4: the cap's vertices, then one quarter's */
    u16 *indices;           /* 0xB8: 4 vertex indices per quad */
    u8 padBC[0x4];
} SkyDome; /* size 0xC0 */

BOOL SetSkyDomeTexture(SkyDome *dome, TexBindingCache *cache, s32 slot, u16 texId);
void DrawSkyDome(struct SceneView *view, SkyDome *dome);
BOOL GenerateDomeConeMesh(SkyDome *dome);
void SetSkyDomeVisible(SkyDome *dome, BOOL visible);
void ReleaseSkyDome(SkyDome *dome);
void ResetSkyDome(SkyDome *dome, s32 rings, s32 segments, f32 radius, f32 unused, f32 centerY, f32 skirtY, f32 topAngle);
SkyDome *CreateSkyDome(s32 rings, s32 segments, f32 radius, f32 unused, f32 centerY, f32 skirtY, f32 topAngle);

#endif

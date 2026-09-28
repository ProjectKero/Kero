#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <stddef.h>
#include <string.h>
#include "game/SkyDome.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawItemListSetup.h"
#include "game/GameHeap.h"
#include "game/GetTextureCacheSlot.h"
#include "game/Message.h"
#include "game/Mtx44Identity.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/SinCosPoly.h"

/**
 * @note Address: 0x8013A4D4
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * Assigns a texture to one of the dome's six texture slots: index 5 is
 * `unk68`, 0-4 are `texCacheSlots`. An assigned slot just has its
 * binding's texture id replaced; an empty one gets a new clamped, linear
 * binding. Marks the slot in `textureMask` and makes the dome visible.
 * Always returns TRUE; no caller reads it.
 */
BOOL SetSkyDomeTexture(SkyDome *dome, TexBindingCache *cache, s32 slot, u16 texId) {
    s32 *slotEntry;
    s32 val;

    if (slot == 5) {
        slotEntry = &dome->unk68;
    } else {
        slotEntry = &dome->texCacheSlots[slot];
    }

    val = *slotEntry;
    if (val < 0) {
        DrawItemListDesc desc;

        memset(&desc, 0, sizeof(DrawItemListDesc));
        desc.defaultChanColor.packed = 0xFFFFFFFF;
        desc.flags |= 0x14A;
        desc.itemCount = 1;
        desc.item.unk8 = texId;
        desc.item.wrapT = GX_CLAMP;
        desc.item.wrapS = GX_CLAMP;
        desc.item.minFilt = GX_LINEAR;
        desc.item.magFilt = GX_LINEAR;
        desc.item.unk11 = 0;

        *slotEntry = AppendTextureCacheEntryIndex(cache, &desc);
    } else {
        DrawItemList *list = GetTextureCacheSlot(cache, val);

        list->items->unk8 = texId;
    }
    dome->textureMask |= 1 << slot;
    dome->visible = TRUE;
    return TRUE;
}

/**
 * @note Address: 0x8013A5B8
 * @note Size: 0x304
 * @note Match: 100% (fuzzy)
 *
 * Draws the dome unlit with depth writes off, building its mesh on first
 * use. Each textured quarter is drawn as quads, rotated a further 90
 * degrees about Y, then the top cap as one triangle strip; both are
 * translated to `pos`.
 */
void DrawSkyDome(struct SceneView *view, SkyDome *dome) {
    AlignedMtx44 mtx;
    s32 i;
    s32 j;

    if (!dome->visible || dome->textureMask == 0) {
        return;
    }
    if (!dome->meshBuilt) {
        if (!GenerateDomeConeMesh(dome)) {
            return;
        }
        dome->meshBuilt = TRUE;
    }

    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, dome->depthTest != 0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, GX_LEQUAL);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);

    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
    GXSetArray(GX_VA_POS, &dome->vertices[dome->capVertexCount].pos, sizeof(SkyDomeVertex));
    GXSetArray(GX_VA_TEX0, dome->vertices[dome->capVertexCount].texCoord, sizeof(SkyDomeVertex));

    for (i = 0; i < 4; i++) {
        if (dome->texCacheSlots[i] >= 0) {
            u16 *quad;

            RotYToMtx44(mtx.m, 3.1415927f * (f32) i / 2.0f);
            mtx.m[3][0] = dome->pos.x;
            mtx.m[3][1] = dome->pos.y;
            mtx.m[3][2] = dome->pos.z;
            SetChannelMtx(0, mtx.m);
            BindTextTexture(dome->texCacheSlots[i]);
            FlushChannelState();

            GXBegin(GX_QUADS, GX_VTXFMT0, dome->quadCount * 4);
            quad = dome->indices;
            for (j = 0; j < dome->quadCount; j++) {
                GXPosition1x16(quad[0]);
                GXTexCoord1x16(quad[0]);
                GXPosition1x16(quad[1]);
                GXTexCoord1x16(quad[1]);
                GXPosition1x16(quad[2]);
                GXTexCoord1x16(quad[2]);
                GXPosition1x16(quad[3]);
                GXTexCoord1x16(quad[3]);
                quad += 4;
            }
            GXEnd();
        }
    }

    if (dome->texCacheSlots[4] >= 0) {
        Mtx44Identity(mtx.m);
        mtx.m[3][0] = dome->pos.x;
        mtx.m[3][1] = dome->pos.y;
        mtx.m[3][2] = dome->pos.z;
        SetChannelMtx(0, mtx.m);
        BindTextTexture(dome->texCacheSlots[4]);
        FlushChannelState();

        GXSetArray(GX_VA_POS, &dome->vertices[0].pos, sizeof(SkyDomeVertex));
        GXSetArray(GX_VA_TEX0, dome->vertices[0].texCoord, sizeof(SkyDomeVertex));
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, dome->capVertexCount);
        for (j = 0; j < dome->capVertexCount; j++) {
            GXPosition1x16(j);
            GXTexCoord1x16(j);
        }
        GXEnd();
    }

    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, TRUE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, TRUE);
}

/* Stores `value` into `*out` as an s16 with 10 fraction bits, through the
 * GQR6 format GenerateDomeConeMesh programs (OSFastCast.h's technique). */
static inline void StoreTexCoord(register f32 value, register s16 *out) {
    asm { psq_st value, 0(out), 1, 6 }
}

static inline void SetSkyDomeVertex(SkyDomeVertex *vtx, Vec *pos, f32 s, f32 t) {
    vtx->pos = *pos;
    StoreTexCoord(s, &vtx->texCoord[0]);
    StoreTexCoord(t, &vtx->texCoord[1]);
}

/**
 * @note Address: 0x8013A8BC
 * @note Size: 0x710
 * @note Match: 98.67% (fuzzy)
 *
 * Builds the dome's mesh into two fresh heap buffers, tracking an
 * axis-aligned bounding box for each part:
 *  - the top cap: `segments` * 4 vertices around the ring at `topAngle`,
 *    ordered as a zigzag triangle strip (one from each end of the circle
 *    per step, plus the middle vertex when the ends meet), with texture
 *    coordinates projected straight down onto the unit square (the middle
 *    vertex's s leaves out the 0.5 scale);
 *  - one quarter: `rings` + 2 rings of `segments` + 1 vertices over 90
 *    degrees, from `topAngle` to the horizon plus a skirt ring at `skirtY`,
 *    s following the angle and t the ring, and `quadCount` quads between
 *    them.
 * Returns FALSE if either allocation fails.
 *
 * Texture coordinates go out through GQR6, which this function sets to
 * s16 with 10 fraction bits; `mtspr` and the quantized `psq_st` are the
 * two instructions with no C spelling.
 *
 * NonMatching: only the index loop's registers differ. Retail keeps a
 * second copy of `idx` that advances alongside it and copies `base`'s
 * zero from `ring`; no natural loop shape found yet reproduces either.
 */
BOOL GenerateDomeConeMesh(SkyDome *dome) {
    u16 *idx;
    SkyDomeVertex *vtx;
    f32 segStep;
    f32 capY;
    f32 capRadius;
    f32 angleLo;
    f32 angleHi;
    s32 ring;
    s32 seg;

    dome->capVertexCount = dome->segments * 4;
    dome->capTriangleCount = dome->capVertexCount - 2;
    dome->unk6E = 0;
    dome->quarterVertexCount = (dome->rings + 2) * (dome->segments + 1);
    dome->quadCount = (dome->rings + 1) * dome->segments;
    dome->indexCount = dome->quadCount * 4;

    dome->capBoundsMin.x = 3.4028235e+38f;
    dome->capBoundsMin.y = 3.4028235e+38f;
    dome->capBoundsMin.z = 3.4028235e+38f;
    dome->capBoundsMax.x = -3.4028235e+38f;
    dome->capBoundsMax.y = -3.4028235e+38f;
    dome->capBoundsMax.z = -3.4028235e+38f;
    dome->quarterBoundsMin.x = 3.4028235e+38f;
    dome->quarterBoundsMin.y = 3.4028235e+38f;
    dome->quarterBoundsMin.z = 3.4028235e+38f;
    dome->quarterBoundsMax.x = -3.4028235e+38f;
    dome->quarterBoundsMax.y = -3.4028235e+38f;
    dome->quarterBoundsMax.z = -3.4028235e+38f;

    if (dome->vertices != NULL) {
        GameHeapFree(dome->vertices);
        dome->vertices = NULL;
    }
    if (dome->indices != NULL) {
        GameHeapFree(dome->indices);
        dome->indices = NULL;
    }
    dome->vertices = GameHeapAlloc((dome->quarterVertexCount + dome->capVertexCount) * sizeof(SkyDomeVertex));
    dome->indices = GameHeapAlloc((dome->indexCount + dome->unk6E) * sizeof(u16));

    if (dome->vertices == NULL || (idx = dome->indices) == NULL) {
        return FALSE;
    }
    vtx = dome->vertices;

    {
        register u32 gqr = 0x0A070A07;

        asm { mtspr GQR6, gqr }
    }

    segStep = 1.5707964f / (f32) dome->segments;
    {
        f32 c, s;
        Vec p;

        SinCosPoly(&s, &c, dome->topAngle);
        capY = dome->radius * c + dome->centerY;
        capRadius = dome->radius * s;

        for (angleLo = 0.0f, angleHi = 6.2831855f - segStep; angleLo < angleHi; angleLo += segStep, angleHi -= segStep) {
            SinCosPoly(&s, &c, angleLo);
            p.x = capRadius * s;
            p.y = capY;
            p.z = capRadius * c;
            if (dome->capBoundsMin.x > p.x) {
                dome->capBoundsMin.x = p.x;
            }
            if (dome->capBoundsMin.z > p.z) {
                dome->capBoundsMin.z = p.z;
            }
            if (dome->capBoundsMax.x < p.x) {
                dome->capBoundsMax.x = p.x;
            }
            if (dome->capBoundsMax.z < p.z) {
                dome->capBoundsMax.z = p.z;
            }
            SetSkyDomeVertex(&vtx[0], &p, 0.5f + 0.5f * p.x / capRadius, 0.5f + -0.5f * p.z / capRadius);

            SinCosPoly(&s, &c, angleHi);
            p.x = capRadius * s;
            p.y = capY;
            p.z = capRadius * c;
            if (dome->capBoundsMin.x > p.x) {
                dome->capBoundsMin.x = p.x;
            }
            if (dome->capBoundsMin.z > p.z) {
                dome->capBoundsMin.z = p.z;
            }
            if (dome->capBoundsMax.x < p.x) {
                dome->capBoundsMax.x = p.x;
            }
            if (dome->capBoundsMax.z < p.z) {
                dome->capBoundsMax.z = p.z;
            }
            SetSkyDomeVertex(&vtx[1], &p, 0.5f + 0.5f * p.x / capRadius, 0.5f + -0.5f * p.z / capRadius);

            vtx += 2;
        }

        if (angleLo == angleHi) {
            SinCosPoly(&s, &c, angleHi);
            p.x = capRadius * s;
            p.y = capY;
            p.z = capRadius * c;
            if (dome->capBoundsMin.x > p.x) {
                dome->capBoundsMin.x = p.x;
            }
            if (dome->capBoundsMin.z > p.z) {
                dome->capBoundsMin.z = p.z;
            }
            if (dome->capBoundsMax.x < p.x) {
                dome->capBoundsMax.x = p.x;
            }
            if (dome->capBoundsMax.z < p.z) {
                dome->capBoundsMax.z = p.z;
            }
            SetSkyDomeVertex(vtx, &p, 0.5f + p.x / capRadius, 0.5f + -0.5f * p.z / capRadius);
            vtx++;
        }
    }
    dome->capBoundsMax.y = capY;
    dome->capBoundsMin.y = capY;

    for (ring = 0; ring < dome->rings + 2; ring++) {
        f32 t;
        f32 c, s;
        f32 ringY;
        f32 ringRadius;
        f32 segAngle;

        segAngle = 0.0f;
        SinCosPoly(&s, &c, dome->topAngle + (f32) ring * (1.5707964f - dome->topAngle) / (f32) dome->rings);
        if (ring < dome->rings + 1) {
            ringY = dome->radius * c + dome->centerY;
            ringRadius = dome->radius * s;
        } else {
            ringY = dome->skirtY;
            ringRadius = dome->radius;
        }
        t = (f32) ring / (f32) (dome->rings + 1);
        if (dome->quarterBoundsMin.y > ringY) {
            dome->quarterBoundsMin.y = ringY;
        }
        if (dome->quarterBoundsMax.y < ringY) {
            dome->quarterBoundsMax.y = ringY;
        }

        for (seg = 0; seg < dome->segments + 1; seg++, vtx++) {
            f32 u;
            f32 x;
            f32 z;

            SinCosPoly(&s, &c, segAngle);
            u = segAngle / 1.5707964f;
            x = ringRadius * s;
            z = ringRadius * c;
            if (dome->quarterBoundsMin.x > x) {
                dome->quarterBoundsMin.x = x;
            }
            if (dome->quarterBoundsMin.z > z) {
                dome->quarterBoundsMin.z = z;
            }
            if (dome->quarterBoundsMax.x < x) {
                dome->quarterBoundsMax.x = x;
            }
            if (dome->quarterBoundsMax.z < z) {
                dome->quarterBoundsMax.z = z;
            }
            vtx->pos.x = x;
            vtx->pos.y = ringY;
            vtx->pos.z = z;
            StoreTexCoord(u, &vtx->texCoord[0]);
            StoreTexCoord(t, &vtx->texCoord[1]);
            segAngle += segStep;
        }
    }

    {
        s32 ringVertexCount = dome->segments + 1;
        s32 base;

        for (ring = base = 0; ring < dome->rings + 1; ring++) {
            s32 next = base + ringVertexCount;

            for (seg = 0; seg < dome->segments; seg++, next++) {
                idx[0] = base + seg;
                idx[1] = base + seg + 1;
                idx[2] = next + 1;
                idx[3] = next;
                idx += 4;
            }
            base += ringVertexCount;
        }
    }

    DCFlushRange(dome->vertices, (dome->capVertexCount + dome->quarterVertexCount) * sizeof(SkyDomeVertex));
    return TRUE;
}

/**
 * @note Address: 0x8013AFCC
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 */
void SetSkyDomeVisible(SkyDome *dome, BOOL visible) {
    dome->visible = visible;
}

/**
 * @note Address: 0x8013AFD4
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * Frees the mesh and empties every texture slot. The slot scan that
 * would release each slot's binding runs after the slots were already
 * reset to -1, so it never does anything; retail keeps it. Its pointer
 * walks the dome itself with `texCacheSlots`' offset applied per load,
 * which is retail's shape.
 */
void ReleaseSkyDome(SkyDome *dome) {
    s32 i;
    void *base;
    u8 *p;

    if (dome->vertices != NULL) {
        GameHeapFree(dome->vertices);
        dome->vertices = NULL;
    }
    if (dome->indices != NULL) {
        GameHeapFree(dome->indices);
        dome->indices = NULL;
    }

    dome->texCacheSlots[0] = -1;
    dome->texCacheSlots[1] = -1;
    dome->texCacheSlots[2] = -1;
    dome->texCacheSlots[3] = -1;
    dome->texCacheSlots[4] = -1;

    base = g_renderState.texBindingCache;
    p = (u8 *) dome;
    for (i = 0; i < 5; i++, p += 4) {
        s32 slot = *(s32 *) (p + offsetof(SkyDome, texCacheSlots));
        if (slot >= 0) {
            s32 *entry = (s32 *) GetTextureCacheSlot(base, slot);
            *entry = -1;
        }
    }

    dome->pos.x = 0.0f;
    dome->pos.y = 0.0f;
    dome->pos.z = 0.0f;
    dome->unk68 = -1;
    dome->textureMask = 0;
    dome->meshBuilt = FALSE;
}

/**
 * @note Address: 0x8013B0A4
 * @note Size: 0x1A8
 * @note Match: 100% (fuzzy)
 *
 * Re-initializes an existing dome with a new shape: CreateSkyDome's body,
 * including its dead buffer frees and slot scan, without the allocation.
 * Declaring `i` before `base` and `p`, as in ReleaseSkyDome, gives
 * retail's register assignment.
 */
void ResetSkyDome(SkyDome *dome, s32 rings, s32 segments, f32 radius, f32 unk10, f32 centerY, f32 skirtY, f32 topAngle) {
    s32 i;
    void *base;
    u8 *p;

    if (dome->vertices != NULL) {
        GameHeapFree(dome->vertices);
        dome->vertices = NULL;
    }
    if (dome->indices != NULL) {
        GameHeapFree(dome->indices);
        dome->indices = NULL;
    }

    memset(dome, 0, sizeof(SkyDome));

    dome->unk00 = 0.1f;
    dome->unk04 = 0.25f;

    if (dome->vertices != NULL) {
        GameHeapFree(dome->vertices);
        dome->vertices = NULL;
    }
    if (dome->indices != NULL) {
        GameHeapFree(dome->indices);
        dome->indices = NULL;
    }

    dome->texCacheSlots[0] = -1;
    dome->texCacheSlots[1] = -1;
    dome->texCacheSlots[2] = -1;
    dome->texCacheSlots[3] = -1;
    dome->texCacheSlots[4] = -1;

    base = g_renderState.texBindingCache;
    p = (u8 *) dome;
    for (i = 0; i < 5; i++, p += 4) {
        s32 slot = *(s32 *) (p + offsetof(SkyDome, texCacheSlots));
        if (slot >= 0) {
            s32 *entry = (s32 *) GetTextureCacheSlot(base, slot);
            *entry = -1;
        }
    }

    dome->pos.x = 0.0f;
    dome->pos.y = 0.0f;
    dome->pos.z = 0.0f;
    dome->unk68 = -1;
    dome->textureMask = 0;
    dome->meshBuilt = FALSE;

    dome->radius = radius;
    dome->topAngle = topAngle;
    dome->unk10 = unk10;
    dome->centerY = centerY;
    dome->skirtY = skirtY;
    dome->rings = rings;
    dome->segments = segments;
}

/**
 * @note Address: 0x8013B24C
 * @note Size: 0x1C4
 * @note Match: 100% (fuzzy)
 *
 * Allocates and initializes a dome; InitScene stores it into
 * Scene.skyDome. The buffer frees and the slot scan are dead on a zeroed
 * object, but retail has them. Returns NULL if the allocation fails.
 */
SkyDome *CreateSkyDome(s32 rings, s32 segments, f32 radius, f32 unk10, f32 centerY, f32 skirtY, f32 topAngle) {
    s32 i;
    void *base;
    u8 *p;
    SkyDome *dome = GameHeapAlloc(sizeof(SkyDome));

    if (dome != NULL) {
        memset(dome, 0, sizeof(SkyDome));

        if (dome->vertices != NULL) {
            GameHeapFree(dome->vertices);
            dome->vertices = NULL;
        }
        if (dome->indices != NULL) {
            GameHeapFree(dome->indices);
            dome->indices = NULL;
        }

        memset(dome, 0, sizeof(SkyDome));

        dome->unk00 = 0.1f;
        dome->unk04 = 0.25f;

        if (dome->vertices != NULL) {
            GameHeapFree(dome->vertices);
            dome->vertices = NULL;
        }
        if (dome->indices != NULL) {
            GameHeapFree(dome->indices);
            dome->indices = NULL;
        }

        dome->texCacheSlots[0] = -1;
        dome->texCacheSlots[1] = -1;
        dome->texCacheSlots[2] = -1;
        dome->texCacheSlots[3] = -1;
        dome->texCacheSlots[4] = -1;

        base = g_renderState.texBindingCache;
        p = (u8 *) dome;
        for (i = 0; i < 5; i++, p += 4) {
            s32 slot = *(s32 *) (p + offsetof(SkyDome, texCacheSlots));
            if (slot >= 0) {
                s32 *entry = (s32 *) GetTextureCacheSlot(base, slot);
                *entry = -1;
            }
        }

        dome->pos.x = 0.0f;
        dome->pos.y = 0.0f;
        dome->pos.z = 0.0f;
        dome->unk68 = -1;
        dome->textureMask = 0;
        dome->meshBuilt = FALSE;

        dome->radius = radius;
        dome->topAngle = topAngle;
        dome->unk10 = unk10;
        dome->centerY = centerY;
        dome->skirtY = skirtY;
        dome->rings = rings;
        dome->segments = segments;
    }

    return dome;
}

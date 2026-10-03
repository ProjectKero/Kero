#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/gx.h>
#include "game/DrawOctreeDecal.h"
#include "game/DrawEngineFlush.h"
#include "game/IndexedElementArray.h"
#include "game/Message.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include "game/DrawChampionTrailMarkerDecal.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/Vec3NormalizeH.h"
#include "game/AlignedVec4.h"


/* Sends one decal vertex: its position, its normal, and a texture
 * coordinate projected straight down onto the decal's square. */
static inline void SendDecalVertex(ClipVertex *v, OctreeDecal *decal, f32 uvScale) {
    Vec d;
    f32 half = 0.5f;

    GXPosition3f32(v->pos.x, v->pos.y, v->pos.z);
    GXNormal3s16(v->normal.x, v->normal.y, v->normal.z);
    SubVec(&d, &v->pos, &decal->pos);
    GXTexCoord2f32(d.x * uvScale + half, -d.z * uvScale + half);
}

/**
 * @note Address: 0x8004E2DC
 * @note Size: 0x298
 * @note Match: 100.00% (fuzzy)
 *
 * Draws the faces the decal's clip collected (MeshFaceRecords: a vertex
 * count, then the vertices) with the decal's texture, mapping the square
 * of half-width `radius` around `pos` in the XZ plane onto the texture.
 */
void DrawOctreeDecal(OctreeDecal *decal) {
    IndexedElementArray *faces = decal->vertices;
    s32 *words;
    s32 count;
    s32 i;
    s32 kind;
    s32 n;
    f32 uvScale;

    count = faces->count;
    if (count != 0) {
        uvScale = 0.5f / decal->radius;
        words = (s32 *) faces->data;
        BindTextTexture(decal->textureId);
        ClearVtxDesc(GX_VTXFMT7);
        SetVtxAttr(GX_VTXFMT7, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        for (i = 0; i < count; i += kind * sizeof(ClipVertex) / sizeof(s32) + 1) {
            kind = *words++;
            switch (kind) {
            case 3:
                GXBegin(GX_TRIANGLES, GX_VTXFMT7, 3);
                for (n = 0; n < 3; n++) {
                    SendDecalVertex((ClipVertex *) words, decal, uvScale);
                    words += sizeof(ClipVertex) / sizeof(s32);
                }
                GXEnd();
                break;
            case 4:
                GXBegin(GX_QUADS, GX_VTXFMT7, 4);
                for (n = 0; n < 4; n++) {
                    SendDecalVertex((ClipVertex *) words, decal, uvScale);
                    words += sizeof(ClipVertex) / sizeof(s32);
                }
                GXEnd();
                break;
            }
        }
    }
}

/* Not yet decompiled elsewhere (real address 0x800C98C0) - real 4-argument
 * shape confirmed via direct disasm at this exact call site (only r3/r4/r5/r6
 * are actually live going into the `bl`; every other register m2c's own
 * first-cut guessed as an "argument" here is a leftover dead value from the
 * preceding math, the same "value already in a register" m2c artifact class
 * already documented on several sibling functions in this project). Takes a
 * pointer to a 24-float "6 signed axis planes" struct (3 orthonormal basis
 * vectors - this function's own "right"/"up"/view axis `c` - and their
 * negations, each padded to a 4-float group whose 4th slot holds a
 * `scale - dot(axis, referencePoint)` scalar) - looks like an oriented-
 * bounding-volume or frustum-plane setup, not confirmed further since it's
 * out of this function's own scope. */

/**
 * @note Address: 0x8004E574
 * @note Size: 0x51C
 * @note Match: 55.62% (fuzzy)
 *
 * Champion mode's per-frame "trail marker" decal draw helper - the OTHER
 * paired-single GX callee of game/LevelStateUpdate.c's own UpdateLevelState
 * (see that file's own top comment; called right before the sibling
 * DrawChampionAimRibbon as `DrawChampionTrailMarkerDecal(trail, ctx+0x318, ctx+0x354, ctx+0x360,
 * packed, lbl_8029C8DC)`).
 *
 * First builds an orthonormal decal-projection basis from `a`/`b`/`c`: a
 * "right" axis via Gram-Schmidt (`normalize(delta - c*dot(c,delta))` where
 * `delta = b - a`, real Gekko paired-single math, hand-transcribed from
 * disasm) orthogonal to the given `c` axis, then an "up" axis via
 * `cross(c, right)` (the SAME real cross-product shuffle idiom already
 * landed in game/ComputeTriangleNormal.c/game/DrawChampionAimRibbon.c -
 * `ps_merge10`/`ps_msub`/`ps_merge11`/`ps_merge01`/`ps_neg`). Packs
 * `{-right,-up,right,up,-c,c}` (each padded to a 4-float group whose 4th
 * slot is `scale - dot(axis, b)`) into a local 24-float struct and forwards
 * it, along with `g_scene`'s own `+0x1C` field and `widget`, to the
 * still-undecompiled `SetGqr6AndCullOctree` (real 4-argument call, confirmed via
 * disasm - every other m2c-guessed "argument" here was a dead leftover
 * register, not a real one).
 *
 * If `widget->8` (a point count) is > 0: sets up a render state (identity
 * channel matrix, a message-texture-cache slot bound from `packed` via
 * `GetTextureCacheSlot(g_renderState+0x1168, g_levelData->0x520)`, a
 * fixed slot-7 additive TEV preset), then walks `widget->0x14`'s own
 * variable-length record list: each record starts with a `kind` word (3 or
 * 4, anything else silently stops the whole walk - no `default` case, real
 * retail has no fallback here) followed by `kind` vertices of a real 0x14-
 * byte-stride `{Vec pos; s16 u,v,w;}` shape, GXBegin'ing a
 * `GX_TRIANGLES`/`GX_QUADS` primitive and, per vertex, forwarding `pos`
 * raw, then `u,v,w` raw as s16, then 2 MORE floats: `0.5f - 0.5f/scale *
 * dot(pos - b, right)` and the same with `up` - a real texture-decal UV
 * projection using the SAME `right`/`up` basis just computed (the compiler
 * happens to keep these resident in the same stack slots the earlier
 * Gram-Schmidt/cross-product math used, confirmed via disasm - not two
 * independent computations). Finishes with `SetRenderOption
 * (RENDER_OPTION_DEPTH_BIAS, 0)`.
 *
 * Confirmed via full ground-truth disasm - m2c fails outright on this
 * function's own dynamic stack-realignment prologue (same class as
 * game/fn_80088198.c/game/DrawChampionAimRibbon.c). NonMatching, first cut - every
 * field/global/call and asm block verified against disasm instruction-by-
 * instruction; not yet raw_bytes_match-verified given the size, and (same
 * as DrawChampionAimRibbon.c) the register/stack-slot allocation around the many
 * spill/reload round-trips is not expected to land exact on a first pass.
 */
void DrawChampionTrailMarkerDecal(void *widget, void *a, void *b, void *c, s32 packed, f32 scale) {
    AlignedVec4 rightVec; /* Gram-Schmidt "right" axis, normalized in place below */
    f32 upVec[4]; /* cross(c, rightVec.v) */
    f32 billboard[24]; /* {-right,-up,right,up,-c,c}, each padded to 4 floats (4th = scale-dot(axis,b)) */
    s32 count;

    {
        /* delta = b - a; rightVec.v = delta - c * dot(c, delta) (Gram-Schmidt
         * projection of delta onto the plane perpendicular to c) - real
         * Gekko paired-single math, hand-transcribed from disasm. */
        register void *aP = a;
        register void *bP = b;
        register void *cP = c;
        register f32 *rv = rightVec.v;
        register f32 ps0, ps1, ps2, ps3, ps4, ps5;
        asm {
            psq_l ps2, 0(aP), 1, 0
            psq_l ps4, 0(bP), 1, 0
            psq_l ps3, 8(bP), 1, 0
            psq_l ps0, 8(aP), 1, 0
            ps_sub ps4, ps4, ps2
            ps_sub ps3, ps3, ps0
            psq_l ps5, 0(cP), 0, 0
            psq_l ps2, 8(cP), 1, 0
            ps_mul ps5, ps5, ps4
            psq_l ps1, 0(cP), 0, 0
            ps_mr ps0, ps2
            ps_madd ps2, ps2, ps3, ps5
            ps_sum0 ps5, ps2, ps5, ps5
            ps_muls0 ps1, ps1, ps5
            ps_muls0 ps0, ps0, ps5
            ps_sub ps2, ps4, ps1
            ps_sub ps1, ps3, ps0
            psq_st ps2, 0(rv), 0, 0
            psq_st ps1, 8(rv), 1, 0
        }
    }

    NormalizeVec3(rightVec.v);

    {
        /* upVec = cross(c, rightVec.v) - same real shuffle idiom as
         * game/ComputeTriangleNormal.c/game/DrawChampionAimRibbon.c. Then packs
         * {-right,-up,right,up,-c,c} into `billboard` (16-byte groups),
         * and - in the SAME continuous instruction stream (no real call
         * happens between the two in retail, so this stays ONE asm block
         * rather than 2 - splitting it loses every register value across
         * the boundary) - fills each group's 4th ("w") float with
         * `scale - dot(axis, b)`, real Gekko paired-single dot-product-via-
         * ps_sum0 math, hand-transcribed from disasm. */
        register void *bP = b;
        register void *cP = c;
        register f32 *rv = rightVec.v;
        register f32 *uv = upVec;
        register f32 *bb = billboard;
        register f32 sc = scale;
        register s32 gr0, gr1;
        register f32 ps0, ps1, ps2, ps3, ps4, ps5, ps6, ps7, ps8, ps9, ps10, ps11, ps12, ps13, ps14;
        asm {
            psq_l ps1, 0(rv), 0, 0
            lfs ps13, 8(cP)
            psq_l ps5, 0(cP), 0, 0
            ps_merge10 ps0, ps1, ps1
            lfs ps14, 8(rv)
            ps_mul ps13, ps1, ps13
            ps_muls0 ps1, ps1, ps5
            lfs ps2, 0(rv)
            lfs ps3, 4(rv)
            ps_msub ps13, ps5, ps14, ps13
            stfs ps14, 0x28(bb)
            ps_msub ps5, ps5, ps0, ps1
            fneg ps4, ps2
            stfs ps2, 0x20(bb)
            ps_merge11 ps1, ps13, ps13
            ps_merge01 ps5, ps13, ps5
            stfs ps3, 0x24(bb)
            fneg ps3, ps3
            psq_st ps1, 0(uv), 1, 0
            fneg ps0, ps14
            ps_neg ps5, ps5
            lfs ps10, 0(uv)
            stfs ps0, 8(bb)
            fneg ps2, ps10
            psq_l ps9, 0x20(bb), 0, 0
            psq_st ps5, 4(uv), 0, 0
            psq_l ps6, 8(bb), 1, 0
            lfs ps5, 4(uv)
            lfs ps7, 8(uv)
            fneg ps1, ps5
            stfs ps4, 0(bb)
            fneg ps0, ps7
            psq_l ps8, 0x28(bb), 1, 0
            stfs ps3, 4(bb)
            stfs ps0, 0x18(bb)
            psq_l ps3, 0(bb), 0, 0
            stfs ps7, 0x38(bb)
            psq_l ps7, 0x18(bb), 1, 0
            stfs ps2, 0x10(bb)
            psq_l ps2, 0x38(bb), 1, 0
            stfs ps1, 0x14(bb)
            stfs ps10, 0x30(bb)
            psq_l ps1, 0x10(bb), 0, 0
            stfs ps5, 0x34(bb)
            lfs ps0, 0(cP)
            psq_l ps10, 0x30(bb), 0, 0
            fneg ps0, ps0
            stfs ps0, 0x40(bb)
            lfs ps0, 4(cP)
            fneg ps0, ps0
            stfs ps0, 0x44(bb)
            lfs ps0, 8(cP)
            psq_l ps12, 0x40(bb), 0, 0
            fneg ps0, ps0
            stfs ps0, 0x48(bb)
            lwz gr0, 0(cP)
            lwz gr1, 4(cP)
            psq_l ps11, 0x48(bb), 1, 0
            stw gr0, 0x50(bb)
            stw gr1, 0x54(bb)
            lwz gr0, 8(cP)
            stw gr0, 0x58(bb)
            psq_l ps5, 0(bP), 0, 0
            psq_l ps4, 8(bP), 1, 0
            ps_mul ps3, ps3, ps5
            ps_mul ps1, ps1, ps5
            ps_mul ps9, ps9, ps5
            ps_mul ps10, ps10, ps5
            ps_madd ps6, ps6, ps4, ps3
            ps_madd ps7, ps7, ps4, ps1
            ps_madd ps8, ps8, ps4, ps9
            ps_madd ps2, ps2, ps4, ps10
            ps_mul ps12, ps12, ps5
            ps_sum0 ps3, ps6, ps3, ps3
            ps_sum0 ps1, ps7, ps1, ps1
            ps_sum0 ps9, ps8, ps9, ps9
            ps_sum0 ps10, ps2, ps10, ps10
            ps_madd ps11, ps11, ps4, ps12
            fsubs ps3, sc, ps3
            fsubs ps2, sc, ps1
            fsubs ps1, sc, ps9
            fsubs ps0, sc, ps10
            stfs ps3, 0xc(bb)
            ps_sum0 ps12, ps11, ps12, ps12
            stfs ps2, 0x1c(bb)
            stfs ps1, 0x2c(bb)
            stfs ps0, 0x3c(bb)
            psq_l ps2, 0x50(bb), 0, 0
            fsubs ps0, sc, ps12
            psq_l ps1, 0x58(bb), 1, 0
            ps_mul ps2, ps2, ps5
            stfs ps0, 0x4c(bb)
            ps_madd ps1, ps1, ps4, ps2
            ps_sum0 ps2, ps1, ps2, ps2
            fsubs ps0, sc, ps2
            stfs ps0, 0x5c(bb)
        }
    }

    SetGqr6AndCullOctree(g_scene->field0x1C, 6, (Plane *) billboard, widget);

    count = *(s32 *) ((u8 *) widget + 8);
    if (count > 0) {
        u8 *list = *(u8 **) ((u8 *) widget + 0x14);
        Mtx44 mtx;
        s32 texCacheIndex;
        f32 uvScale; /* 0.5f / scale, persistent for the whole vertex walk below */
        f32 uvHalf; /* 0.5f, persistent (loop-invariant) for the whole vertex walk below */
        s32 i;

        Mtx44Identity(mtx);
        SetChannelMtx(0, mtx);
        texCacheIndex = *(s32 *) ((u8 *) g_levelData + 0x520);
        *(s32 *) GetTextureCacheSlot(g_renderState.texBindingCache, texCacheIndex) = packed;
        BindTextTexture(texCacheIndex);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        ClearVtxDesc(7);
        SetVtxAttr(GX_VTXFMT7, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT7, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();

        uvScale = 0.5f / scale;
        uvHalf = 0.5f;
        i = 0;
        while (i < count) {
            s32 kind = *(s32 *) list;
            list += 4;

            /* No default case - retail's own switch has none either; any
             * kind other than 3/4 silently stops the whole record walk
             * below (the loop's own `i` never advances past this point). */
            if (kind == 3 || kind == 4) {
                u8 *vert = list;
                s32 n = kind;

                GXBegin(kind == 3 ? GX_TRIANGLES : GX_QUADS, GX_VTXFMT7, kind);

                do {
                    /* raw position + s16 uvw, real retail FIFO writes -
                     * no established GXPosition/GXTexCoord helper matches
                     * this exact 3f32+3s16 shape, so written directly via
                     * the shared WGPIPE address like this project's other
                     * "no matching helper" call sites. */
                    *(f32 *) 0xCC008000 = *(f32 *) (vert + 0);
                    *(f32 *) 0xCC008000 = *(f32 *) (vert + 4);
                    *(f32 *) 0xCC008000 = *(f32 *) (vert + 8);
                    *(s16 *) 0xCC008000 = *(s16 *) (vert + 0xC);
                    *(s16 *) 0xCC008000 = *(s16 *) (vert + 0xE);
                    *(s16 *) 0xCC008000 = *(s16 *) (vert + 0x10);

                    /* decal UV: 0.5f - 0.5f/scale * dot(vert-b, right/up) -
                     * real Gekko paired-single dot-product math, hand-
                     * transcribed from disasm; `right`/`up` are the SAME
                     * basis vectors computed above (retail keeps them
                     * resident in the same stack slots, confirmed via
                     * disasm - not recomputed). */
                    {
                        register u8 *vp = vert;
                        register void *bP = b;
                        register f32 *rv = rightVec.v;
                        register f32 *uv2 = upVec;
                        register f32 uvS = uvScale;
                        register f32 halfC = uvHalf;
                        register u8 *wg = (u8 *) 0xCC008000;
                        register f32 ps0, ps1, ps2, ps3, ps4, ps5, ps6, ps7;
                        asm {
                            psq_l ps3, 0(vp), 0, 0
                            psq_l ps0, 0(bP), 0, 0
                            psq_l ps1, 8(vp), 1, 0
                            ps_sub ps3, ps3, ps0
                            psq_l ps0, 8(bP), 1, 0
                            psq_l ps6, 0(rv), 0, 0
                            ps_sub ps1, ps1, ps0
                            psq_l ps0, 8(rv), 1, 0
                            ps_mul ps7, ps3, ps6
                            psq_l ps5, 0(uv2), 0, 0
                            ps_mul ps6, ps3, ps5
                            ps_madd ps3, ps1, ps0, ps7
                            psq_l ps4, 8(uv2), 1, 0
                            ps_madd ps0, ps1, ps4, ps6
                            ps_sum0 ps7, ps3, ps7, ps7
                            ps_sum0 ps6, ps0, ps6, ps6
                            fneg ps1, ps7
                            fneg ps0, ps6
                            fmadds ps1, uvS, ps1, halfC
                            fmadds ps0, uvS, ps0, halfC
                            stfs ps1, 0(wg)
                            stfs ps0, 0(wg)
                        }
                    }

                    vert += 0x14;
                    n--;
                } while (n != 0);
                GXEnd();

                list = vert;
            }

            i += (kind * 0x14) / 4 + 1;
        }

        SetRenderOption(RENDER_OPTION_DEPTH_BIAS, 0U);
    }
}

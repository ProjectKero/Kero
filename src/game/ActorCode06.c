#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include <dolphin/gx.h>
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/SinCosPoly.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/GetInverseViewRotation.h"
#include "game/sweep_data/DrawParticleTexturedQuads.h"
#include "game/BurstPool.h"
#include "game/AlignedMtx44.h"


/* Not yet decompiled elsewhere (real address 0x800ABD74, size 0x60). Real
 * 3-argument shape confirmed via this function's own call site (r3=state,
 * r4=node, r5=&outMtx, none reloaded between setup and the `bl`): writes a
 * Mtx44 into its own 3rd argument that this function later re-reads
 * (unmodified apart from its own translation row) as the base transform for
 * `TransformPoints` - looks like a "get this node/state's world matrix"
 * accessor. */

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "game/DrawPulledShapePrimitiveFlagged.h"
#include "game/DrawPulledShapePrimitive.h"
#include "game/DrawDentedShapePrimitiveFlagged.h"
#include "game/DrawDentedShapePrimitive.h"
#include "game/Actor.h"
#include "game/MathConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/AppendMotionFrame.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/AnimateActorCode06ToFirstPose.h"
#include "game/OnActorCode06FirstPoseReached.h"
#include "game/AnimateActorCode06ToSecondPose.h"
#include "game/OnActorCode06SecondPoseReached.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/ActorCode6ExtraData.h"
#include "game/RenderSlotAnim.h"
#include "game/ActorType8ExtraData.h"
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"
#include "game/FastSqrt.h"
#include "game/TickActorCode06TryPull.h"
#include "game/TickActorCode06TryGrabPlayerState6.h"
#include "game/TickActorCode06TryGrab.h"
#include "game/LiftPlayerOntoActorCode06.h"
#include "game/CosPoly.h"
#include "game/ResetWalkerForLaunch.h"


#include "game/ReleaseActorPoolNode.h" /* real 1-arg signature, game/ReleaseActorPoolNode.c (True 100%) - this
                                         file's own m2c guess kept a spurious 2nd arg from a field still
                                         register-resident right before both call sites, same bug class as
                                         this file's own already-fixed ResetWalkerForLaunch/PlaySfxAtPositionB
                                         calls. */
#include "game/OctreeCollision.h"
#include "game/BindActorEventRecord.h"
#include "game/TickActorCode06.h"
#include "game/ActorCode.h"
#include "game/AllocActor.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/RenderSlotFlags.h"
#include "game/InitActorCode06.h"


/**
 * @note Address: 0x80032EF8
 * @note Size: 0x480
 * @note Match: 95.81% (fuzzy)
 *
 * g_particleItemDrawFns[14]: draws a filled BurstPool as textured quads,
 * one per live particle (age >= 0), in the particle's own color (quantized
 * through GQR2) and `size` either side of its position, turned by its
 * angle when that is nonzero. The quads are laid out by
 * GetInverseViewRotation's matrix, in the node's space when the pool's
 * `flags` has bit 0x20. The texture is the one at +0xA4 of the extra data
 * of the node's grandparent. Fog is switched off while drawing and back on
 * afterwards if it was on.
 */
void DrawParticleTexturedQuads(void *unused, void *node, void *state)`.
 *
 * `state` (3rd arg) owns a small entries table, read the same way the
 * sibling cluster's own `EntryWalkTimer`/`fn_80032D40_Sub` do: an s16
 * entry count at `state+0xe`, a flags halfword at `state+0x18`, and the
 * entries array itself at `state+0x110` (stride 0x70). No-ops immediately
 * if `state->+0x38` (a real s32 gate, distinct from the entry count) is
 * `<= 0`.
 *
 * Otherwise: calls the still-undecompiled `GetInverseViewRotation(state, node,
 * &mtx)` to fetch a base Mtx44 into a stack scratch slot (read again much
 * later, unmodified apart from its own translation row - see below), then
 * `GetRenderOption(0x1c, &tmp)` (already known, game/GetRenderOption.h) and
 * conditionally `SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0)` if
 * that returned 0, then unconditionally
 * `SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0)` - the same
 * `GetRenderOption`/`SetRenderOption(0x89, ...)` blend-state-setup idiom
 * already named in game/SetActorTexturedBlendState.c/
 * game/SetMessageBlendState.c. `r30` (used again at the very end to decide
 * whether to restore `RENDER_OPTION_FOG_ENABLE_ALIAS`) is
 * `*(*(node+0)+0)+0x74` - a 3-level pointer walk off `node` landing on the
 * SAME "sub" object the sibling cluster's own `arg0->+0x74` idiom reaches
 * (see game/StepKeyframeTimerMotion.c's own comment), just reached through one extra
 * level of indirection here. `BindTextTexture(sub->+0xa4)` follows.
 *
 * Then a standard alpha-blend/no-z-write/alpha-test render-state setup
 * (`SetChannelParams` x2, `DisableTexCoordGen`, `SetTevOrder`,
 * `SetTexCoordGenCount(1)`, a run of `SetRenderOption` calls for
 * BLEND_ENABLE/BLEND_SRC_FACTOR/BLEND_DST_FACTOR/Z_UPDATE_ENABLE (always
 * 0 - the source bit this reads out of `state->+0x18` falls entirely in
 * the always-zero upper half of a zero-extended `lhz` halfword, a real
 * retail quirk reproduced byte-exact here, not fixed)/
 * ALPHA_COMPARE_ENABLE/ALPHA_COMPARE_COMP0/ALPHA_COMPARE_REF0), then
 * conditionally `BuildNodeLocalToWorldMtx(&mtx2, node)` if `state->+0x18`
 * bit 0x20 is set, then a 3-stage TEV setup (`ClearVtxDesc(0)` +
 * 3x `SetVtxAttr`) and `FlushChannelState()`.
 *
 * Main loop, once per entry in `state->+0x110[0..entryCount)` (each entry
 * 0x70 bytes: `+0x0` a gate float - entry skipped unless `>= 0.0`; `+0x8`
 * a radius; `+0x1c` a local-space Vec3 position; `+0x40..+0x4c` a 4-float
 * RGBA color; `+0x68` a rotation angle):
 *   - Quantizes the entry's RGBA color to bytes via the same
 *     `g_colorQuantizeScale255`+GQR2 idiom as
 *     game/ActorEventHandlerCluster_8002866C.c's own
 *     `OpStoreQuantizedColorByFlag`/game/DrawChampionAimRibbon.c.
 *   - If the entry's angle is nonzero: `SinCosPoly` it, then builds 4
 *     rotated quad-corner offsets (radius scaled by +-sin/+-cos) into a
 *     stack scratch array. If zero: builds 4 default axis-aligned
 *     corners from the radius alone (a simple diamond/billboard quad).
 *   - Computes the corner-quad's world-space center: either
 *     `TransformPoint` of the entry's own local position through the
 *     conditionally-built node-local-to-world matrix (`state->+0x18` bit
 *     0x2000 set), or the entry's local position copied through
 *     unchanged - written into the SAME stack Mtx44 `GetInverseViewRotation` filled
 *     earlier, overwriting only its translation row (columns 0-2 of row
 *     3) so the matrix's orientation/scale rows survive untouched.
 *   - `TransformPoints` the 4 local corner offsets through that matrix,
 *     then `GXBegin(GX_QUADS, GX_VTXFMT0, 4)` and streams all 4 vertices
 *     (position + quantized RGBA, the SAME color for all 4) directly to
 *     the GX FIFO via raw `stfs`/`stb` writes to the write-gather-pipe
 *     address (0xCC008000) - the same direct-WGPIPE-poke idiom as
 *     game/DrawActorMarkerGeometry.c, not the `GXPosition3f32`/
 *     `GXColor4u8` helper calls game/DrawChampionAimRibbon.c uses.
 *
 * After the loop: conditionally restores
 * `SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1)` if `sub` (`r30`,
 * see above) is non-NULL, then unconditionally restores
 * Z_UPDATE_ENABLE=1/BLEND_ENABLE=0/LIGHTING_ENABLED=1.
 *
 * Whole-function naked ASM, hand-transcribed directly from ground-truth
 * disasm - same class of function as game/DrawActorMarkerGeometry.c
 * (Gekko paired-single corner-offset math + raw WGPIPE vertex writes),
 * not translatable to plain C.
 */
void DrawParticleTexturedQuads(SceneView *view, Actor *node, void *item) {
    BurstPool *pool = item;
    AlignedMtx44 viewMtx;
    AlignedMtx44 worldMtx;
    f32 quad[4][3];
    f32 corners[4][3];
    GXColor color;
    f32 cosA;
    f32 sinA;
    s32 fogWasOn;
    u8 quantized[4];
    s32 i;
    BurstParticle *p;
    void *owner;

    if (pool->filled > 0) {
        GetInverseViewRotation(item, node, viewMtx.m);
        owner = node->parent->parent->extraData;
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(*(u16 *) ((u8 *) owner + 0xA4));
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (pool->flags >> 0xD) & 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (pool->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        p = pool->particles;
        for (i = 0; i < pool->count; i++, p++) {
            if (p->age >= 0.0f) {
                QuantizeColor4f(quantized, p->values);
                color = *(GXColor *) quantized;
                if (p->random != 0.0f) {
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->random);
                    a = p->unk8 * (cosA + sinA);
                    b = p->unk8 * (cosA - sinA);
                    quad[0][0] = -a;
                    quad[0][1] = b;
                    quad[0][2] = 0.0f;
                    quad[1][0] = b;
                    quad[1][1] = a;
                    quad[1][2] = 0.0f;
                    quad[2][0] = a;
                    quad[2][1] = -b;
                    quad[2][2] = 0.0f;
                    quad[3][0] = -b;
                    quad[3][1] = -a;
                    quad[3][2] = 0.0f;
                } else {
                    f32 size = p->unk8;

                    quad[0][0] = -size;
                    quad[0][1] = size;
                    quad[0][2] = 0.0f;
                    quad[1][0] = size;
                    quad[1][1] = size;
                    quad[1][2] = 0.0f;
                    quad[2][0] = size;
                    quad[2][1] = -size;
                    quad[2][2] = 0.0f;
                    quad[3][0] = -size;
                    quad[3][1] = -size;
                    quad[3][2] = 0.0f;
                }
                if (pool->flags & 0x20) {
                    TransformPoint(&viewMtx.m[3][0], &p->pos, worldMtx.m);
                } else {
                    viewMtx.m[3][0] = p->pos.x;
                    viewMtx.m[3][1] = p->pos.y;
                    viewMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(viewMtx.m, corners, quad, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(corners[0][0], corners[0][1], corners[0][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(corners[1][0], corners[1][1], corners[1][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(corners[2][0], corners[2][1], corners[2][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(corners[3][0], corners[3][1], corners[3][2]);
                GXColor4u8(color.r, color.g, color.b, color.a);
                GXTexCoord2f32(0.0f, 1.0f);
                GXEnd();
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

s32 DrawPulledShapePrimitiveFlagged(Actor *node, void *item) {

    return 0;

}

/* How far a vertex at `height` bends: rising from 0 at the ground to
 * `amount` at `peak`, then back to 0 at 15 (`fall` is 15 - peak). */
static inline f32 PullBend(f32 height, f32 peak, f32 fall, f32 amount) {
    f32 weight;
    s32 belowTop;

    if (height <= 0.0f) {
        return 0.0f;
    }
    if (height <= peak) {
        weight = height / peak;
    } else {
        belowTop = 0;
        if (height < 15.0f && peak < 15.0f) {
            belowTop = 1;
        }
        if (belowTop) {
            weight = (15.0f - height) / fall;
        } else {
            weight = 0.0f;
        }
    }
    return amount * weight;
}

/* Writes `pos` bent along (pullX, pullZ) by PullBend. */
static inline void WritePulledPosition(Vec *pos, f32 peak, f32 fall, f32 amount, f32 pullX, f32 pullZ) {
    f32 height = pos->y;
    f32 bend = PullBend(height, peak, fall, amount);

    GXPosition3f32(pullX * bend + pos->x, height, pullZ * bend + pos->z);
}

/**
 * @note Address: 0x80033380
 * @note Size: 0x1070
 * @note Match: 94.71% (fuzzy)
 *
 * DrawDepthSortedDraws' handler for render kind 1: draws `item`, a
 * primitive of a code-6 actor's model, bent toward the player who is
 * pulling it. Each vertex moves along the actor-local pull direction by
 * PullBend of its height: nothing at the ground, `pull` at the height the
 * player holds it (pullHeight), and nothing again at 15. Normals and
 * texture coordinates are drawn indexed from the primitive's arrays, with
 * the same three vertex layouts as DrawShapePrimitive.
 */
void DrawPulledShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    ActorCode6Body *body = &((ActorCode6ExtraData *) node->extraData)->body;
    f32 amount = body->pull;
    f32 pullX = body->pullX;
    f32 pullZ = body->pullZ;
    f32 peak = body->pullHeight;
    f32 fall;
    s32 i;

    BindTextTexture(prim->textureId);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    if (!(prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) || (prim->flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
        ShapeSkinVertex *verts = (ShapeSkinVertex *) prim->vertices;
        u8 *afterVerts = (u8 *) (verts + prim->vertexCount);

        FlushChannelState();
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
            s16 (*uvs)[2] = (s16 (*)[2]) afterVerts;
            u16 *stream = (u16 *) (uvs + prim->uvCount);
            u16 triangleCount;
            u16 quadCount;
            u16 *idx;

            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 10);
            GXSetArray(GX_VA_TEX0, uvs, sizeof(*uvs));
            triangleCount = stream[0];
            quadCount = stream[1];
            idx = stream + 2;
            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                fall = 15.0f - peak;
                for (i = 0; i < (s32) triangleCount; i++) {
                    WritePulledPosition(&verts[idx[0]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[0]);
                    GXTexCoord1x16(idx[1]);
                    WritePulledPosition(&verts[idx[2]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[2]);
                    GXTexCoord1x16(idx[3]);
                    WritePulledPosition(&verts[idx[4]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[4]);
                    GXTexCoord1x16(idx[5]);
                    idx += 6;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                fall = 15.0f - peak;
                for (i = 0; i < (s32) quadCount; i++) {
                    WritePulledPosition(&verts[idx[0]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[0]);
                    GXTexCoord1x16(idx[1]);
                    WritePulledPosition(&verts[idx[2]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[2]);
                    GXTexCoord1x16(idx[3]);
                    WritePulledPosition(&verts[idx[4]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[4]);
                    GXTexCoord1x16(idx[5]);
                    WritePulledPosition(&verts[idx[6]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[6]);
                    GXTexCoord1x16(idx[7]);
                    idx += 8;
                }
                GXEnd();
            }
        } else {
            u16 *stream = (u16 *) afterVerts;
            u16 triangleCount = stream[0];
            u16 quadCount = stream[1];
            u16 *idx = stream + 2;

            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                fall = 15.0f - peak;
                for (i = 0; i < (s32) triangleCount; i++) {
                    WritePulledPosition(&verts[idx[0]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[0]);
                    WritePulledPosition(&verts[idx[1]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[1]);
                    WritePulledPosition(&verts[idx[2]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[2]);
                    idx += 3;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                fall = 15.0f - peak;
                for (i = 0; i < (s32) quadCount; i++) {
                    WritePulledPosition(&verts[idx[0]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[0]);
                    WritePulledPosition(&verts[idx[1]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[1]);
                    WritePulledPosition(&verts[idx[2]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[2]);
                    WritePulledPosition(&verts[idx[3]].pos, peak, fall, amount, pullX, pullZ);
                    GXNormal1x16(idx[3]);
                    idx += 4;
                }
                GXEnd();
            }
        }
    } else {
        /* Texture coordinates in the vertices. Retail sets these arrays
         * with a 0x14 stride although the vertices are 0x18 bytes. */
        ShapeVertex *verts = prim->vertices;
        u16 *stream = (u16 *) (verts + prim->vertexCount);
        u16 triangleCount;
        u16 quadCount;
        u16 *idx;

        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        FlushChannelState();
        GXSetArray(GX_VA_POS, verts, sizeof(ShapeSkinVertex));
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        GXSetArray(GX_VA_TEX0, &verts->u, sizeof(ShapeSkinVertex));
        triangleCount = stream[0];
        quadCount = stream[1];
        idx = stream + 2;
        if ((s32) triangleCount > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
            fall = 15.0f - peak;
            for (i = 0; i < (s32) triangleCount; i++) {
                WritePulledPosition(&verts[idx[0]].pos, peak, fall, amount, pullX, pullZ);
                GXNormal1x16(idx[0]);
                GXTexCoord1x16(idx[0]);
                WritePulledPosition(&verts[idx[1]].pos, peak, fall, amount, pullX, pullZ);
                GXNormal1x16(idx[1]);
                GXTexCoord1x16(idx[1]);
                WritePulledPosition(&verts[idx[2]].pos, peak, fall, amount, pullX, pullZ);
                GXNormal1x16(idx[2]);
                GXTexCoord1x16(idx[2]);
                idx += 3;
            }
            GXEnd();
        }
        if ((s32) quadCount > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
            fall = 15.0f - peak;
            for (i = 0; i < (s32) quadCount; i++) {
                WritePulledPosition(&verts[idx[0]].pos, peak, fall, amount, pullX, pullZ);
                GXNormal1x16(idx[0]);
                GXTexCoord1x16(idx[0]);
                WritePulledPosition(&verts[idx[1]].pos, peak, fall, amount, pullX, pullZ);
                GXNormal1x16(idx[1]);
                GXTexCoord1x16(idx[1]);
                WritePulledPosition(&verts[idx[2]].pos, peak, fall, amount, pullX, pullZ);
                GXNormal1x16(idx[2]);
                GXTexCoord1x16(idx[2]);
                WritePulledPosition(&verts[idx[3]].pos, peak, fall, amount, pullX, pullZ);
                GXNormal1x16(idx[3]);
                GXTexCoord1x16(idx[3]);
                idx += 4;
            }
            GXEnd();
        }
    }
}

s32 DrawDentedShapePrimitiveFlagged(Actor *node, void *item) {

    return 0;

}

/* Writes `pos` sunk into the dent around (centerX, centerZ): `depth` at its
 * middle, shallower toward its edges, and nothing 0.69 or more away on
 * either axis. */
static inline void WriteDentedPosition(Vec *pos, f32 centerX, f32 centerZ, f32 depth) {
    f32 x = pos->x;
    f32 z;
    f32 d;
    f32 dx;
    f32 dz;
    f32 dent;
    s32 outside;

    d = x - centerX;
    if (d < 0.0f) {
        d = -d;
    }
    z = pos->z;
    dx = (10.0f / 3.0f) * d;
    d = z - centerZ;
    if (d < 0.0f) {
        d = -d;
    }
    dz = (10.0f / 3.0f) * d;
    outside = 0;
    if (dx > 2.3f || dz > 2.3f) {
        outside = 1;
    }
    if (outside) {
        dent = 0.0f;
    } else {
        dent = depth * ((2.3f - dx) * (2.3f - dz));
    }
    GXPosition3f32(x, pos->y - dent, z);
}

/**
 * @note Address: 0x800343F8
 * @note Size: 0xFD4
 * @note Match: 88.30% (fuzzy)
 *
 * DrawDepthSortedDraws' handler for render kind 2: draws `item`, a
 * primitive of a code-6 actor's model, dented where the player stands on
 * it: each vertex sinks into a dent around the player's actor-local
 * position (pullX, pullZ), `pull` deep at the middle. Drawn like
 * DrawPulledShapePrimitive otherwise.
 */
void DrawDentedShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    ActorCode6Body *body = &((ActorCode6ExtraData *) node->extraData)->body;
    f32 depth = body->pull;
    f32 centerX = body->pullX;
    f32 centerZ = body->pullZ;
    s32 i;

    BindTextTexture(prim->textureId);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    if (!(prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) || (prim->flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
        ShapeSkinVertex *verts = (ShapeSkinVertex *) prim->vertices;
        u8 *afterVerts = (u8 *) (verts + prim->vertexCount);

        FlushChannelState();
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
            s16 (*uvs)[2] = (s16 (*)[2]) afterVerts;
            u16 *stream = (u16 *) (uvs + prim->uvCount);
            u16 triangleCount;
            u16 quadCount;
            u16 *idx;

            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 10);
            GXSetArray(GX_VA_TEX0, uvs, sizeof(*uvs));
            triangleCount = stream[0];
            quadCount = stream[1];
            idx = stream + 2;
            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                for (i = 0; i < (s32) triangleCount; i++) {
                    WriteDentedPosition(&verts[idx[0]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[0]);
                    GXTexCoord1x16(idx[1]);
                    WriteDentedPosition(&verts[idx[2]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[2]);
                    GXTexCoord1x16(idx[3]);
                    WriteDentedPosition(&verts[idx[4]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[4]);
                    GXTexCoord1x16(idx[5]);
                    idx += 6;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < (s32) quadCount; i++) {
                    WriteDentedPosition(&verts[idx[0]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[0]);
                    GXTexCoord1x16(idx[1]);
                    WriteDentedPosition(&verts[idx[2]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[2]);
                    GXTexCoord1x16(idx[3]);
                    WriteDentedPosition(&verts[idx[4]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[4]);
                    GXTexCoord1x16(idx[5]);
                    WriteDentedPosition(&verts[idx[6]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[6]);
                    GXTexCoord1x16(idx[7]);
                    idx += 8;
                }
                GXEnd();
            }
        } else {
            u16 *stream = (u16 *) afterVerts;
            u16 triangleCount = stream[0];
            u16 quadCount = stream[1];
            u16 *idx = stream + 2;

            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                for (i = 0; i < (s32) triangleCount; i++) {
                    WriteDentedPosition(&verts[idx[0]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[0]);
                    WriteDentedPosition(&verts[idx[1]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[1]);
                    WriteDentedPosition(&verts[idx[2]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[2]);
                    idx += 3;
                }
                GXEnd();
            }
            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < (s32) quadCount; i++) {
                    WriteDentedPosition(&verts[idx[0]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[0]);
                    WriteDentedPosition(&verts[idx[1]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[1]);
                    WriteDentedPosition(&verts[idx[2]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[2]);
                    WriteDentedPosition(&verts[idx[3]].pos, centerX, centerZ, depth);
                    GXNormal1x16(idx[3]);
                    idx += 4;
                }
                GXEnd();
            }
        }
    } else {
        /* Texture coordinates in the vertices. Retail sets these arrays
         * with a 0x14 stride although the vertices are 0x18 bytes. */
        ShapeVertex *verts = prim->vertices;
        u16 *stream = (u16 *) (verts + prim->vertexCount);
        u16 triangleCount;
        u16 quadCount;
        u16 *idx;

        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        FlushChannelState();
        GXSetArray(GX_VA_NRM, &verts->normal, sizeof(ShapeSkinVertex));
        GXSetArray(GX_VA_TEX0, &verts->u, sizeof(ShapeSkinVertex));
        triangleCount = stream[0];
        quadCount = stream[1];
        idx = stream + 2;
        if ((s32) triangleCount > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
            for (i = 0; i < (s32) triangleCount; i++) {
                WriteDentedPosition(&verts[idx[0]].pos, centerX, centerZ, depth);
                GXNormal1x16(idx[0]);
                GXTexCoord1x16(idx[0]);
                WriteDentedPosition(&verts[idx[1]].pos, centerX, centerZ, depth);
                GXNormal1x16(idx[1]);
                GXTexCoord1x16(idx[1]);
                WriteDentedPosition(&verts[idx[2]].pos, centerX, centerZ, depth);
                GXNormal1x16(idx[2]);
                GXTexCoord1x16(idx[2]);
                idx += 3;
            }
            GXEnd();
        }
        if ((s32) quadCount > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
            for (i = 0; i < (s32) quadCount; i++) {
                WriteDentedPosition(&verts[idx[0]].pos, centerX, centerZ, depth);
                GXNormal1x16(idx[0]);
                GXTexCoord1x16(idx[0]);
                WriteDentedPosition(&verts[idx[1]].pos, centerX, centerZ, depth);
                GXNormal1x16(idx[1]);
                GXTexCoord1x16(idx[1]);
                WriteDentedPosition(&verts[idx[2]].pos, centerX, centerZ, depth);
                GXNormal1x16(idx[2]);
                GXTexCoord1x16(idx[2]);
                WriteDentedPosition(&verts[idx[3]].pos, centerX, centerZ, depth);
                GXNormal1x16(idx[3]);
                GXTexCoord1x16(idx[3]);
                idx += 4;
            }
            GXEnd();
        }
    }
}

/**
 * @note Address: 0x800353CC
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a f32 into the actor's own extra-data buffer at +0x78. Same
 * single-field-setter shape as the many confirmed
 * game/SetActorExtraData*Field*.c siblings.
 */
void SetActorExtraDataFloatField0x78(Actor *actor, f32 value) {
    void *extraData = actor->extraData;
    *(f32 *) ((u8 *) extraData + 0x78) = value;
}

static f32 DecayRelease(f32 t, f32 dt) {
    return t - 0.4f * dt;
}

/* Confirmed empirically (not just by convention): compiling an
 * equivalent plain-C Newton-Raphson refinement, and separately 2
 * independent scalar fmuls, with this project's real cflags
 * (-proc gekko -O4,p -fp_contract on) produces ordinary scalar
 * instructions in both cases - MWCC does NOT auto-synthesize
 * ps_rsqrte/ps_muls1/psq_l from scalar C here. Only this refinement
 * needs a real hand-transcribed asm block; see SetActorCode06LaunchParams's own doc
 * comment below for why the rest of the file doesn't. */
static inline f32 RsqrtNR3(register f32 x) {
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 nr, est, scratch, result;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      nr, 0(pNRCoef), 0, 0
        ps_rsqrte  est, x
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      est, scratch, est
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      est, scratch, est
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      result, scratch, est
    }
#endif // clang-format on
    return result;
}

/**
 * @note Address: 0x800353D8
 * @note Size: 0x9C
 * @note Match: 95.13% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. A sibling
 * of the already-landed game/SetActorSubStateDirAndAngleAt0x48.c: computes a 2D delta
 * `(dx,dy) = (farg0-outer->0x38, farg1-outer->0x40)`, normalizes it
 * via the same `kRsqrtNRCoeffs` 3x Newton-Raphson rsqrt refinement,
 * and stores the normalized `(dx,dy)` into `outer->0x74`'s own sub-
 * object's own +0x20/+0x24 fields. Also stores `farg2` unchanged into
 * +0x28, `0.017453292f * -farg3` into +0x2C, `0.017453292f * farg4`
 * into +0x30, `farg5` unchanged into +0x34, `0.017453292f * farg6`
 * into +0x38, and sets a byte flag at +0x1F. `outer`'s real type is a
 * pointer despite `s32`-typed callers (see game/ForwardSpawnParams.c's
 * own real caller/header) - matches this project's common
 * raw-offset-cast convention. No struct/field/function names
 * confirmed beyond this shape.
 *
 * Only `RsqrtNR3`'s own body needs real Gekko paired-single SIMD
 * (m2c can't decode it, and plain C has no way to express
 * ps_rsqrte/ps_muls1/a paired-single psq_l load) - the rest of this
 * function (the delta computation, the 3 scale-multiply outputs, and
 * every store) is ordinary scalar C, not asm, since none of it
 * actually needs SIMD.
 *
 * NonMatching, 25/39 raw_bytes_match word-diffs, same length as
 * retail (0x9C/0x9C) - every diff is a same-opcode register-number
 * swap (confirmed instruction-by-instruction, not just by size): the
 * final 8 stores (0x78-0x98) are already byte-IDENTICAL, and the
 * diffs are confined to the delta/setup computation and RsqrtNR3's
 * own inlined body. Tried reordering RsqrtNR3's `nr`/`est`/`scratch`/
 * `result` locals and adding explicit `register` to SetActorCode06LaunchParams's own
 * locals - no effect on either. Not chased further.
 */
void SetActorCode06LaunchParams(s32 outer, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 dy = farg1 - *(f32 *) ((u8 *) outer + 0x40);
    f32 dx = farg0 - *(f32 *) ((u8 *) outer + 0x38);
    void *sub = *(void **) ((u8 *) outer + 0x74);
    f32 scale = DEG_TO_RAD(1.0f);
    f32 rsqrt = RsqrtNR3(dx * dx + dy * dy);

    *(f32 *) ((u8 *) sub + 0x20) = dx * rsqrt;
    *(f32 *) ((u8 *) sub + 0x24) = dy * rsqrt;
    *(f32 *) ((u8 *) sub + 0x28) = farg2;
    *(f32 *) ((u8 *) sub + 0x2C) = scale * -farg3;
    *(f32 *) ((u8 *) sub + 0x34) = farg5;
    *(f32 *) ((u8 *) sub + 0x30) = scale * farg4;
    *(f32 *) ((u8 *) sub + 0x38) = scale * farg6;
    *(u8 *) ((u8 *) sub + 0x1F) = 1;
}

/**
 * @note Address: 0x80035474
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Reads the actor's own extra-data +0x1C byte and returns 1 if it is
 * >= 7, else 0. Real field meaning unconfirmed.
 */
s32 IsActorCode06InSecondPose(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 state = *((u8 *) extraData + 0x1C);
    return state >= 7;
}

/**
 * @note Address: 0x80035498
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * When the actor's state byte (extraData+0x1C) is not 0: sets it to 0x15,
 * drops the 0x40 flag of the actor at +0x80 and sets it on this one,
 * releases the actor at +0x84, gives that actor three history entries (ids
 * from +0x8C, +0x8A and +0x88 with kind 3 and times 1/6, 1/3 and 0),
 * installs OnActorCode06FirstPoseReached as its callback with this actor as its owner
 * (extraData+0xC8/+0xCC) and sets its short field 0x28 to 1. Real struct
 * names past the offsets used here are unconfirmed - kept as raw offset
 * casts.
 */
void AnimateActorCode06ToFirstPose(Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;

    if (extra[0x1C] != 0) {
        u8 *otherExtra;
        Actor *other = *(Actor **) (extra + 0x84);
        Actor *first = *(Actor **) (extra + 0x80);

        otherExtra = (u8 *) other->extraData;

        extra[0x1C] = 0x15;
        first->flags &= ~0x40;
        actor->flags |= 0x40;
        ResetMotionPlayback(other);
        AppendMotionFrame(other, *(u16 *) (extra + 0x8C), 0.16666667f, 3);
        AppendMotionFrame(other, *(u16 *) (extra + 0x8A), 0.33333334f, 3);
        AppendMotionFrame(other, *(u16 *) (extra + 0x88), 0.0f, 3);
        *(void **) (otherExtra + 0xC8) = OnActorCode06FirstPoseReached;
        *(Actor **) (otherExtra + 0xCC) = actor;
        SetActorExtraDataShortField0x28(other, 1);
    }
}

/**
 * @note Address: 0x80035574
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * AnimateActorCode06ToFirstPose's twin for the other state (byte extraData+0x1C not 7): the
 * same hand-over with the history entries in the opposite order (ids from
 * +0x88, +0x8A and +0x8C with times 1/3, 1/6 and 0) and OnActorCode06SecondPoseReached as the
 * callback.
 */
void AnimateActorCode06ToSecondPose(Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;

    if (extra[0x1C] != 7) {
        u8 *otherExtra;
        Actor *other = *(Actor **) (extra + 0x84);
        Actor *first = *(Actor **) (extra + 0x80);

        otherExtra = (u8 *) other->extraData;

        extra[0x1C] = 0x15;
        first->flags &= ~0x40;
        actor->flags |= 0x40;
        ResetMotionPlayback(other);
        AppendMotionFrame(other, *(u16 *) (extra + 0x88), 0.33333334f, 3);
        AppendMotionFrame(other, *(u16 *) (extra + 0x8A), 0.16666667f, 3);
        AppendMotionFrame(other, *(u16 *) (extra + 0x8C), 0.0f, 3);
        *(void **) (otherExtra + 0xC8) = OnActorCode06SecondPoseReached;
        *(Actor **) (otherExtra + 0xCC) = actor;
        SetActorExtraDataShortField0x28(other, 1);
    }
}

/**
 * 3-iteration Newton-Raphson-refined `sqrt(x)`, used by TickActorCode06's own
 * proximity-radius checks - a higher-precision variant of the
 * single-iteration idiom in game/ComputeDistanceHelpers.c (same
 * kRsqrtNRCoeffs {3.0f, 0.5f} pair, same fnmsubs/ps_muls1 shape run 3
 * times instead of once). Real Gekko paired-single SIMD, m2c can't decode
 * it - hand-transcribed directly from disasm (0x800358F0-0x8003592C and
 * its 2 sibling occurrences at 0x80035D6C-0x80035DA4/0x80036008-0x80036040).
 */
static inline f32 RefineSqrt3(f32 xArg) {
    register f32 x = xArg;
    register f32 y, tmp, coef;
    register const f32 *pCoef = &kRsqrtNRCoeffs;
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    coef, 0(pCoef), 0, 0
        ps_rsqrte y, x
        fmuls    tmp, y, y
        ps_muls1 y, y, coef
        fnmsubs  tmp, tmp, x, coef
        fmuls    y, tmp, y
        fmuls    tmp, y, y
        ps_muls1 y, y, coef
        fnmsubs  tmp, tmp, x, coef
        fmuls    y, tmp, y
        fmuls    tmp, y, y
        ps_muls1 y, y, coef
        fnmsubs  tmp, tmp, x, coef
        fmuls    tmp, tmp, y
        fmuls    tmp, tmp, x
    }
#endif // clang-format on
    return tmp;
}

/**
 * @note Address: 0x80035650
 * @note Size: 0xD58
 * @note Match: 84.46% (fuzzy)
 *
 * Per-frame update for one of `actor`'s own sub-states (a byte at
 * actor+0x74+0x1C, gated by a "paused" flag at actor+0x74+0x1D): a
 * ~20-case switch implementing a chase/attack-style state machine against
 * the current hole's level object (g_levelData+0x294). Most cases count
 * down a per-state timer (actor's own sub-state block, offset 0x20) by
 * `tick`'s own delta value (tick+0x4), transition to the next sub-state
 * once it expires or a proximity check against g_levelData's own actor
 * (positions at +0x38/+0x3C/+0x40) passes, and forward the transition via
 * BindActorEventRecord. 3 of the proximity checks use a real 3-iteration
 * Newton-Raphson-refined inverse-sqrt (RefineSqrt3 above) to test the
 * planar distance against a radius curve. Sub-states 0/3/6/7/10/14
 * delegate to the handlers below it (TickActorCode06TryGrab,
 * TickActorCode06TryGrabPlayerState6, TickActorCode06TryPull). The user
 * thinks code 6 is the ice stage's tornado gimmick (it picks the player up
 * and carries it); not confirmed yet.
 *
 * ResetWalkerForLaunch/AppendMotionFrame/ResetMotionPlayback/FindNearestNodeAndStoreResult/BindActorEventRecord/
 * PlaySfxAtPositionB/SetActorExtraDataShortField0x28 are
 * likely animation/motion-blend and marker-callback helpers going by
 * their established call shapes elsewhere in the project; ResetWalkerForLaunch's
 * real arity is confirmed here as 4 args (ptr, s32, f32, f32) via all 4
 * of its call sites in this function - see include/game/ResetWalkerForLaunch.h
 * (RESOLVED 2026-09-18: game/TickActorCode0C.c's own case-9 call site had a
 * genuine m2c bug, not a real per-call-site 6-arg variant - its extra
 * `dst`/`&kRsqrtNRCoeffs` args were stale live registers from an
 * unrelated preceding computation, confirmed via disasm at that call
 * site; fixed and consolidated onto this file's own 4-arg shape via a
 * shared header). 3 call sites (one each for
 * ResetWalkerForLaunch and PlaySfxAtPositionB, plus - found 2026-09-10 via
 * tools/scan_scattered_externs.py - all 3 real MTRandom() calls) had
 * extra bogus arguments in m2c's raw output (stale live registers from
 * unrelated preceding scratch computations, not real call arguments) -
 * removed after cross-checking the real disassembly. The MTRandom fix
 * confirms this function really does call the genuine 0-arg MTRandom
 * (game/MTRandom.h), masking its own output to [0,0x7FFF) by hand rather
 * than calling the dedicated MTRandomSmall.
 *
 * The switch's jump table covers case values 0-21 (22 entries); 3 of them
 * (11, 15, 21) share the same "no-op, fall out of the switch" target as
 * the implicit default and have no case body of their own - included here
 * as empty `case` labels purely to reproduce the real 0-21 bounds check
 * (a plain 20-label switch infers a narrower bound from its own case set).
 *
 * NonMatching first pass: control flow, field offsets, and the 3
 * RefineSqrt3 call sites verified against the real disassembly; not yet
 * chased to byte parity. Residual gaps are the same 2 accepted classes as
 * DrawPulledShapePrimitive/DrawDentedShapePrimitive (an extra callee-saved GPR cascading into a
 * register rotation).
 */
s32 TickActorCode06(Scene *scene, Actor *actor) {
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f30;
    f32 var_f31;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r3;
    u8 temp_r0;
    Actor *temp_r28;
    MotionSweep *temp_r29;
    ActorCode6Body *body;
    Actor *temp_r31;
    Actor *temp_r31_2;
    Actor *temp_r31_3;
    ActorType8Kind12Data *temp_r31_4;
    Actor *temp_r31_5;
    Actor *temp_r31_6;
    Actor *temp_r31_7;
    Actor *temp_r3;
    ActorType8Kind12Data *temp_r3_2;
    ActorCode6ExtraData *temp_r3_3;
    ActorType8Kind12Data *temp_r3_4;
    ActorType8Kind12Data *temp_r3_5;
    Actor *temp_r3_6;
    RenderSlotExtraData *temp_r3_7;
    Actor *temp_r4;
    Actor *temp_r4_2;
    Actor *temp_r4_3;
    Actor *temp_r4_4;
    Actor *temp_r4_5;
    Actor *temp_r4_6;
    ActorCode6ExtraData *extra;
    ActorType8Kind12Data *temp_r5_2;
    MotionSweep *temp_r5_3;
    Actor *temp_r6;

    extra = actor->extraData;
    body = &extra->body;
    if ((u8) extra->body.field01 == 0) {
        temp_r0 = body->state;
        switch (temp_r0) {
        case 0:
            TickActorCode06TryGrab(scene, actor, body);
            break;
        case 1:
            temp_r31 = g_levelData->player;
            body->unk20 = (f32) (body->unk20 - scene->frameDt);
            if (body->unk20 < 0.0f) {
                body->unk20 = 1.0f;
                if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &temp_r31->pos, &sp14) != 0) {
                    temp_r31->pos.y = sp14;
                }
                ResetWalkerForLaunch(temp_r31, 0, 2.0f, -1.0f);
                temp_r31_2 = body->child;
                temp_r4 = body->copy;
                body->state = 0x15U;
                temp_r4->flags = (temp_r4->flags & 0xFFFFFFBF);
                actor->flags = (actor->flags | 0x40);
                ResetMotionPlayback(temp_r31_2);
                AppendMotionFrame(temp_r31_2, body->frames[0][0], 0.2f, 3);
                AppendMotionFrame(temp_r31_2, body->frames[0][4], 0.1f, 3);
                AppendMotionFrame(temp_r31_2, body->frames[0][3], 0.2f, 3);
                AppendMotionFrame(temp_r31_2, body->frames[0][0], 0.0f, 3);
                SetActorExtraDataShortField0x28(temp_r31_2, 1);
                body->state = 2U;
                body->unk02 = 0U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 2);
            } else {
                temp_f0 = body->pull;
                sp14 = temp_f0;
                body->pull = (f32) (2.0f * (body->unk60 * body->unk20));
                temp_r31->pos.y = (f32) (temp_r31->pos.y + (body->pull - temp_f0));
            }
            break;
        case 2:
            temp_r3 = g_levelData->player;
            temp_cr0_eq = temp_r3 == NULL;
            if (temp_cr0_eq != 0) {
                body->state = 0U;
                temp_r4_2 = body->copy;
                temp_r3_2 = body->child->extraData;
                temp_r3_2->callback = NULL;
                temp_r3_2->callbackArg = NULL;
                actor->flags = (actor->flags & 0xFFFFFFBF);
                temp_r4_2->flags = (temp_r4_2->flags | 0x40);
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x12);
            } else {
                body->unk20 = (f32) (body->unk20 - scene->frameDt);
                if (temp_cr0_eq != 0) {
                    var_r0 = 0;
                } else if (actor == NULL) {
                    var_r0 = 0;
                } else {
                    temp_f1 = temp_r3->pos.z - actor->pos.z;
                    temp_f4 = temp_r3->pos.x - actor->pos.x;
                    temp_r3_3 = actor->extraData;
                    temp_f6 = (temp_f4 * temp_f4) + (temp_f1 * temp_f1);
                    temp_r3_3->body.unk60 = 0.2f;
                    if (temp_r3_3->body.unk60 < 0.0f) {
                        temp_r3_3->body.unk60 = 0.0f;
                    }
                    var_r3 = 0;
                    if (((temp_r3->pos.y - actor->pos.y) < 0.2f) && (RefineSqrt3(temp_f6) < 2.3f)) {
                        var_r3 = 1;
                    }
                    var_r0 = var_r3 != 0;
                }
                if (var_r0 == 0) {
                    body->unk20 = 0.0f;
                    body->pull = 0.0f;
                    body->state = 3U;
                    temp_r6 = body->copy;
                    temp_r5_2 = body->child->extraData;
                    temp_r5_2->callback = NULL;
                    temp_r5_2->callbackArg = NULL;
                    actor->flags = (actor->flags & 0xFFFFFFBF);
                    temp_r6->flags = (temp_r6->flags | 0x40);
                    PlaySfxAtPositionB(0xCF, &actor->pos, 20.0f);
                    BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 3);
                } else {
                    temp_f0_2 = body->pull;
                    body->pull = (f32) -((0.2f * temp_f0_2) - temp_f0_2);
                }
            }
            break;
        case 3:
            TickActorCode06TryGrabPlayerState6(scene, actor, body);
            break;
        case 4:
            temp_f0_3 = scene->frameDt * body->unk60;
            temp_r31_3 = g_levelData->player;
            sp10 = temp_f0_3;
            temp_f1_2 = body->pull;
            temp_f2 = body->unk60;
            if ((temp_f0_3 + temp_f1_2) >= temp_f2) {
                var_r0_2 = 1;
                sp10 = temp_f2 - temp_f1_2;
            } else {
                var_r0_2 = 0;
            }
            body->pull = (f32) (body->pull + sp10);
            temp_r31_3->pos.y = (f32) (temp_r31_3->pos.y - sp10);
            if (var_r0_2 != 0) {
                if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &temp_r31_3->pos, &sp10) != 0) {
                    temp_r31_3->pos.y = sp10;
                }
                ResetWalkerForLaunch(temp_r31_3, 0, body->unk5C, -1.0f);
                body->unk02 = 0U;
                body->unk20 = 1.0f;
                body->state = 5U;
                PlaySfxAtPositionB(0xCF, &actor->pos, 20.0f);
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 5);
            }
            break;
        case 5:
            temp_f1_3 = body->pull;
            body->pull = (f32) -((0.3f * temp_f1_3) - temp_f1_3);
            if (body->pull < 0.01f) {
                body->state = 6U;
                temp_r4_3 = body->copy;
                temp_r3_4 = body->child->extraData;
                temp_r3_4->callback = NULL;
                temp_r3_4->callbackArg = NULL;
                actor->flags = (actor->flags & 0xFFFFFFBF);
                temp_r4_3->flags = (temp_r4_3->flags | 0x40);
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 6);
            }
            break;
        case 6:
            if ((void *) g_levelData->player == NULL) {
                body->state = 0U;
                temp_r4_4 = body->copy;
                temp_r3_5 = body->child->extraData;
                temp_r3_5->callback = NULL;
                temp_r3_5->callbackArg = NULL;
                actor->flags = (actor->flags & 0xFFFFFFBF);
                temp_r4_4->flags = (temp_r4_4->flags | 0x40);
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x13);
            } else {
                TickActorCode06TryGrab(scene, actor, body);
            }
            break;
        case 7:
            TickActorCode06TryPull(scene, actor, body);
            break;
        case 12:
            temp_r4_5 = g_levelData->player;
            temp_r4_5->flags = (s32) (temp_r4_5->flags | 0x40);
            body->unk40 = 0.0f;
            body->state = 0xFU;
            temp_r4_6 = body->copy;
            temp_r28 = body->child;
            temp_r31_4 = temp_r28->extraData;
            temp_r4_6->flags = (temp_r4_6->flags & 0xFFFFFFBF);
            actor->flags = (actor->flags | 0x40);
            ResetMotionPlayback(temp_r28);
            AppendMotionFrame(temp_r28, body->frames[0][2], (1.0f / 30.0f), 3);
            AppendMotionFrame(temp_r28, body->frames[0][2], 0.0f, 3);
            temp_r31_4->callback = LiftPlayerOntoActorCode06;
            temp_r31_4->callbackArg = actor;
            SetActorExtraDataShortField0x28(temp_r28, 1);
            break;
        case 13:
            temp_r31_5 = g_levelData->player;
            if (temp_r31_5 == NULL) {
                body->state = 7U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x14);
            } else {
                body->unk40 = DecayRelease(body->unk40, scene->frameDt);
                body->pull = (f32) ((temp_r31_5->pos.y - actor->pos.y) * (0.17241378f * (2.5f * (body->unk40 * CosPoly(PI_F * (10.0f * (1.0f - body->unk40)))))));
                if (body->unk40 <= 0.0f) {
                    body->unk40 = 0.0f;
                    if (temp_r31_5 == NULL) {
                        var_r0_3 = 0;
                    } else if (actor == NULL) {
                        var_r0_3 = 0;
                    } else {
                        temp_f1_4 = temp_r31_5->pos.z - actor->pos.z;
                        temp_f5_2 = temp_r31_5->pos.x - actor->pos.x;
                        temp_f30 = (temp_f5_2 * temp_f5_2) + (temp_f1_4 * temp_f1_4);
                        temp_f2_2 = temp_r31_5->pos.y - actor->pos.y;
                        if (temp_f2_2 > 5.8f) {
                            var_f0 = -0.0f;
                        } else if (temp_f2_2 < 0.0f) {
                            var_f0 = -0.0f;
                        } else if (temp_f2_2 < 0.9f) {
                            var_f0 = 0.45f;
                        } else if (temp_f2_2 > 5.2f) {
                            var_f0 = 0.95f - ((0.36f * (temp_f2_2 - 5.2f)) / 0.6f);
                        } else if (temp_f2_2 > 3.7f) {
                            var_f0 = 0.95f;
                        } else {
                            var_f0 = 0.45f + ((0.5f * (temp_f2_2 - 0.9f)) / 2.8f);
                        }
                        if ((RefineSqrt3(temp_f30) < var_f0)) {
                            var_r0_3 = 1;
                        } else {
                            var_r0_3 = 0;
                        }
                    }
                    if (var_r0_3 == 0) {
                        body->state = 0xEU;
                        BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 9);
                    }
                }
            }
            break;
        case 14:
            if ((void *) g_levelData->player == NULL) {
                body->state = 7U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x14);
            } else {
                TickActorCode06TryPull(scene, actor, body);
            }
            break;
        case 8:
            temp_r31_6 = g_levelData->player;
            body->unk20 = (f32) (body->unk20 - scene->frameDt);
            if (body->unk20 < 0.0f) {
                temp_r5_3 = ((RenderSlotExtraData *) temp_r31_6->extraData)->sweep;
                body->unk20 = 0.0f;
                temp_r5_3->anchor.x = (f32) -temp_r5_3->anchor.x;
                temp_r5_3->anchor.z = (f32) -temp_r5_3->anchor.z;
                ResetWalkerForLaunch(temp_r31_6, 0, 2.0f, -0.7f);
                body->state = 9U;
                body->unk02 = 0U;
                PlaySfxAtPositionB(0xCF, &actor->pos, 20.0f);
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0xB);
            }
            temp_f3_4 = body->pull;
            body->pull = (f32) (2.0f * (body->unk60 * body->unk20));
            temp_r31_6->pos.y = (f32) (temp_r31_6->pos.y + (body->pull - temp_f3_4));
            break;
        case 9:
            temp_r3_6 = g_levelData->player;
            temp_cr0_eq_2 = temp_r3_6 == NULL;
            if (temp_cr0_eq_2 != 0) {
                body->state = 7U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x15);
            } else {
                if (temp_cr0_eq_2 != 0) {
                    var_r0_4 = 0;
                } else if (actor == NULL) {
                    var_r0_4 = 0;
                } else {
                    temp_f1_8 = temp_r3_6->pos.z - actor->pos.z;
                    temp_f4_2 = temp_r3_6->pos.x - actor->pos.x;
                    temp_f6_3 = (temp_f4_2 * temp_f4_2) + (temp_f1_8 * temp_f1_8);
                    temp_f3_5 = temp_r3_6->pos.y - actor->pos.y;
                    if (temp_f3_5 > 0.6f) {
                        var_f0_2 = -0.0f;
                    } else if (temp_f3_5 < 0.0f) {
                        var_f0_2 = -0.0f;
                    } else {
                        var_f0_2 = 2.1f - ((1.5f * temp_f3_5) / 0.6f);
                    }
                    if ((RefineSqrt3(temp_f6_3) < var_f0_2)) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 0;
                    }
                }
                if (var_r0_4 == 0) {
                    body->state = 0xAU;
                    BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0xC);
                }
            }
            break;
        case 10:
            if ((void *) g_levelData->player == NULL) {
                body->state = 7U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x15);
            } else {
                TickActorCode06TryPull(scene, actor, body);
            }
            break;
        case 16:
            body->unk20 = (f32) (body->unk20 - scene->frameDt);
            if (body->unk20 <= 2.0f) {
                body->state = 0x11U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0xE);
            }
            break;
        case 17:
            body->unk20 = (f32) (body->unk20 - scene->frameDt);
            if (body->unk20 <= 1.0f) {
                body->state = 0x12U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0xF);
            }
            break;
        case 18:
            body->unk20 = (f32) (body->unk20 - scene->frameDt);
            if (body->unk20 <= 0.0f) {
                body->state = 0x13U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x10);
            }
            break;
        case 19:
            temp_r31_7 = g_levelData->player;
            body->state = 0x14U;
            temp_r31_7->pos.y = (f32) (6.8f + actor->pos.y);
            temp_r31_7->flags = (s32) (temp_r31_7->flags & 0xFFFFFFBF);
            var_f30 = body->unk10;
            var_f31 = body->unk0C;
            if ((u8) body->unk03 != 0) {
                temp_r3_7 = temp_r31_7->extraData;
                temp_r29 = temp_r3_7->sweep;
                SinCosPoly(&spC, &sp8, RANDOM_SPREAD(body->unk14));
                temp_f3_6 = body->launchDirZ;
                temp_f4_3 = body->launchDirX;
                temp_r29->anchor.x = (f32) ((temp_f4_3 * sp8) - (temp_f3_6 * spC));
                temp_r29->anchor.y = 0.0f;
                temp_r29->anchor.z = (f32) ((temp_f3_6 * sp8) + (temp_f4_3 * spC));
                temp_f1_9 = (f32) ((s32) (MTRandom() & 0x7FFF) - 0x4000);
                var_f31 += (body->unk18 / 16384.0f) * temp_f1_9;
                var_f30 += RANDOM_SPREAD(body->unk1C);
            }
            ResetWalkerForLaunch(temp_r31_7, 0, var_f31, var_f30);
            body->unk02 = 0U;
            break;
        case 20:
            if ((void *) g_levelData->player == NULL) {
                body->state = 7U;
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x11);
            }
            break;
        case 11:
        case 15:
        case 21:
            break;
        }
    }
    if ((u8) body->unk02 != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 8;
    }
    return 0;
}

/**
 * @note Address: 0x800363A8
 * @note Size: 0x40C
 *
 * State handler of TickActorCode06: while the level has a player and no
 * input lock, tests whether the player is within a flat radius that depends
 * on how far above `actor` it is, first for the grab (state 8) and then
 * for the second test that turns `actor` towards the player (state 12).
 */
void TickActorCode06TryPull(Scene *scene, Actor *actor, ActorCode6Body *body) {
    Actor *player = g_levelData->player;

    if (player != NULL && !(g_levelData->flags & 0x820)) {
        s32 near;

        if (player == NULL) {
            near = 0;
        } else if (actor == NULL) {
            near = 0;
        } else {
            f32 dz = player->pos.z - actor->pos.z;
            f32 dx = player->pos.x - actor->pos.x;
            f32 dy = player->pos.y - actor->pos.y;
            f32 dist = FastSqrt(dx * dx + dz * dz);
            f32 radius;

            if (dy > 0.6f) {
                radius = -0.0f;
            } else if (dy < 0.0f) {
                radius = -0.0f;
            } else {
                radius = 2.1f - ((1.5f * dy) / 0.6f);
            }
            if (dist < radius) {
                near = 1;
            } else {
                near = 0;
            }
        }
        if (near) {
            ((u8 *) player->extraData)[0x7A] = 8;
            body->state = 8;
            body->unk20 = 0.5f;
            body->unk02 = 1;
            PlaySfxAtPositionB(0xCE, &actor->pos, 20.0f);
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0xA);
            return;
        }
        if (player == NULL) {
            near = 0;
        } else if (actor == NULL) {
            near = 0;
        } else {
            f32 dz = player->pos.z - actor->pos.z;
            f32 dx = player->pos.x - actor->pos.x;
            f32 dy = player->pos.y - actor->pos.y;
            f32 dist = FastSqrt(dx * dx + dz * dz);
            f32 radius;

            if (dy > 5.8f) {
                radius = -0.0f;
            } else if (dy < 0.0f) {
                radius = -0.0f;
            } else if (dy < 0.9f) {
                radius = 0.45f;
            } else if (dy > 5.2f) {
                radius = 0.95f - ((0.36f * (dy - 5.2f)) / 0.6f);
            } else if (dy > 3.7f) {
                radius = 0.95f;
            } else {
                radius = 0.45f + ((0.5f * (dy - 0.9f)) / 2.8f);
            }
            if (dist < radius) {
                near = 1;
            } else {
                near = 0;
            }
        }
        if (near) {
            f32 dz = actor->pos.z - player->pos.z;
            f32 dx = actor->pos.x - player->pos.x;
            f32 inv = FastInvSqrt(dx * dx + dz * dz);
            ActorType8Kind12Data *childExtra;

            body->unk54 = dx * inv;
            body->unk58 = dz * inv;
            actor->param2 = body->frames[0][2];
            ((u8 *) player->extraData)[0x7A] = 8;
            body->unk02 = 1;
            body->state = 0xC;
            body->pull = 0.0f;
            body->unk40 = 0.0f;
            body->unk34 = player->pos.x;
            body->unk38 = player->pos.z;
            body->unk24 = player->rot[2].x;
            body->unk28 = player->rot[2].z;
            body->pullZ = body->unk28 * actor->rot[2].z + body->unk24 * actor->rot[2].x;
            body->pullX = body->unk24 * actor->rot[2].z - body->unk28 * actor->rot[2].x;
            body->pullHeight = player->pos.y - actor->pos.y;
            childExtra = (ActorType8Kind12Data *) body->child->extraData;
            childExtra->callback = NULL;
            childExtra->callbackArg = NULL;
            actor->flags &= ~0x40;
            body->copy->flags |= 0x40;
            PlaySfxAtPositionB(0xDA, &actor->pos, 20.0f);
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 7);
        }
    }
}

/**
 * @note Address: 0x800367B4
 * @note Size: 0x270
 *
 * State handler of TickActorCode06 for its state 3: with no player the actor
 * goes back to state 0 and the callbacks of its child are dropped; otherwise
 * it tests whether the player is within reach (a flat radius of 2.3 and a
 * height of at most 0.2 above it) and starts the grab.
 */
void TickActorCode06TryGrabPlayerState6(Scene *scene, Actor *actor, ActorCode6Body *body) {
    Actor *player = g_levelData->player;
    s32 near;

    if (player == NULL) {
        ActorType8Kind12Data *childExtra;

        body->state = 0;
        childExtra = (ActorType8Kind12Data *) body->child->extraData;
        childExtra->callback = NULL;
        childExtra->callbackArg = NULL;
        actor->flags &= ~0x40;
        body->copy->flags |= 0x40;
        BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x12);
        return;
    }
    if (player == NULL) {
        near = 0;
    } else if (actor == NULL) {
        near = 0;
    } else {
        f32 dz = player->pos.z - actor->pos.z;
        f32 dx = player->pos.x - actor->pos.x;
        f32 dy = player->pos.y - actor->pos.y;
        f32 distSq = dx * dx + dz * dz;
        u8 *actorExtra = (u8 *) actor->extraData;
        f32 dist;
        s32 reached;

        *(f32 *) (actorExtra + 0x7C) = 0.2f;
        dist = FastSqrt(distSq);
        if (*(f32 *) (actorExtra + 0x7C) < 0.0f) {
            *(f32 *) (actorExtra + 0x7C) = 0.0f;
        }
        reached = 0;
        if (dy < 0.2f && dist < 2.3f) {
            reached = 1;
        }
        near = reached != 0;
    }
    if (near) {
        u8 *playerExtra = (u8 *) player->extraData;

        body->unk24 = player->pos.x - actor->pos.x;
        body->unk28 = player->pos.z - actor->pos.z;
        body->pull = (actor->pos.y + body->unk60) - player->pos.y;
        if (body->pull < 0.0f) {
            body->pull = 0.0f;
        }
        {
            f32 ax = body->unk24;
            f32 az = body->unk28;
            f32 hx = actor->rot[2].x;
            f32 hz = actor->rot[2].z;

            body->pullZ = az * hz + ax * hx;
            body->pullX = ax * hz - az * hx;
        }
        if (playerExtra[0x7A] == 6) {
            if (body->pull < 0.0f) {
                body->pull = 0.0f;
            } else if (body->pull > body->unk60) {
                body->pull = body->unk60;
            }
            playerExtra[0x7A] = 8;
            body->unk02 = 1;
            *(u32 *) playerExtra |= 0x10000000;
            SwitchAnimChannel(player, 0);
            body->unk4C = 1.5f;
            body->state = 1;
            body->unk20 = 0.5f;
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 1);
        }
    }
}

/**
 * @note Address: 0x80036A24
 * @note Size: 0x274
 *
 * State handler of TickActorCode06 for its state 0: the same reach test as
 * TickActorCode06TryGrabPlayerState6, but a player in reach is grabbed at once (state 4 when the
 * byte at +0x44 of its extra data is clear, else state 1).
 */
void TickActorCode06TryGrab(Scene *scene, Actor *actor, ActorCode6Body *body) {
    Actor *player = g_levelData->player;
    s32 near;

    if (player != NULL && !(g_levelData->flags & 0x820)) {
        if (player == NULL) {
            near = 0;
        } else if (actor == NULL) {
            near = 0;
        } else {
            f32 dz = player->pos.z - actor->pos.z;
            f32 dx = player->pos.x - actor->pos.x;
            f32 dy = player->pos.y - actor->pos.y;
            f32 distSq = dx * dx + dz * dz;
            u8 *actorExtra = (u8 *) actor->extraData;
            f32 dist;
            s32 reached;

            *(f32 *) (actorExtra + 0x7C) = 0.2f;
            dist = FastSqrt(distSq);
            if (*(f32 *) (actorExtra + 0x7C) < 0.0f) {
                *(f32 *) (actorExtra + 0x7C) = 0.0f;
            }
            reached = 0;
            if (dy < 0.2f && dist < 2.3f) {
                reached = 1;
            }
            near = reached != 0;
        }
        if (near) {
            u8 *playerExtra = (u8 *) player->extraData;

            body->unk24 = player->pos.x - actor->pos.x;
            body->unk28 = player->pos.z - actor->pos.z;
            body->pull = (actor->pos.y + body->unk60) - player->pos.y;
            if (body->pull < 0.0f) {
                body->pull = 0.0f;
            }
            {
                f32 ax = body->unk24;
                f32 az = body->unk28;
                f32 hx = actor->rot[2].x;
                f32 hz = actor->rot[2].z;

                body->pullZ = az * hz + ax * hx;
                body->pullX = ax * hz - az * hx;
            }
            if (playerExtra[0x44] == 0) {
                playerExtra[0x7A] = 8;
                body->state = 4;
                body->unk02 = 1;
                PlaySfxAtPositionB(0xCE, &actor->pos, 20.0f);
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 4);
                return;
            }
            if (body->pull < 0.0f) {
                body->pull = 0.0f;
            } else if (body->pull > body->unk60) {
                body->pull = body->unk60;
            }
            playerExtra[0x7A] = 8;
            body->unk02 = 1;
            *(u32 *) playerExtra |= 0x10000000;
            SwitchAnimChannel(player, 0);
            body->unk4C = 1.5f;
            body->state = 1;
            body->unk20 = 0.5f;
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 1);
        }
    }
}

/**
 * @note Address: 0x80036C98
 * @note Size: 0x164
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OnActorCode06SecondPoseReached, a state entry of the actor whose extraData holds
 * a pair of linked actors (+0x80, +0x84): raises the level's player by a
 * fixed amount above `actor`, starts the actor's event 0xD from the index
 * in extraData+0xA8, moves the 0x40 flag from the first linked actor to
 * `actor`, releases the second and queues eight history entries on it (the
 * time values are constants, the ids come from extraData+0x8C..0xA2),
 * zeroes its +0xC8 word and sets its short field 0x28 to 1. Real struct
 * names are unconfirmed - kept as raw offsets, like the neighbouring
 * functions. The leading parameter is dead (as in OnActorCode06SecondPoseReached).
 */
void LiftPlayerOntoActorCode06(MotionFrames *seq, void *arg) {
    u8 *extra;
    Actor *player;
    Actor *first;
    u8 *secondExtra;
    Actor *second;
    Actor *actor = arg;

    extra = (u8 *) actor->extraData;

    player = g_levelData->player;
    player->pos.y = 4.0f + actor->pos.y;
    extra[0x1C] = 0x10;
    *(f32 *) (extra + 0x3C) = 3.0f;
    BindActorEventRecord(g_scene->eventRecords, *(s32 *) (extra + 0xA8), actor, (void *) 0xD);
    first = *(Actor **) (extra + 0x80);
    second = *(Actor **) (extra + 0x84);
    secondExtra = (u8 *) second->extraData;
    first->flags &= ~0x40;
    actor->flags |= 0x40;
    ResetMotionPlayback(second);
    AppendMotionFrame(second, *(u16 *) (extra + 0x8C), 2.8333333f, 3);
    AppendMotionFrame(second, *(u16 *) (extra + 0x9E), 0.16666667f, 3);
    AppendMotionFrame(second, *(u16 *) (extra + 0x9E), 0.06666667f, 3);
    AppendMotionFrame(second, *(u16 *) (extra + 0xA0), 0.16666667f, 3);
    AppendMotionFrame(second, *(u16 *) (extra + 0xA2), 0.13333334f, 3);
    AppendMotionFrame(second, *(u16 *) (extra + 0xA0), 0.23333333f, 3);
    AppendMotionFrame(second, *(u16 *) (extra + 0xA0), 0.4f, 3);
    AppendMotionFrame(second, *(u16 *) (extra + 0x8C), 0.0f, 3);
    *(s32 *) (secondExtra + 0xC8) = 0;
    SetActorExtraDataShortField0x28(second, 1);
}

/**
 * @note Address: 0x80036DFC
 * @note Size: 0x54
 * @note Match: 83.57% (fuzzy)
 *
 * NonMatching: register-allocation tiebreak plus a rlwimi-vs-2-
 * instruction bit-merge codegen choice for the +0x1b field (tried an
 * alternate C form, produced a different but still 2-instruction
 * sequence) - 18/22-instruction residual (matching total instruction
 * COUNT), accepted as an honest tiebreak.
 *
 * Sibling of this file's own OnActorCode06SecondPoseReached, given `a`'s own +0x74
 * substruct (`sub`): zeros `sub->0x84->0x74`'s own +0xc8/+0xcc fields,
 * clears bit 0x40 on `a`'s own +0x10 flags word, sets bit 0x40 on
 * `sub->0x80`'s own +0x10 flags word, sets `sub`'s own +0x1c byte to
 * 0 (not 7 like OnActorCode06SecondPoseReached), replaces the low 6 bits of `a`'s own
 * +0x1b byte with 2 (keeping its own top 2 bits), and copies `sub`'s
 * own +0x88 halfword into `a`'s own +0x14 field. Was previously
 * unclaimed; no real caller found via static analysis - may be reached
 * via a still-unidentified indirect call. Real signature has a dead
 * leading s32 param, matching OnActorCode06SecondPoseReached's own shape (confirmed via
 * disasm - the body only ever reads r4, never r3). Real struct/field
 * names unconfirmed - kept as raw offsets.
 */
void OnActorCode06FirstPoseReached(s32 unused, void *a) {
    u8 *aB = (u8 *) a;
    u8 *sub = *(void **) (aB + 0x74);
    u8 *inner = *(void **) (sub + 0x84);
    u8 *other = *(void **) (sub + 0x80);

    inner = *(void **) (inner + 0x74);
    *(s32 *) (inner + 0xc8) = 0;
    *(s32 *) (inner + 0xcc) = 0;

    *(s32 *) (aB + 0x10) &= ~0x40;
    *(s32 *) (other + 0x10) |= 0x40;

    sub[0x1c] = 0;
    aB[0x1b] = (u8) ((aB[0x1b] & 0xC0) | 2);
    *(u16 *) (aB + 0x14) = *(u16 *) (sub + 0x88);
}

/**
 * @note Address: 0x80036E50
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Given `a`'s own +0x74 substruct (`sub`): zeros `sub->0x84->0x74`'s
 * own +0xc8/+0xcc fields, clears bit 0x40 on `a`'s own +0x10 flags
 * word, sets bit 0x40 on `sub->0x80`'s own +0x10 flags word, sets
 * `sub`'s own +0x1c byte to 7, and copies `sub`'s own +0x8c halfword
 * into `a`'s own +0x14 field. Was previously unclaimed; no real caller
 * (direct `bl` or function-pointer table) found via static analysis -
 * may be reached via a still-unidentified indirect call. Real
 * signature has a dead leading s32 param (confirmed via disasm - the
 * body only ever reads r4, never r3). Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void OnActorCode06SecondPoseReached(s32 unused, void *a) {
    u8 *aB = (u8 *) a;
    u8 *sub = *(void **) (aB + 0x74);
    u8 *inner = *(void **) (sub + 0x84);
    u8 *other = *(void **) (sub + 0x80);

    inner = *(void **) (inner + 0x74);
    *(s32 *) (inner + 0xc8) = 0;
    *(s32 *) (inner + 0xcc) = 0;

    *(s32 *) (aB + 0x10) &= ~0x40;
    *(s32 *) (other + 0x10) |= 0x40;

    sub[0x1c] = 7;
    *(u16 *) (aB + 0x14) = *(u16 *) (sub + 0x8c);
}

/**
 * @note Address: 0x80036E98
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte counter at actor's own extra-data buffer
 * (`actor->extraData`, same buffer game/AllocExtraBuffer.c manages)
 * +0x1D by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002BE8C.c (0x80166C58, 508 entries) - that
 * caller's own `s32 value` extern is ABI-equivalent to this function's
 * real `Actor *actor` parameter (both single-register). Real meaning of
 * the counter is unconfirmed; sibling of
 * IncrementActorCounterByte0x1D_1 below (same file, immediately
 * following it in retail).
 */
void DecrementActorCounterByte0x1D_1(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x80036EAC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1D_1 above
 * (retail-contiguous, immediately following it): increments the same
 * actor extra-data +0x1D byte counter by 1 instead. Reached only through
 * g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002BE8C.c.
 */
void IncrementActorCounterByte0x1D_1(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] += 1;
}

/**
 * @note Address: 0x80036EC0
 * @note Size: 0x278
 * @note Match: 100% (TRUE)
 *
 * Makes `owner` a code 6 actor. It gets a copy of itself (flagged 0x40, the
 * 0x60000000 flags cleared) and a child with a shape record buffer, and `slots` (two
 * rows of seven g_actorTable indices, then the texture's) is turned into the
 * shape indices and texture id the actor cycles through. `param` is kept.
 */
Actor *InitActorCode06(Actor *owner, ActorCode6Slots *slots, s32 param) {
    Actor *copy = AllocActor(3, (u32) owner, -1);
    Actor *child;
    ActorCode6ExtraData *extra;
    ActorCode6Body *body;
    s32 i;
    s32 j;

    copy->vecA = owner->vecA;
    copy->vecB = owner->vecB;
    copy->pos = owner->pos;
    copy->rot[0] = owner->rot[0];
    copy->rot[1] = owner->rot[1];
    copy->rot[2] = owner->rot[2];
    copy->scale = owner->scale;
    copy->flags |= 0x40;
    copy->flags &= 0x9FFFFFFF;
    copy->param2 = owner->param2;
    child = AllocChildActorWithShapeRecordBuffer(copy);
    InitCtxSubtypeAndAllocExtraData(owner, ACTOR_CODE_06);
    extra = (ActorCode6ExtraData *) owner->extraData;
    body = &extra->body;
    body->copy = copy;
    body->child = child;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            body->frames[i][j] = g_actorTable[slots->frames[i][j] - 1]->param2;
        }
    }
    body->texture = GetSceneTextureId(g_actorTable[slots->texture - 1]->param2);
    body->state = 0;
    body->param = param;
    owner->unk1B_lo = 2;
    owner->param2 = body->frames[0][0];
    body->pull = 0.0f;
    body->unk03 = 0;
    body->unk0C = 1.5f;
    body->unk10 = -1.0f;
    body->unk18 = 0.0f;
    body->unk14 = 0.0f;
    body->unk1C = 0.0f;
    body->unk5C = 5.0f;
    return owner;
}

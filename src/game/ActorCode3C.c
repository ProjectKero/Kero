#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawParticleBillboards.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/ParticleTask.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TevStageSetters.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/fn_800ABD74.h"
#include "game/fn_8008F928.h"


#include "game/fn_8008F95C.h"
#include "m2c_macros.h"
#include "game/ActorCode3CExtraData.h"
#include "game/ActorTick.h"
#include "game/AllocActor.h"
#include "game/LevelPlayerProximity.h"
#include "game/GameState.h"
#include "game/InitActorSubStateType3.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/TickActorCode3C.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/AllocParticleTask.h"
#include "game/fn_8008F994.h"

extern const f32 lbl_8029E87C;
extern const f32 lbl_8029E880;
extern const f32 lbl_8029E890;
extern const f32 lbl_8029E894;


extern const f32 lbl_8029E884; /* real .sdata2 float constant, real value/purpose unconfirmed. */


extern const f32 lbl_8029E878; /* real .sdata2 float constant, real value/purpose unconfirmed. */


extern const f32 lbl_8029E888; /* real .sdata2 float constant, real value/purpose unconfirmed. */


extern const f32 lbl_8029E88C; /* real .sdata2 float constant, real value/purpose unconfirmed. */


extern const f32 lbl_8029E87C; /* real .sdata2 float constant, real value/purpose unconfirmed. */

/**
 * @note Address: 0x8008F4C8
 * @note Size: 0x460
 *
 * Draw callback of a ParticleTask whose particles are drawn as plain white
 * quads that face the camera: `size` either side of the particle's position,
 * turned by its `spare` angle when that is not 0, with the whole texture on
 * each. The texture is the one in the extra data of the node's owner (two
 * pointers up). Fog and lighting are off and the blend is the usual source
 * alpha one while it draws; Z is written when the task's flag 0x2000 is set.
 *
 * NonMatching: retail reloads the texture coordinate constants at every vertex and saves five registers with stmw.
 */
void DrawParticleBillboards(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 worldMtx;
    AlignedMtx44 cameraMtx;
    f32 in[4][3];
    f32 out[4][3];
    Actor *owner = **(Actor ***) node;
    s32 fogWasOn;
    s32 i;
    TaskParticle *p;

    if (((ParticleTask *) item)->liveCount > 0) {
        RenderSlotExtraData *ownerExtra;

        fn_800ABD74(item, node, cameraMtx.m);
        ownerExtra = owner->extraData;
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(*(s16 *) ((u8 *) ownerExtra + 0x1C));
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (((ParticleTask *) item)->flags >> 0xD) & 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (((ParticleTask *) item)->flags & 0x20) {
            BuildNodeLocalToWorldMtx(worldMtx.m, node);
        }
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);
        FlushChannelState();
        p = ((ParticleTask *) item)->particles;
        for (i = 0; i < ((ParticleTask *) item)->count; i++, p++) {
            if (p->age >= lbl_8029E878) {
                u32 packed = 0xFFFFFFFF;
                u8 *color = (u8 *) &packed;

                if (p->spare != lbl_8029E878) {
                    f32 sinA;
                    f32 cosA;
                    f32 a;
                    f32 b;

                    SinCosPoly(&sinA, &cosA, p->spare);
                    a = p->size * (cosA + sinA);
                    b = p->size * (cosA - sinA);
                    in[0][0] = -a;
                    in[0][1] = b;
                    in[0][2] = lbl_8029E878;
                    in[1][0] = b;
                    in[1][1] = a;
                    in[1][2] = lbl_8029E878;
                    in[2][0] = a;
                    in[2][1] = -b;
                    in[2][2] = lbl_8029E878;
                    in[3][0] = -b;
                    in[3][1] = -a;
                    in[3][2] = lbl_8029E878;
                } else {
                    f32 s = p->size;

                    in[0][0] = -s;
                    in[0][1] = s;
                    in[0][2] = lbl_8029E878;
                    in[1][0] = s;
                    in[1][1] = s;
                    in[1][2] = lbl_8029E878;
                    in[2][0] = s;
                    in[2][1] = -s;
                    in[2][2] = lbl_8029E878;
                    in[3][0] = -s;
                    in[3][1] = -s;
                    in[3][2] = lbl_8029E878;
                }
                if (((ParticleTask *) item)->flags & 0x20) {
                    TransformPoint(&cameraMtx.m[3][0], &p->pos, worldMtx.m);
                } else {
                    cameraMtx.m[3][0] = p->pos.x;
                    cameraMtx.m[3][1] = p->pos.y;
                    cameraMtx.m[3][2] = p->pos.z;
                }
                TransformPoints(cameraMtx.m, out, in, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(out[0][0], out[0][1], out[0][2]);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E878, lbl_8029E878);
                GXPosition3f32(out[1][0], out[1][1], out[1][2]);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E87C, lbl_8029E878);
                GXPosition3f32(out[2][0], out[2][1], out[2][2]);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E87C, lbl_8029E87C);
                GXPosition3f32(out[3][0], out[3][1], out[3][2]);
                GXColor4u8(color[0], color[1], color[2], color[3]);
                GXTexCoord2f32(lbl_8029E878, lbl_8029E87C);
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

/**
 * @note Address: 0x8008F928
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-identical twin of game/fn_80050F5C.c's own function (same
 * instruction sequence, confirmed via disasm) - accumulates a 2D delta
 * from `a`'s own +0x38/+0x40 (an x/z-style position pair) against `b`'s
 * own +0x0/+0x8 fields into `out`'s own +0x0/+0x8 fields: `out->0 +=
 * b->8 - a->0x40`, `out->8 -= b->0 - a->0x38`. Was previously
 * unclaimed; 4 real call sites confirmed (0x800885f0 and 3 siblings),
 * all themselves still fully unclaimed. Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008F928(void *a, void *b, void *out) {
    u8 *aB = (u8 *) a;
    u8 *bB = (u8 *) b;
    u8 *outB = (u8 *) out;
    f32 dz = *(f32 *) (bB + 0) - *(f32 *) (aB + 0x38);

    *(f32 *) (outB + 0) += *(f32 *) (bB + 8) - *(f32 *) (aB + 0x40);
    *(f32 *) (outB + 8) -= dz;
}

/**
 * @note Address: 0x8008F95C
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Fills `dst`'s own +0x40/+0x44/+0x48/+0x4c fields with 4 distinct
 * pooled float constants, and its own +0x50/+0x54/+0x58/+0x5c fields
 * with the SAME pooled float constant repeated 4 times. Callers also pass
 * the object they just gave fn_8008F928 and a scale (1.0f); neither is
 * read. Was previously
 * unclaimed, address-contiguous right after this file's own
 * fn_8008F928; 4 real call sites confirmed (0x80088600 and 3 siblings,
 * each immediately following one of fn_8008F928's own 4 call sites),
 * all themselves still fully unclaimed. Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008F95C(void *owner, void *dst, f32 scale) {
    u8 *aB = (u8 *) dst;

    *(f32 *) (aB + 0x40) = lbl_8029E884;
    *(f32 *) (aB + 0x50) = lbl_8029E878;
    *(f32 *) (aB + 0x44) = lbl_8029E888;
    *(f32 *) (aB + 0x54) = lbl_8029E878;
    *(f32 *) (aB + 0x48) = lbl_8029E88C;
    *(f32 *) (aB + 0x58) = lbl_8029E878;
    *(f32 *) (aB + 0x4c) = lbl_8029E87C;
    *(f32 *) (aB + 0x5c) = lbl_8029E878;
}

/**
 * @note Address: 0x8008F994
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Guard chain: arg0+0x8 and (that)+0x68 are both treated as "maybe absent"
 * pointers (returns 1 if either is NULL), otherwise returns whether
 * (that)+0x38 is zero. Real struct/field names unconfirmed.
 */
s32 fn_8008F994(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    temp_r3_2 = M2C_FIELD(arg0, void **, 8);
    if (temp_r3_2 == NULL) {
        return 1;
    }
    temp_r3 = M2C_FIELD(temp_r3_2, void **, 0x68);
    if (temp_r3 == NULL) {
        return 1;
    }
    return M2C_FIELD(temp_r3, s32 *, 0x38) == 0;
}

/**
 * @note Address: 0x8008F9CC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Same arg0+0x8 -> (that)+0x68 nested-pointer chain as fn_8008F994
 * above: sets bit 0x4 of (that)+0x68's own +0x18 u16 field when the
 * chain is non-NULL, then always returns 0.
 */
s32 fn_8008F9CC(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = M2C_FIELD(arg0, void **, 8);
    if (temp_r3 == NULL) {
        return 0;
    }
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x68);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, u16 *, 0x18) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 0x18) | 4);
    }
    return 0;
}

/**
 * @note Address: 0x8008FA00
 * @note Size: 0x3F4
 *
 * Tick callback of a code 0x3C actor, a gadget that reacts to the level
 * player coming near. State 0 waits for a level player and picks state 2 if
 * it is near, else 1. State 1 returns to 0 when the player is gone; when it
 * comes near the gadget spawns a sound-emitter actor at the origin of its
 * space (SpawnPositionedEmitter) with a type-5 actor carrying a task (AllocParticleTask, table
 * entry 6, or 8 when `kind` is not -1) whose callbacks fn_8008F9CC and
 * fn_8008F994 are registered by InitActorSubStateType3, plays a sound and
 * goes to 2. State 2 returns to 0 when the player is gone and to 1 when it
 * moves away. Returns 0.
 *
 * NonMatching: register numbering only (retail keeps the extra data in r4 and the level player in r3; ours the other way round).
 */
s32 TickActorCode3C(ActorTick *tick, Actor *actor) {
    ActorCode3CExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0:
        if (g_levelData->player != NULL) {
            if (IsLevelPlayerNear(actor, lbl_8029E890, lbl_8029E880)) {
                extra->state = 2;
            } else {
                extra->state = 1;
            }
        }
        break;
    case 1:
        if (g_levelData->player == NULL) {
            extra->state = 0;
        } else if (IsLevelPlayerNear(actor, lbl_8029E890, lbl_8029E880)) {
            ActorCode3CExtraData *self;
            Actor *emitter;
            Actor *carrier;

            extra->state = 2;
            self = actor->extraData;
            emitter = SpawnPositionedEmitter(actor, lbl_8029E878, lbl_8029E880, lbl_8029E878);
            emitter->flags &= ~0x20000040;
            emitter->flags |= 0x100000;
            carrier = AllocActor(5, (u32) emitter, -1);
            if (self->kind == -1) {
                carrier->particleItems[0] = AllocParticleTask(carrier, 6, 6, &emitter->pos, emitter);
            } else {
                carrier->particleItems[0] = AllocParticleTask(carrier, 8, 6, &emitter->pos, emitter);
            }
            carrier->flags &= ~0x20000040;
            carrier->flags |= 0x100000;
            InitActorSubStateType3(emitter, lbl_8029E87C, fn_8008F9CC, fn_8008F994);
            PlaySfxAtPositionB(0x129, &actor->pos, lbl_8029E894);
        }
        break;
    case 2:
        if (g_levelData->player == NULL) {
            extra->state = 0;
        } else if (!IsLevelPlayerNear(actor, lbl_8029E890, lbl_8029E880)) {
            extra->state = 1;
        }
        break;
    }
    return 0;
}

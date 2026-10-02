#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode.h"
#include "game/ActorType8ExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/AllocActorWithBytes.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendColorKeyframe.h"
#include "game/AppendTextureKeyframe.h"
#include "game/AimCurveExtraData.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderSlotFlags.h"
#include "game/MotionTrailBuffer.h"
#include "game/Mtx33ToMtx44.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ResetActorSubStateAt0x10.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SetRenderSlotFlags2.h"
#include "game/SharedConstants.h"
#include "game/ShapeRecord.h"
#include "game/TrailDecalPrimitiveHook.h"
#include "game/fn_80032C58.h"
#include "game/AddTextureKeyframe.h"
#include "game/InitAimCurve.h"

extern MotionTrailBuffer g_motionTrailBuffer;
extern const f32 lbl_8029D504;
extern const f32 lbl_8029D540;
extern const f32 lbl_8029D544;

/**
 * @note Address: 0x8004CF58
 * @note Size: 0x2FC
 * @note Match: 97.41% (fuzzy)
 *
 * Sets up the aiming curve on `curve`: makes it an ACTOR_CODE_AIM_CURVE
 * actor, gives it and `landing` their history carriers, puts `landing` a
 * fixed offset (rotated by the curve's basis) from the curve, then builds its
 * two decals: the rainbow one plays the color track queued in
 * g_motionTrailBuffer's ring, the target one the texture track queued in its
 * second list (the texture ids it will bind are noted in trackedKinds). Both
 * decals are started and the curve is returned.
 */
Actor *InitAimCurve(Actor *curve, Actor *landing) {
    AimCurveExtraData *aim;
    Actor *carrierA;
    Actor *carrierB;
    Actor *rainbow;
    Actor *targetDecal;
    ShapeRecord *shape;
    ShapePrimitive *prim;
    ActorType8Kind12Data *trailExtra;
    Vec offset;
    AlignedMtx44 basis;
    s32 i;
    u16 texture;

    InitCtxSubtypeAndAllocExtraData(curve, ACTOR_CODE_AIM_CURVE);
    aim = curve->extraData;
    carrierA = AllocChildActorWithShapeRecordBuffer(curve);
    carrierB = AllocChildActorWithShapeRecordBuffer(landing);
    aim->trailA = carrierA;
    aim->trailB = carrierB;
    aim->curve = curve;
    aim->landing = landing;
    aim->flags = 0;
    aim->phase = 7;
    aim->timer = lbl_8029D504;
    curve->callback = TrailDecalPrimitiveHook;
    landing->pos.x = curve->pos.x;
    landing->pos.y = curve->pos.y;
    landing->pos.z = curve->pos.z;
    offset.x = lbl_8029D504;
    offset.y = lbl_8029D540;
    offset.z = lbl_8029D544;
    Mtx33ToMtx44(basis.m, curve->rot);
    RotatePoint(&offset, &offset, basis.m);
    AddVec(&landing->pos, &landing->pos, &offset);
    landing->rot[0] = curve->rot[0];
    landing->rot[1] = curve->rot[1];
    landing->rot[2] = curve->rot[2];

    trailExtra = aim->trail->extraData;
    rainbow = AllocActorWithBytes(curve, 0x10, 0);
    trailExtra->decal = rainbow;
    aim->rainbow = rainbow;
    ResetActorSubStateAt0x10(rainbow);
    for (i = 0; i < g_motionTrailBuffer.ringCounter; i++) {
        AppendColorKeyframe(rainbow, g_motionTrailBuffer.ring[i].color, g_motionTrailBuffer.ring[i].time);
    }
    shape = g_scene->shapeTable->entries[curve->param2].shape;
    prim = &shape->firstPrimitive;
    for (i = 0; i < shape->primitiveCount; i++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (i == 1) {
            ((ActorType8DecalData *) rainbow->extraData)->textureId = prim->textureId;
            break;
        }
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    }

    targetDecal = AllocActorWithBytes(curve, 0x11, 0);
    ((ActorType8DecalData *) rainbow->extraData)->next = targetDecal;
    aim->targetDecal = targetDecal;
    AddTextureKeyframe(targetDecal);
    for (i = 0; i < g_motionTrailBuffer.entryCount2; i++) {
        g_motionTrailBuffer.trackedKinds[i] = AppendTextureKeyframe(targetDecal, g_motionTrailBuffer.entryKinds2[i], g_motionTrailBuffer.entryTimes2[i], 4);
    }
    shape = g_scene->shapeTable->entries[curve->param2].shape;
    prim = &shape->firstPrimitive;
    for (i = 0; i < shape->primitiveCount; i++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (i == 4) {
            texture = prim->textureId;
            break;
        }
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    }
    g_motionTrailBuffer.trackedKinds[g_motionTrailBuffer.entryCount2 - 1] = texture;
    SetRenderSlotFlags2(aim->rainbow, 1);
    fn_80032C58(aim->targetDecal, 1);
    return curve;
}

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorCode.h"
#include "game/ActorType8ExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/AllocActorWithBytes.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendColorKeyframe.h"
#include "game/AppendTextureKeyframe.h"
#include "game/ChampionBallMarkerExtraData.h"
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
#include "game/sweep/fn_80032C34.h"
#include "game/InitChampionBallMarker.h"

extern MotionTrailBuffer g_motionTrailBuffer;
extern const f32 lbl_8029D504;
extern const f32 lbl_8029D540;
extern const f32 lbl_8029D544;

/**
 * @note Address: 0x8004CF58
 * @note Size: 0x2FC
 *
 * Sets up a Champion mode ball marker on `marker`: makes it a code 5 actor,
 * gives it and `landing` their history carriers, puts `landing` a fixed
 * offset (rotated by the marker's basis) from the marker, then builds the
 * marker's two decals: the first plays the color track queued in
 * g_motionTrailBuffer's ring, the second the texture track queued in its
 * second list (the texture ids it will bind are noted in trackedKinds). Both
 * decals are started and the marker is returned.
 */
Actor *InitChampionBallMarker(Actor *marker, Actor *landing) {
    ChampionBallMarkerExtraData *mark;
    Actor *carrierA;
    Actor *carrierB;
    Actor *decalA;
    Actor *decalB;
    ShapeRecord *shape;
    ShapePrimitive *prim;
    ActorType8Kind12Data *trailExtra;
    Vec offset;
    AlignedMtx44 basis;
    s32 i;
    u16 texture;

    InitCtxSubtypeAndAllocExtraData(marker, ACTOR_CODE_05);
    mark = marker->extraData;
    carrierA = AllocChildActorWithShapeRecordBuffer(marker);
    carrierB = AllocChildActorWithShapeRecordBuffer(landing);
    mark->trailA = carrierA;
    mark->trailB = carrierB;
    mark->marker = marker;
    mark->landing = landing;
    mark->flags = 0;
    mark->phase = 7;
    mark->timer = lbl_8029D504;
    marker->callback = TrailDecalPrimitiveHook;
    landing->pos.x = marker->pos.x;
    landing->pos.y = marker->pos.y;
    landing->pos.z = marker->pos.z;
    offset.x = lbl_8029D504;
    offset.y = lbl_8029D540;
    offset.z = lbl_8029D544;
    Mtx33ToMtx44(basis.m, marker->rot);
    RotatePoint(&offset, &offset, basis.m);
    AddVec(&landing->pos, &landing->pos, &offset);
    landing->rot[0] = marker->rot[0];
    landing->rot[1] = marker->rot[1];
    landing->rot[2] = marker->rot[2];

    trailExtra = mark->trail->extraData;
    decalA = AllocActorWithBytes(marker, 0x10, 0);
    trailExtra->decal = decalA;
    mark->decalA = decalA;
    ResetActorSubStateAt0x10(decalA);
    for (i = 0; i < g_motionTrailBuffer.ringCounter; i++) {
        AppendColorKeyframe(decalA, g_motionTrailBuffer.ring[i].color, g_motionTrailBuffer.ring[i].time);
    }
    shape = g_scene->shapeTable->entries[marker->param2].shape;
    prim = &shape->firstPrimitive;
    for (i = 0; i < shape->primitiveCount; i++) {
        GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
        if (i == 1) {
            ((ActorType8DecalData *) decalA->extraData)->textureId = prim->textureId;
            break;
        }
        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
    }

    decalB = AllocActorWithBytes(marker, 0x11, 0);
    ((ActorType8DecalData *) decalA->extraData)->next = decalB;
    mark->decalB = decalB;
    fn_80032C34(decalB);
    for (i = 0; i < g_motionTrailBuffer.entryCount2; i++) {
        g_motionTrailBuffer.trackedKinds[i] = AppendTextureKeyframe(decalB, g_motionTrailBuffer.entryKinds2[i], g_motionTrailBuffer.entryTimes2[i], 4);
    }
    shape = g_scene->shapeTable->entries[marker->param2].shape;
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
    SetRenderSlotFlags2(mark->decalA, 1);
    fn_80032C58(mark->decalB, 1);
    return marker;
}

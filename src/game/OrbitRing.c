#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode1FExtraData.h"
#include "game/ActorCode22ExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/AllocActorWithBytes.h"
#include "game/AppendTextureKeyframe.h"
#include "game/BuildRotationMatrices.h"
#include "game/ClearActorExtraDataFlag0x2At0x22.h"
#include "game/InitActorExtraDataForCode1F.h"
#include "game/MtxRowConcat.h"
#include "game/Mtx44Identity.h"
#include "game/RenderSlotFlags.h"
#include "game/RotateVectors.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/TransformPoint.h"
#include "game/UnitAxes.h"
#include "game/sweep/fn_80032C34.h"
#include "game/OrbitRing.h"

extern f32 lbl_8016BC20[5]; /* real .data object, size 0x14 */
extern const f32 lbl_8029DDFC;
extern const f32 lbl_8029DE10;
extern const f32 lbl_8029DE18;
extern const f32 lbl_8029DE30;
extern const f32 lbl_8029DE38;
extern const f32 lbl_8029DE3C;
extern const f32 lbl_8029DE40;
extern const f32 lbl_8029DE44;
extern const f32 lbl_8029DE48;
extern const f32 lbl_8029DE58;
extern const f32 lbl_8029DE5C;

/**
 * @note Address: 0x80068A20
 * @note Size: 0x384
 * @note Match: 99.82% (fuzzy)
 *
 * Turns the orbit ring of `extra` by `angle`. The hub and the spare take the
 * centre position raised by lbl_8029DDFC (the spare by lbl_8029DE10 more) and
 * face along `angle`. Each of the six ring actors is put on a circle round the
 * centre, a sixth of a turn after the one before, and faced along `angle`; its
 * spark, unless it is flagged 0x20000000, goes to the same spot (raised by
 * lbl_8029DE10) with a tilt of its own.
 *
 * NonMatching: float register numbering in the tilt angle, and the int-to-double
 * bias constant of the unit's .sdata2 pool.
 */
void TurnOrbitRing(ActorCode22ExtraData *extra, f32 angle) {
    AlignedMtx44 orbit;
    AlignedMtx44 shift;
    AlignedMtx44 base;
    AlignedMtx44 turn;
    AlignedMtx44 tilt;
    Vec basis[3];
    Vec point;
    s32 i;

    RotYToMtx44(turn.m, angle);
    RotateVectors(turn.m, &extra->hub->rot[0], g_unitAxes, 3);
    extra->hub->flags |= ACTOR_FLAG_ROTATED;
    extra->hub->pos.x = extra->center->pos.x;
    extra->hub->pos.y = lbl_8029DDFC + extra->center->pos.y;
    extra->hub->pos.z = extra->center->pos.z;
    if (extra->spare != NULL) {
        RotateVectors(turn.m, &extra->spare->rot[0], g_unitAxes, 3);
        extra->spare->flags |= ACTOR_FLAG_ROTATED;
        extra->spare->pos.x = extra->center->pos.x;
        extra->spare->pos.y = lbl_8029DE10 + (lbl_8029DDFC + extra->center->pos.y);
        extra->spare->pos.z = extra->center->pos.z;
    }

    for (i = 0; i < 6; i++) {
        Mtx44Identity(shift.m);
        base = shift;
        shift.m[3][0] = -extra->center->pos.x;
        shift.m[3][1] = lbl_8029DDFC - extra->center->pos.y;
        shift.m[3][2] = lbl_8029DE38 - extra->center->pos.z;
        RotYToMtx44(turn.m, lbl_8029DE3C * (f32) i + angle);
        base.m[3][0] = extra->center->pos.x;
        base.m[3][1] = extra->center->pos.y;
        base.m[3][2] = extra->center->pos.z;
        ConcatMtx44(orbit.m, shift.m, turn.m);
        ConcatMtx44(orbit.m, orbit.m, base.m);
        point.x = extra->center->pos.x;
        point.y = extra->center->pos.y;
        point.z = extra->center->pos.z;
        TransformPoint(&extra->ring[i]->pos, &point, orbit.m);
        RotYToMtx44(turn.m, angle);
        RotateVectors(turn.m, &extra->ring[i]->rot[0], g_unitAxes, 3);
        extra->ring[i]->flags |= ACTOR_FLAG_ROTATED;
        if (!(extra->spark[i]->flags & 0x20000000)) {
            RotYToMtx44(tilt.m, lbl_8029DE40 * (lbl_8029DE48 * (f32) i + lbl_8029DE44) / lbl_8029DE44);
            RotateVectors(tilt.m, basis, g_unitAxes, 3);
            TransformPoint(&extra->spark[i]->pos, &point, orbit.m);
            extra->spark[i]->pos.y += lbl_8029DE10;
            RotateVectors(turn.m, &extra->spark[i]->rot[0], basis, 3);
            extra->spark[i]->flags |= ACTOR_FLAG_ROTATED;
        }
    }
}

/**
 * @note Address: 0x80068DA4
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Stores the 5 float arguments into the real .data global lbl_8016BC20, in a
 * disasm-confirmed non-sequential order: [0]=a, [1]=c, [2]=d, [3]=e, [4]=b.
 * Real per-field meaning unconfirmed - no other consumer of this global found
 * yet.
 */
void SetFiveFloatGlobalFields(f32 a, f32 b, f32 c, f32 d, f32 e) {
    lbl_8016BC20[0] = a;
    lbl_8016BC20[1] = c;
    lbl_8016BC20[2] = d;
    lbl_8016BC20[3] = e;
    lbl_8016BC20[4] = b;
}

/**
 * @note Address: 0x80068DC0
 * @note Size: 0x2C4
 * @note Match: 100% (TRUE)
 *
 * Sets up the orbit ring on `actor` (extra data code 0x22). The hub, the six
 * ring actors and the top actor get extra data code 0x24 that says which part
 * of the ring they are; the sparks get code 0x1F. With a `shapeSource` a
 * shadow actor is made that shows the textures of `actor` and `shapeSource`.
 * Finally a sound emitter is started on `actor` and the ring is placed.
 */
void InitOrbitRing(Actor *actor, Actor *shapeSource, Actor *hub, Actor *spare, Actor *ring0, Actor *ring1, Actor *ring2, Actor *ring3,
                 Actor *ring4, Actor *ring5, Actor *spark0, Actor *spark1, Actor *spark2, Actor *spark3, Actor *spark4, Actor *spark5,
                 Actor *top) {
    ActorCode22ExtraData *extra;
    s32 i;

    InitCtxSubtypeAndAllocExtraData(actor, 0x22);
    extra = (ActorCode22ExtraData *) actor->extraData;
    extra->center = actor;
    extra->hub = hub;
    extra->spare = spare;
    if (spare != NULL) {
        ClearActorExtraDataFlag0x2At0x22(spare);
    }
    extra->ring[0] = ring0;
    extra->ring[1] = ring1;
    extra->ring[2] = ring2;
    extra->ring[3] = ring3;
    extra->ring[4] = ring4;
    extra->ring[5] = ring5;
    extra->top = top;
    InitCtxSubtypeAndAllocExtraData(extra->hub, 0x24);
    ((ActorCode24ExtraData *) extra->hub->extraData)->part = -1;
    ((ActorCode24ExtraData *) extra->hub->extraData)->ring = extra;
    ((ActorCode24ExtraData *) extra->hub->extraData)->center = actor;
    extra->hub->flags &= ~0x100;
    for (i = 0; i < 6; i++) {
        ActorCode24ExtraData *part;

        extra->ring[i]->flags &= ~0x100;
        InitCtxSubtypeAndAllocExtraData(extra->ring[i], 0x24);
        part = (ActorCode24ExtraData *) extra->ring[i]->extraData;
        part->part = i;
        part->ring = extra;
        part->center = actor;
    }
    InitCtxSubtypeAndAllocExtraData(extra->top, 0x24);
    ((ActorCode24ExtraData *) extra->top->extraData)->part = -2;
    ((ActorCode24ExtraData *) extra->top->extraData)->ring = extra;
    ((ActorCode24ExtraData *) extra->top->extraData)->center = actor;
    extra->top->pos.x = extra->center->pos.x;
    extra->top->pos.y = lbl_8029DDFC + extra->center->pos.y;
    extra->top->pos.z = extra->center->pos.z;
    extra->top->flags |= 0x140;
    extra->spark[0] = spark0;
    extra->spark[1] = spark1;
    extra->spark[2] = spark2;
    extra->spark[3] = spark3;
    extra->spark[4] = spark4;
    extra->spark[5] = spark5;
    for (i = 0; i < 6; i++) {
        Actor *spark = extra->spark[i];

        if (spark != NULL) {
            InitCtxSubtypeAndAllocExtraData(spark, 0x1F);
            InitActorExtraDataForCode1F(spark);
            spark->subtype = 0x25;
            spark->unk1B_lo = 0xA;
            spark->flags &= ~4;
            ((ActorCode1FExtraData *) spark->extraData)->mode |= 0xD;
        }
    }
    extra->unkDA = 1;
    if (shapeSource != NULL) {
        extra->shadow = AllocActorWithBytes(actor, 0x11, 2);
        fn_80032C34(extra->shadow);
        AppendTextureKeyframe(extra->shadow, actor->param2, lbl_8029DE18, 1);
        AppendTextureKeyframe(extra->shadow, shapeSource->param2, lbl_8029DE58, 0);
        *(u16 *) ((u8 *) extra->shadow->extraData + 0x2E) = 1;
    }
    extra->emitter = SpawnSfxEmitterActor(0x112, extra->center, lbl_8029DE30);
    TurnOrbitRing(extra, lbl_8029DE5C);
}

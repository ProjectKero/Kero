#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode1CExtraData.h"
#include "game/ActorType8ExtraData.h"
#include "game/AllocActor.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/DolphinRuntimeState.h"
#include "game/InitActorCode1C.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/SharedConstants.h"
#include "game/SpawnSfxEmitterActor.h"

extern const f32 lbl_8029DA84;
extern const f32 lbl_8029DAEC;
extern const f32 lbl_8029DAF0;
extern const f32 lbl_8029DAF4;
extern const f32 lbl_8029DAF8;
extern const f32 lbl_8029DAFC;
extern const f32 lbl_8029DB00;
extern const f32 lbl_8029DB04;
extern const f32 lbl_8029DB08;
extern const f32 lbl_8029DB0C;

void TickActorCode1CFunnelA(void *unused, ActorCode1CPart *part);
void TickActorCode1CFunnelB(void *unused, ActorCode1CPart *part);
void TickActorCode1CFace(void *unused, ActorCode1CPart *part);

/* Gives `part` a copy of `owner` and a child to show `shape` with, driven
 * by `tick`. */
static inline void StartActorCode1CPart(Actor *owner, ActorCode1CBody *body, ActorCode1CPart *part, u16 shape,
                                        void (*tick)(void *, ActorCode1CPart *)) {
    Actor *copy = AllocActor(3, (u32) owner, -1);
    ActorType8Kind12Data *childExtra;

    copy->param2 = owner->param2;
    copy->vecA = owner->vecA;
    copy->vecB = owner->vecB;
    copy->pos = owner->pos;
    copy->rot[0] = owner->rot[0];
    copy->rot[1] = owner->rot[1];
    copy->rot[2] = owner->rot[2];
    copy->scale = owner->scale;
    copy->flags &= 0x9FFFFFFF;
    copy->flags |= 0x40;
    part->copy = copy;
    part->copy->flags |= 0x18100000;
    part->child = AllocChildActorWithShapeRecordBuffer((s32) part->copy);
    part->child->flags |= 0x100000;
    childExtra = (ActorType8Kind12Data *) part->child->extraData;
    part->copy->param2 = shape;
    part->body = body;
    part->shape = shape;
    part->step = 0;
    childExtra->callback = (void (*)(void *, void *, s32, void *)) tick;
    childExtra->callbackArg = part;
    tick((u8 *) childExtra + 0x10, part);
}

/**
 * @note Address: 0x80059090
 * @note Size: 0x614
 *
 * Makes `owner` a code 0x1C actor: the Blizzard Monster of the ice stage
 * (the only stage using it is ice2): a tornado with one big eye and a
 * jagged mouth. Three animated pieces, each a copy of the owner with a
 * child that shows one shape index at a time: the face (slots 50-59, ten
 * poses, each the head, the eye with its black pupil and the mouth) and two
 * layers of swirling funnel (slots 60-63 and 64-67, four sizes each, in
 * rest, squashed and stretched forms; 68 is a small glint). The 19
 * g_actorTable slots in `slots` become the shape indices the pieces choose
 * from, `param` is kept and a sound emitter is started.
 */
Actor *InitActorCode1C(Actor *owner, ActorCode1CSlots *slots, s32 param) {
    u8 *extra;
    ActorCode1CBody *body;
    Actor *shapeActor;
    s32 i;

    InitCtxSubtypeAndAllocExtraData(owner, 0x1C);
    extra = (u8 *) owner->extraData;
    body = (ActorCode1CBody *) (extra + 0x1C);
    body->paused = 0;
    body->unk02 = 0;
    body->mode = 0;
    body->pose = 0;
    body->prevPose = 0;
    body->launchCount = 0;
    for (i = 0; i < 19; i++) {
        shapeActor = g_actorTable[slots->shapes[i] - 1];
        body->shapes[i] = shapeActor->param2;
    }
    StartActorCode1CPart(owner, body, &body->funnelA, body->shapes[14], TickActorCode1CFunnelA);
    body->funnelA.copy->vecA = shapeActor->vecA;
    body->funnelA.copy->vecB = shapeActor->vecB;
    StartActorCode1CPart(owner, body, &body->funnelB, body->shapes[10], TickActorCode1CFunnelB);
    body->funnelB.copy->vecA = shapeActor->vecA;
    body->funnelB.copy->vecB = shapeActor->vecB;
    StartActorCode1CPart(owner, body, &body->face, body->shapes[0], TickActorCode1CFace);
    body->face.copy->vecA = shapeActor->vecA;
    body->face.copy->vecB = shapeActor->vecB;
    body->state = 0;
    body->param = param;
    body->sfx = SpawnSfxEmitterActor(0xE6, owner, lbl_8029DA84);
    owner->flags |= 0x100000;
    return owner;
}

/* The end of every piece's tick: the child's two history entries, the
 * outgoing shape held for `hold` seconds and the new one, then the shape
 * becomes the current one. */
static inline void ShowActorCode1CShape(ActorCode1CPart *part, u16 oldShape, u16 shape, f32 hold) {
    Actor *child = part->child;

    fn_8002F588(child);
    AppendActorHistoryEntry(child, oldShape, 0, hold);
    AppendActorHistoryEntry(child, shape, 0, kWobbleResetZero);
    SetActorExtraDataShortField0x28(child, 1);
    part->shape = shape;
}

/**
 * @note Address: 0x800596A4
 * @note Size: 0x348
 *
 * The tick of the first funnel layer, which cycles through its four sizes
 * (shapes[10..13]). Which it shows next depends on the body's mode and the
 * step it has reached, and it records which size that is (body->pose, with
 * the one before in body->prevPose).
 */
void TickActorCode1CFunnelA(void *unused, ActorCode1CPart *part) {
    f32 hold = lbl_8029DAEC;
    ActorCode1CBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;
    u16 next;

    switch (body->mode) {
    case 0:
        switch (part->step) {
        case 0:
            shape = body->shapes[13];
            hold = lbl_8029DAF0;
            body->prevPose = body->pose;
            body->pose = 3;
            break;
        case 1:
            shape = body->shapes[10];
            hold = lbl_8029DAF0;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 2) {
            part->step = 0;
        }
        break;
    case 1:
        switch (part->step) {
        case 0:
            shape = body->shapes[13];
            hold = lbl_8029DAF0;
            body->prevPose = body->pose;
            body->pose = 3;
            break;
        case 1:
            shape = body->shapes[10];
            hold = lbl_8029DAF0;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 2:
            shape = body->shapes[10];
            hold = lbl_8029DAF4;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 3:
            shape = body->shapes[11];
            hold = lbl_8029DAF8;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 4:
            shape = body->shapes[11];
            hold = lbl_8029DAF8;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 5:
            shape = body->shapes[12];
            hold = lbl_8029DAFC;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        case 6:
            shape = body->shapes[12];
            hold = lbl_8029DB00;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        }
        if (part->step < 7) {
            part->step++;
        }
        break;
    case 2:
        switch (part->step) {
        case 0:
            shape = body->shapes[12];
            hold = lbl_8029DAF0;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        }
        break;
    case 3:
        switch (part->step) {
        case 0:
            shape = body->shapes[12];
            hold = lbl_8029DAF0;
            body->prevPose = body->pose;
            body->pose = 2;
            break;
        case 1:
            shape = body->shapes[10];
            hold = lbl_8029DAF8;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 2:
            shape = body->shapes[11];
            hold = lbl_8029DB04;
            body->prevPose = body->pose;
            body->pose = 1;
            break;
        case 3:
            shape = body->shapes[10];
            hold = lbl_8029DB04;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        case 4:
            shape = body->shapes[10];
            hold = lbl_8029DB08;
            body->prevPose = body->pose;
            body->pose = 0;
            break;
        default:
            body->mode = 0;
            part->step = 0;
            break;
        }
        if (part->step < 5) {
            part->step++;
        }
        break;
    }
    ShowActorCode1CShape(part, oldShape, shape, hold);
}

/**
 * @note Address: 0x800599EC
 * @note Size: 0x258
 *
 * The tick of the second funnel layer: the first one's sizes and timing,
 * without the size bookkeeping.
 */
void TickActorCode1CFunnelB(void *unused, ActorCode1CPart *part) {
    f32 hold = lbl_8029DAEC;
    ActorCode1CBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;
    u16 next;

    switch (body->mode) {
    case 0:
        switch (part->step) {
        case 0:
            hold = lbl_8029DAF0;
            shape = body->shapes[13];
            break;
        case 1:
            hold = lbl_8029DAF0;
            shape = body->shapes[10];
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 2) {
            part->step = 0;
        }
        break;
    case 1:
        switch (part->step) {
        case 0:
            hold = lbl_8029DAF0;
            shape = body->shapes[13];
            break;
        case 1:
            hold = lbl_8029DAF0;
            shape = body->shapes[10];
            break;
        case 2:
            hold = lbl_8029DAF4;
            shape = body->shapes[10];
            break;
        case 3:
            hold = lbl_8029DAF8;
            shape = body->shapes[11];
            break;
        case 4:
            hold = lbl_8029DAF8;
            shape = body->shapes[11];
            break;
        case 5:
            hold = lbl_8029DAFC;
            shape = body->shapes[12];
            break;
        case 6:
            hold = lbl_8029DB00;
            shape = body->shapes[12];
            break;
        }
        if (part->step < 7) {
            part->step++;
        }
        break;
    case 2:
        switch (part->step) {
        case 0:
            hold = lbl_8029DAF0;
            shape = body->shapes[12];
            break;
        }
        break;
    case 3:
        switch (part->step) {
        case 0:
            hold = lbl_8029DAF0;
            shape = body->shapes[12];
            break;
        case 1:
            hold = lbl_8029DAF8;
            shape = body->shapes[10];
            break;
        case 2:
            hold = lbl_8029DB04;
            shape = body->shapes[11];
            break;
        case 3:
            hold = lbl_8029DB04;
            shape = body->shapes[10];
            break;
        case 4:
            hold = lbl_8029DB08;
            shape = body->shapes[10];
            break;
        default:
            body->mode = 0;
            part->step = 0;
            break;
        }
        if (part->step < 5) {
            part->step++;
        }
        break;
    }
    ShowActorCode1CShape(part, oldShape, shape, hold);
}

/**
 * @note Address: 0x80059C44
 * @note Size: 0x310
 *
 * The tick of the face: steps through its ten poses (shapes[0..9]) for the
 * body's current mode.
 */
void TickActorCode1CFace(void *unused, ActorCode1CPart *part) {
    f32 hold = lbl_8029DAEC;
    ActorCode1CBody *body = part->body;
    u16 oldShape = part->shape;
    u16 shape = oldShape;
    u16 next;

    switch (body->mode) {
    case 0:
        switch (part->step) {
        case 0:
            hold = lbl_8029DAF8;
            shape = body->shapes[1];
            break;
        case 1:
            hold = lbl_8029DAF8;
            shape = body->shapes[2];
            break;
        case 2:
            hold = lbl_8029DAF8;
            shape = body->shapes[3];
            break;
        case 3:
            hold = lbl_8029DAF8;
            shape = body->shapes[0];
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 4) {
            part->step = 0;
        }
        break;
    case 1:
        switch (part->step) {
        case 0:
            hold = lbl_8029DAF8;
            shape = body->shapes[1];
            break;
        case 1:
            hold = lbl_8029DAF8;
            shape = body->shapes[2];
            break;
        case 2:
            hold = lbl_8029DAF8;
            shape = body->shapes[3];
            break;
        case 3:
            hold = lbl_8029DAF8;
            shape = body->shapes[0];
            break;
        case 4:
            hold = lbl_8029DAF4;
            shape = body->shapes[4];
            break;
        case 5:
            hold = lbl_8029DAF8;
            shape = body->shapes[5];
            break;
        case 6:
            hold = lbl_8029DAF8;
            shape = body->shapes[6];
            break;
        case 7:
            hold = lbl_8029DAFC;
            shape = body->shapes[7];
            break;
        case 8:
            hold = lbl_8029DB00;
            shape = body->shapes[8];
            break;
        }
        if (part->step < 9) {
            part->step++;
        }
        break;
    case 2:
        switch (part->step) {
        case 0:
            hold = lbl_8029DB0C;
            shape = body->shapes[7];
            break;
        case 1:
            hold = lbl_8029DB0C;
            shape = body->shapes[9];
            break;
        case 2:
            hold = lbl_8029DB0C;
            shape = body->shapes[7];
            break;
        case 3:
            hold = lbl_8029DB0C;
            shape = body->shapes[8];
            break;
        }
        next = part->step + 1;
        part->step = next;
        if (next == 4) {
            part->step = 0;
        }
        break;
    case 3:
        switch (part->step) {
        case 0:
            hold = lbl_8029DB0C;
            shape = body->shapes[7];
            break;
        case 1:
            hold = lbl_8029DB0C;
            shape = body->shapes[9];
            break;
        case 2:
            hold = lbl_8029DB0C;
            shape = body->shapes[7];
            break;
        case 3:
            hold = lbl_8029DB0C;
            shape = body->shapes[8];
            break;
        case 4:
            hold = lbl_8029DB0C;
            shape = body->shapes[7];
            break;
        case 5:
            hold = lbl_8029DB0C;
            shape = body->shapes[6];
            break;
        case 6:
            hold = lbl_8029DB0C;
            shape = body->shapes[4];
            break;
        case 7:
            hold = lbl_8029DB0C;
            shape = body->shapes[0];
            break;
        default:
            body->mode = 0;
            part->step = 0;
            break;
        }
        if (part->step < 8) {
            part->step++;
        }
        break;
    }
    ShowActorCode1CShape(part, oldShape, shape, hold);
}

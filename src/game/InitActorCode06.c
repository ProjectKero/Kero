#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode6ExtraData.h"
#include "game/AllocActor.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/RenderSlotFlags.h"
#include "game/InitActorCode06.h"

extern const f32 lbl_8029D088;
extern const f32 lbl_8029D0B0;
extern const f32 lbl_8029D110;
extern const f32 lbl_8029D140;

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
    child = AllocChildActorWithShapeRecordBuffer((s32) copy);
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
    body->unk44 = lbl_8029D088;
    body->unk03 = 0;
    body->unk0C = lbl_8029D110;
    body->unk10 = lbl_8029D0B0;
    body->unk18 = lbl_8029D088;
    body->unk14 = lbl_8029D088;
    body->unk1C = lbl_8029D088;
    body->unk5C = lbl_8029D140;
    return owner;
}

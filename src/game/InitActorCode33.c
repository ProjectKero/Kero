#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorType51ExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/TransformPoint.h"
#include "game/PreDrawActorCode33.h"
#include "game/InitActorCode33.h"


/**
 * @note Address: 0x80077F6C
 * @note Size: 0x1A8
 * @note Match: 100% (fuzzy)
 *
 * Sets up `actor` as a type 0x33 actor drawn by PreDrawActorCode33 (its callback):
 * allocates its extra data if it has none, flags it (0x10040000 set,
 * 0x20000040 cleared, low six bits of byte 0x1B set to 0xF), puts it at `pos`
 * (turned by `parent`'s matrix when there is one), keeps that as its home
 * and copies `tmpl` into its extra data. Then starts its fade values and
 * looks up the texture of its shape. Returns `actor`.
 */
Actor *InitActorCode33(Actor *parent, Actor *actor, Actor51Template *tmpl, Vec *pos) {
    ActorType51ExtraData *extra;
    AlignedMtx44 mtx;

    if (actor->extraData == NULL) {
        InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_33);
    }
    extra = (ActorType51ExtraData *) actor->extraData;
    extra->owner = actor;
    actor->flags |= 0x10040000;
    actor->flags &= 0xDFFFFFBF;
    actor->unk1B_lo = 0xF;
    actor->callback = PreDrawActorCode33;
    if (parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, parent);
        TransformPoint(&actor->pos, pos, mtx.m);
    } else {
        actor->pos = *pos;
    }
    extra->home = actor->pos;
    extra->v[0] = tmpl->v[0];
    extra->v[1] = tmpl->v[1];
    extra->v[2] = tmpl->v[2];
    extra->v[3] = tmpl->v[3];
    extra->v[4] = tmpl->v[4];
    extra->v[5] = tmpl->v[5];
    extra->unk4C = tmpl->unk1C;
    extra->words[1] = tmpl->words[0];
    extra->words[2] = tmpl->words[1];
    extra->words[3] = tmpl->words[2];
    extra->words[0] = tmpl->words[3];
    extra->unk1C = lbl_8029E290;
    extra->unk24 = 0;
    extra->texture = g_scene->shapeTable->entries[actor->param2].shape->firstPrimitive.textureId;
    GetTextureCacheSlot(g_renderState.texBindingCache, extra->texture);
    extra->linked = NULL;
    extra->unkCC = lbl_8029E290;
    return actor;
}

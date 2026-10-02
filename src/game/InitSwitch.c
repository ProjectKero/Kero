#include <dolphin/types.h>
#include "game/ActorCode.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorSwitchExtraData.h"
#include "game/ActorType61ExtraData.h"
#include "game/DrawItemListSetup.h"
#include "game/GetTextureCacheSlot.h"
#include "game/PsVec.h"
#include "game/RefreshDrawItemListField0x18.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotFlags.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/InitSwitch.h"

extern const f32 lbl_8029E30C;
extern const f32 lbl_8029E348;
extern const f32 lbl_8029E34C;

/**
 * @note Address: 0x800798E0
 * @note Size: 0x1C4
 * @note Match: 100% (fuzzy)
 *
 * Builds a switch out of actors: `partA` gets extra data code 0x28 (the
 * switch itself), `partB` code 0x2C pointing back at it, and the switch
 * remembers `button`, both parts and the optional `partC`. Flags the parts
 * 0x20, snaps the button to the ground, works out the point the switch is
 * aimed at from the button (its position plus a vector scaled by
 * lbl_8029E30C) and keeps three positions, starts a sound emitter on `partB`
 * and puts the switch in state 0xB. `partC`, if any, becomes a drawn part
 * (extra data code 0x3D) that shares one texture binding word three times.
 * Returns `partA`.
 */
Actor *InitSwitch(Actor *button, Actor *partA, Actor *partB, Actor *partC) {
    ActorSwitchExtraData *extra;
    ActorType61ExtraData *partExtra;
    Actor *third;

    InitCtxSubtypeAndAllocExtraData(partA, ACTOR_CODE_28);
    extra = (ActorSwitchExtraData *) partA->extraData;
    InitCtxSubtypeAndAllocExtraData(partB, ACTOR_CODE_2C);
    ((ActorSwitchExtraData *) partB->extraData)->presser = partA;
    extra->button = button;
    extra->partA = partA;
    extra->partB = partB;
    extra->partC = partC;
    extra->partA->flags |= 0x20;
    extra->partB->flags |= 0x20;
    SnapActorToGroundHeight(extra->button);
    ScaleAddVec(&extra->goal, (Vec *) ((u8 *) button + 0x5C), lbl_8029E30C, &button->pos);
    extra->unk48 = extra->goal.x;
    extra->unk4C = extra->partA->pos.y;
    extra->unk50 = extra->goal.z;
    extra->state = 0xB;
    extra->nodeA = SpawnSfxEmitterActor(0xD6, partB, lbl_8029E348);
    extra->unk22 = -1;
    extra->unk60 = lbl_8029E34C;
    third = extra->partC;
    if (third != NULL) {
        third->flags |= 0x10000000 | 0x40;
        third->flags &= 0xDFFFFFFF;
        third->pos.x = extra->unk48;
        third->pos.y = extra->unk4C;
        third->pos.z = extra->unk50;
        third->callback = RefreshDrawItemListField0x18;
        third->unk1B_lo = 0xE;
        InitCtxSubtypeAndAllocExtraData(third, ACTOR_CODE_3D);
        partExtra = (ActorType61ExtraData *) third->extraData;
        partExtra->owner = extra;
        partExtra->texture[0] = partExtra->texture[1] = partExtra->texture[2] =
            GetTextureCacheSlot(g_renderState.texBindingCache, g_scene->shapeTable->entries[third->param2].shape->firstPrimitive.textureId)->unk18;
        partExtra->unk24 = 3;
    }
    return partA;
}

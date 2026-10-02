#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/PsVec.h"
#include "game/StepFlickerTexture.h"
#include "game/fn_8005A3CC.h"
#include "game/SpawnScaledActorCopy.h"

extern const f32 lbl_8029D35C;

/**
 * @note Address: 0x80043000
 * @note Size: 0x1C0
 * @note Match: 100% (fuzzy)
 *
 * Makes a type 3 actor that copies `source`'s vectors, scaled by
 * lbl_8029D35C, flagged (0x10100000, plus bit 0x08000000 of `b`'s flags) and
 * with `b`'s param2. Gives it an effect (fn_8005A3CC with StepFlickerTexture as the
 * callback) and fills that effect's eight texture ids from the render slots
 * `slotIds` lists. Returns the actor.
 */
Actor *SpawnScaledActorCopy(Actor *source, Actor *b, s32 *slotIds) {
    Actor *copy = AllocActor(3, (u32) source, -1);
    Actor *effect;
    s16 *ids;
    s32 i;

    copy->vecA = source->vecA;
    copy->vecB = source->vecB;
    copy->pos = source->pos;
    copy->rot[0] = source->rot[0];
    copy->rot[1] = source->rot[1];
    copy->rot[2] = source->rot[2];
    copy->scale = source->scale;
    ScaleVec(&copy->scale, &copy->scale, lbl_8029D35C);
    copy->unk1B_lo = 7;
    copy->flags &= 0x9FFFFFBF;
    copy->flags |= (b->flags & 0x08000000) | 0x10100000;
    copy->param2 = b->param2;
    effect = fn_8005A3CC(copy, StepFlickerTexture);
    ids = (s16 *) ((u8 *) effect->extraData + 0x3C);
    *(f32 *) ((u8 *) ids + 0x18) = lbl_8029D33C;
    for (i = 0; i < 8; i++) {
        ids[i] = GetSceneTextureId((g_actorTable[slotIds[i] - 1])->param2);
    }
    return copy;
}

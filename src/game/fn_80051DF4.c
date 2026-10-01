#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorType18ExtraData.h"
#include "game/CheckRenderSlotState.h"
#include "game/LevelTransitionParams.h"
#include "game/RenderSlotFlags.h"
#include "game/fn_800B0A2C.h"
#include "game/fn_80051DF4.h"

extern const f32 kFadeZero; /* 0.0f */
extern const f32 lbl_8029D930;
extern const f32 lbl_8029D958;
extern const f32 lbl_8029D95C;

/**
 * @note Address: 0x80051DF4
 * @note Size: 0x148
 * @note Match: 87.05% (fuzzy)
 *
 * Sets up a type 0x12 actor: allocates its extra data, clears its counters,
 * stores the two ints and two floats it is given and starts its fade
 * values. Its group (extraData+0x1F) follows the current course: 1 for
 * courses 12-15, 2 for 20-23, 3 for 24-27 and 0 otherwise. Returns the actor.
 *
 * NonMatching: only the branch layout of the course test differs (retail puts
 * the group 1-3 stores before the shared 0 store).
 */
Actor *fn_80051DF4(Actor *actor, s32 a, s32 b, f32 c, f32 d) {
    ActorType18ExtraData *extra;
    s32 course;

    InitCtxSubtypeAndAllocExtraData(actor, 0x12);
    extra = (ActorType18ExtraData *) actor->extraData;
    extra->unk1C = 0;
    fn_800B0A2C((void **) actor, 4);
    CheckRenderSlotState((void **) actor);
    extra->unk24 = 0;
    extra->unk28 = 0;
    extra->unk34 = a;
    extra->unk38 = b;
    extra->unk3C = c;
    extra->unk40 = d;
    extra->unk5C = lbl_8029D958;
    extra->unk60 = lbl_8029D95C;
    extra->unk68 = lbl_8029D930;
    extra->unk6C = kFadeZero;
    extra->unk70 = kFadeZero;
    extra->unk74 = kFadeZero;
    course = g_levelTransitionParams.courseIndex;
    if (course < 20) {
        if (course < 16 && course >= 12) {
            extra->courseGroup = 1;
        } else {
            extra->courseGroup = 0;
        }
    } else if (course < 28) {
        if (course < 24) {
            extra->courseGroup = 2;
        } else {
            extra->courseGroup = 3;
        }
    } else {
        extra->courseGroup = 0;
    }
    return actor;
}

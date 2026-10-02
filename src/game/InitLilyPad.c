#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/LilyPadState.h"
#include "game/FlagParentGroup.h"
#include "game/LevelTransitionParams.h"
#include "game/RenderSlotFlags.h"
#include "game/FlagAncestorGroups.h"
#include "game/InitLilyPad.h"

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
Actor *InitLilyPad(Actor *actor, Actor *a, s32 b, f32 c, f32 d) {
    LilyPadExtraData *extra;
    s32 course;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_LILY_PAD);
    extra = actor->extraData;
    extra->state.mode = 0;
    FlagAncestorGroups(actor, 4);
    FlagParentGroup(actor);
    extra->state.unk08 = 0;
    extra->state.follower = NULL;
    extra->state.pad = a;
    extra->state.eventIndex = b;
    extra->state.targetX = c;
    extra->state.targetZ = d;
    extra->state.launchSpeed = lbl_8029D958;
    extra->state.launchAngle = lbl_8029D95C;
    extra->state.orbitRadius = lbl_8029D930;
    extra->state.aimSpread = kFadeZero;
    extra->state.speedSpread = kFadeZero;
    extra->state.angleSpread = kFadeZero;
    course = g_levelTransitionParams.courseIndex;
    if (course < 20) {
        if (course < 16 && course >= 12) {
            extra->state.courseGroup = 1;
        } else {
            extra->state.courseGroup = 0;
        }
    } else if (course < 28) {
        if (course < 24) {
            extra->state.courseGroup = 2;
        } else {
            extra->state.courseGroup = 3;
        }
    } else {
        extra->state.courseGroup = 0;
    }
    return actor;
}

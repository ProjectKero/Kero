#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/FadeOrbitExtraData.h"
#include "game/FlagParentGroup.h"
#include "game/LevelTransitionParams.h"
#include "game/RenderSlotFlags.h"
#include "game/FlagAncestorGroups.h"
#include "game/fn_80051DF4.h"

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
Actor *fn_80051DF4(Actor *actor, Actor *a, s32 b, f32 c, f32 d) {
    ActorCode12ExtraData *extra;
    s32 course;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_12);
    extra = actor->extraData;
    extra->fade.mode = 0;
    FlagAncestorGroups(actor, 4);
    FlagParentGroup(actor);
    extra->fade.unk08 = 0;
    extra->fade.follower = NULL;
    extra->fade.pad = a;
    extra->fade.eventIndex = b;
    extra->fade.targetX = c;
    extra->fade.targetZ = d;
    extra->fade.launchSpeed = lbl_8029D958;
    extra->fade.launchAngle = lbl_8029D95C;
    extra->fade.orbitRadius = lbl_8029D930;
    extra->fade.aimSpread = kFadeZero;
    extra->fade.speedSpread = kFadeZero;
    extra->fade.angleSpread = kFadeZero;
    course = g_levelTransitionParams.courseIndex;
    if (course < 20) {
        if (course < 16 && course >= 12) {
            extra->fade.courseGroup = 1;
        } else {
            extra->fade.courseGroup = 0;
        }
    } else if (course < 28) {
        if (course < 24) {
            extra->fade.courseGroup = 2;
        } else {
            extra->fade.courseGroup = 3;
        }
    } else {
        extra->fade.courseGroup = 0;
    }
    return actor;
}

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/SharedConstants.h"
#include "game/fabsf.h"
#include "game/SettleYOnGround.h"
#include "game/UpdateFollowerRenderSlot.h"

extern const f32 lbl_8029CA80; /* 1e-7: smallest root motion worth applying */

/**
 * @note Address: 0x800104E8
 * @note Size: 0x1A8
 *
 * Steps an actor that mirrors another one (`actor->next`, its leader):
 * with no leader the actor is hidden (flags |= 0x20000040). Otherwise it
 * takes the leader's position and rotation basis, switches to the
 * leader's animation and pose when they differ, copies the leader's
 * animation flags (0x3D000000), advances its own animation timer by `dt`
 * and, if that moved its root vertically, applies the root motion.
 */
void UpdateFollowerRenderSlot(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    Actor *leader = actor->parent;
    RenderSlotExtraData *leaderExtra;
    Vec target;

    if (leader == NULL) {
        actor->flags |= 0x20000000 | 0x40;
        return;
    }
    leaderExtra = (RenderSlotExtraData *) leader->extraData;

    actor->pos = leader->pos;
    actor->rot[0] = leader->rot[0];
    actor->rot[1] = leader->rot[1];
    actor->rot[2] = leader->rot[2];

    if (extra->pose != leaderExtra->pose || extra->animIndex != leaderExtra->animIndex) {
        extra->pose = leaderExtra->pose;
        SwitchAnimChannel(actor, leaderExtra->animIndex);
        extra->pendingAnim = leaderExtra->pendingAnim;
    }
    extra->flags &= ~0x3D000000;
    extra->flags |= leaderExtra->flags & 0x3D000000;
    AdvanceAnimTimerAndEvaluate(actor, dt);

    if (fabsf(extra->rootDelta.y) > lbl_8029CA80) {
        AddVec(&target, &actor->pos, &extra->rootDelta);
        SettleYOnGround(actor, &target);
        actor->pos = target;
    }
}

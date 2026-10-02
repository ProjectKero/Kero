#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorSwitchExtraData.h"
#include "game/CarryExtraData.h"
#include "game/PlayUISound.h"
#include "game/PoolNodeList.h"
#include "game/Scene.h"
#include "game/RewindActorSnapshot.h"
#include "game/FireActorMovementEvent.h"
#include "game/StartActorEvent.h"
#include "game/HitSwitch.h"

/**
 * @note Address: 0x80078C4C
 * @note Size: 0x1C4
 * @note Match: 98.72% (fuzzy)
 *
 * Hit handler for a switch (subtypes 0x28 and 0x2C; for 0x2C the switch is
 * the actor it points to). The first touch by `mover` marks it touched, starts
 * mover's animation 10 and runs its trigger event 5. Once touched, a mover
 * that allows it presses it (only while idle and not yet pressed): the
 * switch's button goes to state 4, the two parts get flag 0x40 (and lose 0x4),
 * the mover to animation 8, the switch's event 6 runs, its two pool nodes are
 * released and a sound plays. Returns whether it was pressed. For any other
 * subtype the switch is read from an unset local, as in retail.
 *
 * NonMatching: scheduling only - retail loads the button and computes the
 * flags before storing the state.
 */
BOOL HitSwitch(Actor *target, Actor *mover, Vec *moverPos) {
    Actor *owner;
    ActorSwitchExtraData *extra;
    s32 flags;

    if (target->subtype == 0x28) {
        owner = target;
    } else if (target->subtype == 0x2C) {
        owner = ((ActorSwitchExtraData *) target->extraData)->presser;
    }
    extra = (ActorSwitchExtraData *) owner->extraData;
    flags = extra->flags;
    if (flags & 4) {
        if (((CarriedExtraData *) mover->extraData)->flags & 0x80) {
            return FALSE;
        }
    } else {
        RewindActorSnapshot(mover, 10);
        extra->flags |= 4;
        if (owner->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, owner->unk18, owner, 5);
        }
        return FALSE;
    }
    if (extra->state == 0 && !(flags & 1)) {
        Actor *button = extra->button;
        Actor *part;

        extra->flags = flags | 1;
        *(s32 *) ((u8 *) button->extraData + 0xC0) = 4;
        extra->state = 7;
        extra->partA->flags &= ~4;
        extra->partB->flags &= ~4;
        extra->partA->flags |= 0x40;
        extra->partB->flags |= 0x40;
        FireActorMovementEvent(mover, 8);
        extra->presser = mover;
        part = extra->partA;
        if (part->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, part->unk18, part, 6);
        }
        if (extra->nodeA != NULL) {
            ReleasePoolNode(g_scene->actorPool, extra->nodeA);
            extra->nodeA = NULL;
        }
        PlayUISound(0x15E);
        if (extra->nodeB != NULL) {
            ReleasePoolNode(g_scene->actorPool, extra->nodeB);
            extra->nodeB = NULL;
        }
        return TRUE;
    }
    return FALSE;
}

#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/ActorTimedSequenceExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/CollisionNode.h"
#include "game/PsVec.h"
#include "game/TransformPoint.h"
#include "game/fn_8008C6C8.h"


/**
 * @note Address: 0x8008C6C8
 * @note Size: 0x1C8
 * @note Match: 97.23% (fuzzy)
 *
 * Tick of the timed sequence fn_8008C890 starts: counts its timer up and
 * moves on to the next entry each time the timer passes that entry's end time
 * (the time byte scaled); once the last entry is over it flags the actor
 * (0x20000040). Otherwise blends the entry's color with the next one by how
 * far the timer is between their times, and keeps the actor on its parent
 * (position and basis rows) as fn_8008C890 does.
 *
 * NonMatching: register numbering and where the index is re-read, plus the
 * int-to-float bias constants (retail's shared lbl_8029E7A8/lbl_8029E7B0 vs
 * this compile's own copies).
 */
void fn_8008C6C8(ActorTick *tick, Actor *actor) {
    ActorTimedSequenceExtraData *extra = (ActorTimedSequenceExtraData *) actor->extraData;
    AlignedMtx44 mtx;
    s32 i;

    extra->timer = extra->timer + tick->dt;
    while (extra->timer >= lbl_8029E7A0 * (f32) extra->times[extra->index + 1]) {
        extra->index++;
        if (extra->index >= extra->count) {
            actor->flags |= 0x20000000 | 0x40;
            return;
        }
    }
    i = extra->index;
    LerpColor(&extra->color, &extra->colors[i], &extra->colors[i + 1],
              (extra->timer - lbl_8029E7A0 * (f32) extra->times[i]) / (lbl_8029E7A0 * (f32) (extra->times[i + 1] - extra->times[i])));
    if (extra->parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, extra->parent);
        TransformPoint(&actor->pos, &extra->offset, mtx.m);
        actor->rot[0] = ((Actor *) extra->parent)->rot[0];
        actor->rot[1] = ((Actor *) extra->parent)->rot[1];
        actor->rot[2] = ((Actor *) extra->parent)->rot[2];
    }
}

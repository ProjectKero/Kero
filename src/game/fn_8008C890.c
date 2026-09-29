#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTimedSequenceExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/CollisionNode.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/TransformPoint.h"
#include "game/fn_8008C890.h"

extern const f32 kSpawnChildTimerZero; /* 0.0f */
extern const f32 lbl_8029E7A0;

/**
 * @note Address: 0x8008C890
 * @note Size: 0x1B8
 * @note Match: 100% (fuzzy)
 *
 * Starts the timed sequence of `actor`: clears its flags 0x20000040, ties
 * it to `parent` with `offset` relative to it (and puts it there, with
 * `parent`'s three basis rows, when there is a parent), then restarts the
 * sequence actor and queues one history entry on it per item: the item's
 * shape index shown for the time between two neighbouring time bytes,
 * scaled. Real struct names are unconfirmed.
 *
 * NonMatching: byte-identical code; the only difference is the relocation
 * of the int-to-float bias constant (retail's shared lbl_8029E7A8 vs this
 * compile's own local copy).
 */
void fn_8008C890(Actor *actor, CollisionNode *parent, Vec *offset) {
    ActorTimedSequenceExtraData *extra;
    AlignedMtx44 mtx;
    f32 scale;
    s32 i;

    actor->flags &= 0xDFFFFFBF;
    extra = (ActorTimedSequenceExtraData *) actor->extraData;
    extra->parent = parent;
    extra->index = 0;
    extra->timer = kSpawnChildTimerZero;
    extra->parent = parent;
    extra->offset = *offset;
    if (parent != NULL) {
        BuildNodeLocalToWorldMtx(mtx.m, extra->parent);
        TransformPoint(&actor->pos, &extra->offset, mtx.m);
        actor->rot[0] = ((Actor *) extra->parent)->rot[0];
        actor->rot[1] = ((Actor *) extra->parent)->rot[1];
        actor->rot[2] = ((Actor *) extra->parent)->rot[2];
    }
    fn_8002F588(extra->sequence);
    scale = lbl_8029E7A0;
    for (i = 0; i < extra->count; i++) {
        AppendActorHistoryEntry(extra->sequence, extra->items[i]->param2, 0,
                                scale * (f32) extra->times[i + 1] - scale * (f32) extra->times[i]);
    }
    SetActorExtraDataShortField0x28(extra->sequence, 1);
}

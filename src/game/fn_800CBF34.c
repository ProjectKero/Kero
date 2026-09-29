#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AddEmitterWithParams.h"
#include "game/ActorType13ExtraData.h"
#include "game/AllocActor.h"
#include "game/PsVec.h"
#include "game/fn_800CBF34.h"

extern const f32 lbl_8029F140; /* 100.0f */

/**
 * @note Address: 0x800CBF34
 * @note Size: 0xF0
 * @note Match: 100% (fuzzy)
 *
 * Spawns a type 0xD actor for `parent` that plays sound effect `fxid` from a
 * position: the parent's plus the new actor's own, or just the new actor's
 * when it has no parent. Its extra data keeps 100 times `range` as an
 * integer (+0x0), the volume (+0x60) and `tag` (+0x5E), and holds the
 * emitter and its parameter block (+0x4, +0x54) that AddEmitterWithParams
 * fills. Returns the actor, or NULL when none could be allocated. Real
 * struct names past the offsets used here are unconfirmed - kept as raw
 * offset casts.
 */
Actor *fn_800CBF34(s32 fxid, Actor *parent, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(0xD, (u32) parent, -1);
    Actor *actor;
    Actor *node;
    ActorType13ExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = (Actor *) actor->next;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * range);
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = (u8) maxVol;
    marker->tag = (s16) tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}

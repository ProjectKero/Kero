#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ActorCode3ExtraData.h"
#include "game/FlagParentGroup.h"
#include "game/MTRandom.h"
#include "game/RenderSlotFlags.h"
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/InitActorCode03.h"

extern const f32 lbl_8029D570;
extern const f32 lbl_8029D574;
extern const f32 lbl_8029D578;

/**
 * @note Address: 0x8004D9A8
 * @note Size: 0x1A0
 * @note Match: 100% (fuzzy)
 *
 * Sets up an actor with extra data code 3: flags 0x20020 set, the low six
 * bits of byte 0x1B set to 3. `kind` 3 asks for a random kind: 0 gives 2,
 * 1-2 give 1 (and count one more in lbl_8029C0B4), 3-9 give 0, and either
 * counter above 8 forces 3-9. Stores the kind, `c` and a random 0-3, resets
 * the actor's vectors, snaps it to the ground (lifting it a little if that
 * found any) and keeps its position as its home.
 *
 * NonMatching: byte-identical code; the only difference is the relocation
 * of the int-to-float bias constant (retail's shared lbl_8029D580 vs this
 * compile's own local copy).
 */
void InitActorCode03(Actor *actor, s32 kind, s32 c) {
    ActorCode3ExtraData *extra;
    s32 pick;

    actor->unk1B_lo = 3;
    actor->flags |= 0x20000 | 0x20;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_03);
    extra = (ActorCode3ExtraData *) actor->extraData;
    if (kind == 3) {
        pick = MTRandomSmall() % 10;
        if (lbl_8029C0B4 > 8) {
            pick = 3;
        }
        if (lbl_8029C0B0 > 8) {
            pick = 3;
        }
        if (pick == 0) {
            kind = 2;
        } else if (pick >= 1 && pick < 3) {
            kind = 1;
            lbl_8029C0B4 += 1;
        } else if (pick >= 3 && pick < 10) {
            kind = 0;
        }
    }
    extra->unk28 = (f32) (MTRandomSmall() & 3);
    extra->kind = kind;
    extra->unk22 = c;
    extra->unk26 = 0;
    actor->vecB.x = lbl_8029D574;
    actor->vecB.y = lbl_8029D574;
    actor->vecB.z = lbl_8029D574;
    actor->vecA.x = lbl_8029D578;
    actor->vecA.y = lbl_8029D578;
    actor->vecA.z = lbl_8029D578;
    FlagParentGroup(actor);
    if (SnapActorToGroundHeight(actor)) {
        actor->pos.y = actor->pos.y + lbl_8029D570;
    }
    extra->home.x = actor->pos.x;
    extra->home.y = actor->pos.y;
    extra->home.z = actor->pos.z;
}

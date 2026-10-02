#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/RenderSlotAnim.h"
#include "game/Vec3NormalizeH.h"
#include "game/FireActorMovementEvent.h"
#include "game/HitActorCode2F.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/StartActorEvent.h"
#include "game/PsVec.h"

extern const f32 lbl_8029E258;

/**
 * @note Address: 0x80076994
 * @note Size: 0x1B4
 *
 * Subtype 0x2F hit handler. No-op (returns 0) if g_levelData's own
 * +0x4 flags word has bits 0x820 set, or `target`'s own linked node
 * (extraData->0x1c) is already "done" (linkedExtra->0x25 != 0), or
 * `mover`'s own extraData has flag bit 0x80 set.
 *
 * Links `mover` into the linked node's own extraData (+0x1c) and
 * caches `mover`'s position into +0x34/+0x38/+0x3c, then calls
 * FireActorMovementEvent(mover, 8) and SwitchAnimChannel(mover, 0x10).
 *
 * Computes 2 normalized direction vectors from the cached mover
 * position: one to the linked node's own +0x44 "other" actor's
 * position, one to `mover`'s own extraData +0xEC/0xF0/0xF4 field
 * (each normalized in place), stores their cross product at
 * linkedExtra+0x28, then normalizes that too.
 *
 * Plays a fixed sound effect (id 0xD4, volume lbl_8029E258) at
 * `target`'s own position, and if the "other" actor's own flags word
 * has bit 0x800000 set, dispatches an event via StartActorEvent. Finally
 * marks the linked node's own extraData as "done" (+0x24 bit 1,
 * +0x25 = 1) and returns 1.
 *
 * Only confirmed caller: game/DispatchActorHit.c (subtype 0x2F dispatch).
 *
 * @note Match: 100% (TRUE)
 */
s32 HitActorCode2F(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *targetExtra = *(u8 **) ((u8 *) target + 0x74);
    void *linkedNode = *(void **) (targetExtra + 0x1c);
    u8 *linkedExtra = *(u8 **) ((u8 *) linkedNode + 0x74);

    if (g_levelData->flags & 0x820) {
        return 0;
    }

    if (linkedExtra[0x25] == 0) {
        u8 *moverExtra = *(u8 **) ((u8 *) mover + 0x74);

        if (!(*(u32 *) moverExtra & 0x80)) {
            Actor *other;
            Vec delta1;
            Vec delta2;

            *(void **) (linkedExtra + 0x1c) = mover;
            *(Vec *) (linkedExtra + 0x34) = ((Actor *) mover)->pos;

            FireActorMovementEvent((Actor *) mover, 8);
            SwitchAnimChannel((Actor *) *(void **) (linkedExtra + 0x1c), 0x10);

            other = *(Actor **) (linkedExtra + 0x44);
            SubVec(&delta1, (Vec *) (linkedExtra + 0x34), &other->pos);
            NormalizeVec3(&delta1);

            SubVec(&delta2, (Vec *) (linkedExtra + 0x34), (Vec *) (moverExtra + 0xEC));
            NormalizeVec3(&delta2);

            CrossVec(&delta1, &delta2, (Vec *) (linkedExtra + 0x28));

            NormalizeVec3(linkedExtra + 0x28);

            PlaySfxAtPositionB(0xD4, (u8 *) target + 0x38, lbl_8029E258);

            {
                Actor *other2 = *(Actor **) (linkedExtra + 0x44);
                if (other2->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, other2->unk18, (void *) other2, 0);
                }
            }

            linkedExtra[0x24] |= 1;
            linkedExtra[0x25] = 1;
            return 1;
        }
    }
    return 0;
}

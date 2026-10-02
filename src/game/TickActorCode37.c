#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode37ExtraData.h"
#include "game/ActorTick.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/LinkedActorList.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode37.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_800128F8.h"

/**
 * @note Address: 0x80087C80
 * @note Size: 0x340
 *
 * Tick callback of a code 0x37 actor, a lift holding a platform. State 1
 * lowers the platform (and the rod on it) by lbl_8029E61C units over that many
 * seconds; at the end it flips which of the two linked-actor textures is
 * current, runs event 5 or 6 by that, plays a sound chosen by the course and
 * goes to 2. State 2 raises it back the same way; at the end the rod sits
 * lbl_8029E624 above and event 7 runs (kept in `event`), state 3. State 3
 * waits for that event, then runs event 2, gives the rod its value, turns
 * the rod to face along the ground and lets go of it (fn_800128F8), state 4.
 * State 4 waits for the level player to be gone and resets to 0.
 */
void TickActorCode37(ActorTick *tick, Actor *actor) {
    ActorCode37ExtraData *extra = actor->extraData;
    s32 course;

    switch (extra->state) {
    case 0:
        break;
    case 1:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E61C) {
            g_linkedActorList.mode = g_linkedActorList.mode + 1;
            g_linkedActorList.mode = g_linkedActorList.mode & 1;
            if (actor->flags & 0x800000) {
                if (g_linkedActorList.mode != 0) {
                    StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 5);
                } else {
                    StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 6);
                }
            }
            course = g_levelData->courseIndex;
            if (course == 0x18 || (u32) (course - 0x19) <= 1 || course == 0x1B) {
                PlaySfxAtPositionB(0xE0, &actor->pos, lbl_8029E614);
            } else {
                PlaySfxAtPositionB(0x111, &actor->pos, lbl_8029E614);
            }
            extra->timer = lbl_8029E620;
            extra->state = 2;
            break;
        }
        extra->platform->pos.y = extra->baseY - lbl_8029E61C * (extra->timer / lbl_8029E61C);
        extra->rod->pos.y = extra->platform->pos.y;
        break;
    case 2:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E61C) {
            extra->platform->pos.y = extra->baseY;
            extra->rod->pos.y = lbl_8029E624 + extra->baseY;
            extra->state = 3;
            if (actor->flags & 0x800000) {
                extra->event = (ActorEventRecord *) StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 7);
            }
            break;
        }
        extra->platform->pos.y = lbl_8029E61C * (extra->timer / lbl_8029E61C) + (extra->baseY - lbl_8029E61C);
        extra->rod->pos.y = extra->platform->pos.y;
        break;
    case 3:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            Actor *rod;

            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->unk18, actor, 2);
            }
            rod = extra->rod;
            ((RenderSlotExtraData *) rod->extraData)->unk08 = extra->rodValue;
            rod->rot[1] = g_unitAxes[1];
            rod->rot[2].y = lbl_8029E620;
            NormalizeVec3(&rod->rot[2]);
            CrossVec(&rod->rot[1], &rod->rot[2], &rod->rot[0]);
            NormalizeVec3(&rod->rot[0]);
            fn_800128F8(extra->rod, extra->rod->extraData);
            extra->rod = NULL;
            extra->state = 4;
        }
        break;
    case 4:
        if (g_levelData->player == NULL) {
            extra->timer = lbl_8029E620;
            extra->state = 0;
        }
        break;
    }
}

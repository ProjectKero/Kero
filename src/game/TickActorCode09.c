#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode9ExtraData.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/FastSqrt.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/LevelPlayerProximity.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/StartWalkerLaunch.h"
#include "game/TickActorCode09.h"
#include "game/BindActorEventRecord.h"

/**
 * @note Address: 0x800432E4
 * @note Size: 0x5A0
 *
 * Tick callback of a code 9 actor, a gadget that takes the level player and
 * sends it along a track. While `busy` is set nothing runs. Phase 0 waits for
 * a standing (pose 6) player within lbl_8029D364 on the ground (kinds other
 * than 0) or, failing that, within lbl_8029D368 in 3D: either puts the player
 * in pose 7 and holds it; the near grab goes to phase 3 (the special kind 2
 * also switches the player to animation 0x16 and flags it 0x40000000; script
 * event 1), the far one to phase 1 (animation 0x10, a sound by the kind,
 * event 3). Phase 1 launches the player along the track segment its walker
 * is on, at lbl_8029D36C times the segment length (StartWalkerLaunch), and
 * lets go of it (phase 2). Phase 2 returns to 0 when no round is ending and
 * the player is gone, or repeats the near grab. 3 runs events 2 and 4 and goes
 * to 4; 4 puts the player back in pose 6 and lets go (phase 5); 5 waits for
 * the player to be gone. While `held` is set the player is kept in pose 7.
 * Returns 0.
 *
 * NonMatching: retail reloads the player's extra data after the proximity test (ours reuses the earlier load) and numbers its saved registers differently.
 */
s32 TickActorCode09(ActorTick *tick, Actor *actor) {
    ActorCode9ExtraData *extra = actor->extraData;

    if (extra->busy == 0) {
        switch (extra->phase) {
        case 0: {
            Actor *player = g_levelData->player;

            if (player != NULL && !(g_levelData->flags & 0x820)) {
                RenderSlotExtraData *playerExtra = player->extraData;

                if (playerExtra->pose == 6 && extra->order != 0) {
                    if (IsLevelPlayerFlatNear(actor, lbl_8029D364) && player != NULL) {
                        RenderSlotExtraData *grabbed = player->extraData;

                        grabbed->pose = 7;
                        extra->phase = 3;
                        extra->held = 1;
                        if (extra->order == 2) {
                            SwitchAnimChannel(player, 0x16);
                            grabbed->flags |= 0x40000000;
                        }
                        BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 1);
                    }
                } else if (IsLevelPlayerWithin(actor, lbl_8029D368)) {
                    extra->phase = 1;
                    playerExtra->pose = 7;
                    SwitchAnimChannel(player, 0x10);
                    extra->held = 1;
                    if (extra->order == 2) {
                        PlaySfxAtPositionB(0x162, &actor->pos, lbl_8029D36C);
                    } else {
                        PlaySfxAtPositionB(0x161, &actor->pos, lbl_8029D36C);
                    }
                    BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 3);
                }
            }
            break;
        }
        case 1: {
            Actor *player = g_levelData->player;
            CarriedPart *walker = ((CarriedExtraData0x110 *) player->extraData)->part;
            Vec *segment = &walker->track->nodes[walker->trackCursor];
            Vec dir;
            f32 dy = segment[1].y - segment[0].y;
            f32 dx = segment[1].x - segment[0].x;
            f32 dz = segment[1].z - segment[0].z;
            f32 length;

            dir.x = -player->rot[2].x;
            dir.y = lbl_8029D33C;
            dir.z = -player->rot[2].z;
            length = FastSqrt(dz * dz + (dx * dx + dy * dy));
            StartWalkerLaunch(player, &dir, lbl_8029D36C * length, lbl_8029D370);
            extra->phase = 2;
            extra->held = 0;
            break;
        }
        case 2: {
            Actor *player = g_levelData->player;

            if (g_levelData->flags & 0x820) {
                extra->phase = 0;
            } else if (player == NULL) {
                extra->phase = 0;
            } else if (((RenderSlotExtraData *) player->extraData)->pose == 6 && extra->order != 0) {
                if (IsLevelPlayerFlatNear(actor, lbl_8029D364) && player != NULL) {
                    RenderSlotExtraData *grabbed = player->extraData;

                    grabbed->pose = 7;
                    extra->phase = 3;
                    extra->held = 1;
                    if (extra->order == 2) {
                        SwitchAnimChannel(player, 0x16);
                        grabbed->flags |= 0x40000000;
                    }
                    BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 1);
                }
            }
            break;
        }
        case 3:
            extra->phase = 4;
            BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 2);
            BindActorEventRecord(g_scene->eventRecords, extra->eventCode, actor, (void *) 4);
            break;
        case 4:
            ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 6;
            extra->held = 0;
            extra->phase = 5;
            break;
        case 5:
            if (g_levelData->player == NULL) {
                extra->phase = 0;
            }
            break;
        }
    }
    if (extra->held != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 7;
    }
    return 0;
}

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/BuildRotationMatrices.h"
#include "game/FlagParentGroup.h"
#include "game/CreateFadeTask.h"
#include "game/DolphinRuntimeState.h"
#include "game/FinishChampionLevelLoad.h"
#include "game/GameState.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/LevelTransitionParams.h"
#include "game/MTRandomFloat.h"
#include "game/SaveSlotState.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Scene.h"
#include "game/SetIndirectWord.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SharedConstants.h"
#include "game/InstallChannel6ScrollMtx.h"
#include "game/SpawnSparkleNode.h"
#include "game/ClearConfigStateHead.h"
#include "game/InitThrowResultScreen.h"
#include "game/ClearLevelTickBlob.h"
#include "game/StartActorEvent.h"

/**
 * @note Address: 0x8000D050
 * @note Size: 0x234
 * @note Match: 100% (fuzzy)
 *
 * The champion level state's setup once its scene has loaded (called by the
 * results banner sequencer when the load thread finishes): builds the
 * sparkle node and the fade task, takes an actor for the level's own use
 * (flags 0x20000060), and turns a random heading into the rotation it
 * stores as the wind direction (ctx+0x2E8) and, when the course has a render
 * slot 7, as that slot's orientation (the slot then runs InstallChannel6ScrollMtx). Wind
 * strength is zero for a fixed course (transition flag 1, or course kind 1)
 * and up to 2.5 otherwise. Then the thrown-result screen is set up,
 * the camera view is made to follow the level's anchor, the hazard sound is
 * bound when the course has one and the rumble channels take the save slot's
 * rumble bit.
 */
void FinishChampionLevelLoad(void *ctx_) {
    u8 *ctx = (u8 *) ctx_;
    Scene *scene = g_scene;
    Mtx44 rotation;
    Actor *slot;

    *(Actor **) (ctx + 0x2A0) = SpawnSparkleNode();
    *(void **) (ctx + 0x2A4) = CreateFadeTask();
    *(Actor **) (ctx + 0x298) = AllocActor(3, 0, -1);
    (*(Actor **) (ctx + 0x298))->flags |= 0x20000000 | 0x60;
    *(s32 *) (ctx + 0x29C) = -1;
    ctx[0xD] = 0;
    ctx[0xE] = 0;
    RotYToMtx44(rotation, lbl_8029C908 * (lbl_8029C900 * MTRandomFloat() - lbl_8029C8DC));
    *(f32 *) (ctx + 0x2E8) = rotation[2][0];
    *(f32 *) (ctx + 0x2EC) = rotation[2][1];
    *(f32 *) (ctx + 0x2F0) = rotation[2][2];
    if ((g_levelTransitionParams.flags & 1) || ctx[0x85F1] == 1) {
        *(f32 *) (ctx + 0x2F4) = lbl_8029C8D8;
    } else {
        *(f32 *) (ctx + 0x2F4) = lbl_8029C90C * MTRandomFloat();
    }

    slot = g_actorTable[7];
    if (slot != NULL) {
        slot->flags |= 0x20000000 | 0x40;
        *(f32 *) ((u8 *) slot + 0x44) = rotation[0][0];
        *(f32 *) ((u8 *) slot + 0x48) = rotation[0][1];
        *(f32 *) ((u8 *) slot + 0x4C) = rotation[0][2];
        *(f32 *) ((u8 *) slot + 0x50) = rotation[1][0];
        *(f32 *) ((u8 *) slot + 0x54) = rotation[1][1];
        *(f32 *) ((u8 *) slot + 0x58) = rotation[1][2];
        *(f32 *) ((u8 *) slot + 0x5C) = rotation[2][0];
        *(f32 *) ((u8 *) slot + 0x60) = rotation[2][1];
        *(f32 *) ((u8 *) slot + 0x64) = rotation[2][2];
        FlagParentGroup(slot);
        *(void **) ((u8 *) slot + 0x78) = (void *) InstallChannel6ScrollMtx;
    }

    *(s16 *) (ctx + 0x2CC) = 0x5DC;
    InitThrowResultScreen(ctx + 0x808);
    ClearConfigStateHead();
    ClearLevelTickBlob();
    *(u8 *) ((u8 *) scene->activeView + 0x2F0) = 1;
    SetupVec3AddPairedSingle(scene->activeView, *(void **) (ctx + 0x18), lbl_8029C8D8, lbl_8029C8DC, lbl_8029C8D8);
    *(f32 *) (ctx + 0x8600) = lbl_8029C918;
    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
    }
    if (ctx[0x85F1] == 4 || ctx[0x85F1] == 5) {
        *(s32 *) (ctx + 0x11C) = 0;
        *(s32 *) (ctx + 0x7C) = 0;
    }
    *(u32 *) (ctx + 4) |= 0x400000;
    SetIndirectWord(g_padRumbleChannels, (g_currentSaveSlot->flags >> 2) & 1);
}

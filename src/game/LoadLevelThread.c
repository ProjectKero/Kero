#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <dolphin/os/OSFastCast.h>
#include <stdio.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/CameraMatrices.h"
#include "game/ChampionLevel.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/DolphinRuntimeState.h"
#include "game/DvdReadMode.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/ChampionDraw.h"
#include "game/Scene.h"
#include "game/LoadLevelThread.h"
#include "game/ModelAsset.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SfxBank.h"
#include "game/ActorTreeOps.h"
#include "game/StateAssetTable.h"
#include "game/StopAmbientTrack.h"



/**
 * @note Address: 0x800A0CBC
 * @note Size: 0x3A4
 * @note Match: 97.79% (fuzzy)
 *
 * The thread CreateWorkerThread starts to build a level (`arg` is its
 * LevelData): sets up the fast-cast registers, loads the level's textures and
 * scene (PickCourseKinds chooses which kinds), then fills the level data:
 * the start and aim positions from the course's zone table, one player actor
 * per player and one actor per course entity (placed on the ground, with its
 * rotation, flags, event and render slot from the course's template and
 * remembered in sceneActors). Finally each player's voice bank is loaded
 * unless it already is, and the DVD reads go back to synchronous. Returns
 * NULL.
 */
void *LoadLevelThread(void *arg) {
    LevelData *lv = arg;
    Scene *scene = g_scene;
    s32 i;
    CourseTemplateEntry *entry;

    OSInitFastCast();
    SetDvdReadMode(0);
    printf("Gauge_init:\n");
    LoadLevelTextureSets(lv);
    printf("SCENELoad:\n");
    LoadStateScene(scene, &g_stateAssetTable[g_levelTransitionParams.courseIndex], TRUE, PickCourseKinds);
    printf("load_database_additem:\n");
    InitCatalogDisplay(scene, &lv->catalog, 0);
    lv->startPos = g_resolvedCourseHandle.zones[lv->startZone];
    lv->aimTarget = g_resolvedCourseHandle.zones[lv->aimZone];
    lv->playerCount = 0;
    for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
        printf("GAMESys_load_player:\n");
        SpawnLevelPlayer(lv, i, &g_levelTransitionParams.players[i]);
        lv->playerCount++;
    }

    entry = g_resolvedCourseHandle.templates;
    for (i = 0; i < g_resolvedCourseHandle.courseCount; i++, entry++) {
        Actor *model = SpawnSceneModel(scene, &g_courseEntityModels[entry->kind - 1].msfPath, g_courseEntityModels[entry->kind - 1].name);
        AlignedMtx44 rotation;

        printf("SCENELoadFigure:monsters[np->who-1].name\n");
        if (model != NULL) {
            RenderSlotExtraData *extra;

            model->subtype = entry->actorField0x17;
            model->flags |= entry->actorFlags;
            model->eventIndex = entry->actorField0x18;
            if (model->eventIndex >= 0) {
                model->flags |= ACTOR_FLAG_HAS_EVENT;
            }
            if (entry->packedSlot != 0) {
                model->renderSlot = entry->packedSlot;
                if (entry->packedSlot <= 0x280) {
                    g_actorTable[entry->packedSlot - 1] = model;
                }
            }
            extra = model->extraData;
            extra->scale = 1.0f;
            extra->modelKind = entry->kind;
            RotYToMtx44(rotation.m, entry->yRotation);
            model->rot[0].x = rotation.m[0][0];
            model->rot[0].y = rotation.m[0][1];
            model->rot[0].z = rotation.m[0][2];
            model->rot[1].x = rotation.m[1][0];
            model->rot[1].y = rotation.m[1][1];
            model->rot[1].z = rotation.m[1][2];
            model->rot[2].x = rotation.m[2][0];
            model->rot[2].y = rotation.m[2][1];
            model->rot[2].z = rotation.m[2][2];
            model->pos.x = entry->x;
            model->pos.y = entry->y;
            model->pos.z = entry->z;
            SnapActorToGroundHeight(model);
            lv->sceneActors[lv->sceneActorCount++] = model;
        }
    }

    for (i = 0; i < g_levelTransitionParams.playerCount; i++) {
        s32 bank = g_characterVoiceBanks[g_levelTransitionParams.players[i].id];

        if (FindAmbientTrackChannel(g_sfxBanks[bank].id) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, bank);
        }
    }
    printf("end_xfer:\n");
    SetSyncDvdRead();
    return NULL;
}

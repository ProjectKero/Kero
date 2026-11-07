#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/LoadLevelThread.h"
#include "game/GameState.h"
#include "dolphin/os/OSThread.h"
#include <dolphin/os/OSFastCast.h>
#include <stdio.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/CameraMatrices.h"
#include "game/ChampionLevel.h"
#include "game/CatalogDisplay.h"
#include "game/LevelTransitionParams.h"
#include "game/SoundPlayback.h"
#include "game/FrolfHud.h"
#include "game/Scene.h"
#include "game/AssetTables.h"
#include "game/ModelExtraData.h"
#include "game/ResolvedCourseHandle.h"
#include "game/ActorTreeOps.h"
#include "game/ActorSlots.h"
#include "musyx/musyx.h"
#include <stddef.h>
#include "game/StreamBuffer.h"
#include "game/InflateBuffer.h"

/**
 * @note Address: 0x800A112C
 * @note Size: 0xD4
 *
 * If `src` is an "LZ" block (a 32-bit little-endian size after the tag,
 * then a zlib stream), inflates it into a new heap buffer, storing the
 * decompressed size to `sizeOut` if given. Returns NULL if it isn't
 * compressed or the allocation or inflate fails.
 */
void *DecompressLzBuffer(void *src, s32 srcSize, s32 *sizeOut) {
    u8 *bytes = src;
    void *decompressed = NULL;

    if (bytes[0] == 'L' && bytes[1] == 'Z') {
        s32 size = bytes[2] + (bytes[3] << 8) + (bytes[4] << 16) + (bytes[5] << 24);

        decompressed = Z_Malloc(size);
        if (decompressed != NULL) {
            if (InflateBuffer(decompressed, &size, bytes + 6, srcSize - 6) != 0) {
                FREE(decompressed);
            }
            if (sizeOut != NULL) {
                *sizeOut = size;
            }
        }
    }
    return decompressed;
}

/**
 * @note Address: 0x800A1044
 * @note Size: 0xE8
 *
 * The generic "load a DVD asset-table entry and decompress it" step used
 * throughout the top-level game-state `init` routines, e.g. LevelState,
 * FrontEndEntry, AllocActorFromKey.
 *
 * Reads the whole file at `path` into a fresh heap buffer
 * (LoadStreamFile, which reads through one of 4 fixed DVD
 * stream slots), then inflates it with DecompressLzBuffer: the file is an
 * "LZ" tag, a little-endian u32 decompressed size (unlike nearly
 * everything else, which is big-endian) and a raw zlib 1.1.3 stream (see
 * game/InflateBuffer.c and game/zlib.h). The raw buffer is freed either
 * way. A file without the "LZ" tag is not passed through: the result is
 * NULL, so every asset loaded this way is compressed on disc. `*sizeOut`
 * gets the decompressed size whenever the output buffer was allocated,
 * even if the inflate then failed.
 */
void *LoadDvdAssetEntry(char **path, s32 *sizeOut) {
    u8 *raw = LoadStreamFile(path, sizeOut);

    if (raw != NULL) {
        void *decompressed = DecompressLzBuffer(raw, *sizeOut, sizeOut);

        Z_Free(raw);
        raw = decompressed;
    }

    return raw;
}

/**
 * @note Address: 0x800A0CBC
 * @note Size: 0x3A4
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
 *
 * The progress messages carry the original names of the loading steps:
 * Gauge_init is the texture sets (the gauges and the rest of the HUD),
 * SCENELoad the scene, load_database_additem the item catalog,
 * GAMESys_load_player each player and SCENELoadFigure each course entity,
 * whose model came from a table called monsters[] indexed by the entry's
 * kind ("who"). end_xfer marks the end of the background DVD transfer.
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
            model->subtype = entry->actorSubtype;
            model->flags |= entry->actorFlags;
            model->eventIndex = entry->actorEventIndex;
            if (model->eventIndex >= 0) {
                model->flags |= ACTOR_FLAG_HAS_EVENT;
            }
            if (entry->packedSlot != 0) {
                model->actorSlot = entry->packedSlot;
                if (entry->packedSlot <= 0x280) {
                    SetActorInSlot(entry->packedSlot, model);
                }
            }
            ((ModelExtraData *) model->extraData)->scale = 1.0f;
            ((ModelExtraData *) model->extraData)->modelKind = entry->kind;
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

/**
 * @note Address: 0x800A0C2C
 * @note Size: 0x144
 *
 * Allocates a single WorkerThreadBlock (see game/LoadLevelThread.h) used as both
 * the new OSThread's 0x4000-byte stack (growing down from &block->thread) and
 * the OSThread struct itself; zeroes the whole block, then creates a thread
 * running LoadLevelThread(level) at priority 0x11, suspended. Frees it and
 * returns NULL if OSCreateThread fails. InitLevelState keeps the block in
 * LevelData.workerThread.
 */
WorkerThreadBlock *CreateWorkerThread(LevelData *level) {
    WorkerThreadBlock *block;

    block = Z_Malloc(sizeof(WorkerThreadBlock));
    if (block != NULL) {
        memset(block, 0, sizeof(WorkerThreadBlock));
        if (OSCreateThread(&block->thread, LoadLevelThread, level, &block->thread, sizeof(block->stack), 0x11, 1) != 0) {
            return block;
        }
        FREE(block);
    }
    return block;
}

/**
 * @note Address: 0x800A0BF0
 * @note Size: 0x3C
 *
 * Starts the level's loader thread, if it has one; InitLevelState calls it
 * right after CreateWorkerThread. Returns whether there was one.
 */
s32 ResumeWorkerThread(LevelData *level) {
    WorkerThreadBlock *block;

    block = level->workerThread;
    if (block != NULL) {
        OSResumeThread(&block->thread);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800A0BB4
 * @note Size: 0x3C
 *
 * Whether the loader thread in `block` is still running (FALSE for no
 * block). UpdateChampionCourseIntro and UpdateChampionLoadingScreen poll it before finishing the level load.
 */
BOOL IsWorkerThreadRunning(WorkerThreadBlock *block) {
    if (block != NULL) {
        return OSIsThreadTerminated(&block->thread) == 0;
    }
    return FALSE;
}

/**
 * @note Address: 0x800A0B44
 * @note Size: 0x70
 *
 * Waits for the level's loader thread to finish, then frees its block and
 * clears LevelData.workerThread. Does nothing if there is none.
 */
void DestroyWorkerThread(LevelData *level) {
    BOOL notTerminated;
    WorkerThreadBlock *block;

    if (level->workerThread != NULL) {
        do {
            block = level->workerThread;
            if (block != NULL) {
                notTerminated = OSIsThreadTerminated(&block->thread) == 0;
            } else {
                notTerminated = 0;
            }
        } while (notTerminated != 0);
        FREE(level->workerThread);
    }
}

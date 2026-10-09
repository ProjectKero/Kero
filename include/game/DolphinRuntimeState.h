#ifndef GAME_DOLPHINRUNTIMESTATE_H
#define GAME_DOLPHINRUNTIMESTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ConfigState.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include <dolphin/os.h>
#include "game/CardFileRecordScan.h"
#include <dolphin/mtx.h>
#include "game/OctreeNode.h"
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/IndexedElementArray.h"
#include "game/DrawItemList.h"
#include "game/DvdDriveStatusThread.h"

/* The actor of each render slot, indexed by slot - 1 (LoadPoolNodeTree and the level loaders fill it in). */
extern Actor *g_actorTable[640];

extern Vec g_polygonScratch[64]; /* the vertices of the face a collision test is working on */

extern ConfigState g_configState;

/* The arguments OpShowFormattedEventMessage copies off the script stack for
 * its message's format codes (SetWidgetRecordFormattedText). */
extern WidgetFormatArg g_eventMessageArgs[16];

/* 1-indexed value table read by SetMysterySpacePrize. */
extern Actor *g_gimmickModelActors[18];

/* A pool of up to 30 candidate actors (PushCandidateActor pushes one, LoadPickedActors
 * resets it) from which PlaceActorsAtRandomCandidates draws distinct random ones. */
extern Actor *g_candidateActors[30];

extern OSThread g_cardWorkerThread;

/* How close the frog has to land, per tier (SetMountaintopTier). */
extern f32 g_mountaintopTierRadii[4];

/* The ground plane FindNearestNodeAndCacheResult last found. */
extern Plane g_octreeHitPlane;

/* The shared texture matrix (channel 6) game/UpdateRotatingTexMatrix.c
 * rebuilds every frame; defined as u8[0x40] in game/DolphinRuntimeState.c. */
extern Mtx44 g_rotatingTexMtx;

/* The DVD drive-status thread's state, control block and stack. */
extern DvdDriveStatusThreadState g_dvdDriveStatusThreadState;

/* A draw-item list copied so a fade can change its colour. */
extern ScratchDrawItemList g_drawItemListCopy;

#endif

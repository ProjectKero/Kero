#ifndef GAME_TRAMPOLINE_H
#define GAME_TRAMPOLINE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"
#include "game/TrampolineExtraData.h"
#include "game/Scene.h"

f32 GetShapeVertexHeight(Actor *actor, s32 index);

void SetSpiderwebSpokeDepth(TrampolineExtraData *web, ShapeRecord *shape, s32 spoke, f32 depth);

s32 CreateActorRingShapeRecord(u16 texId, f32 scale);

s32 FindNearestShapePoint(Actor *actor, Vec *pos);

/* The trampoline's hit handler, called from DispatchActorHit like every
 * other subtype handler. */
s32 HitTrampoline(Actor *target, Actor *mover, Vec *moverPos);

void TickTrampoline(Scene *scene, Actor *actor);

s32 IsSpiderUnderWeb(Actor *actor);

void PlaceSpidersUnderRandomWebs(s32 count);

void AddSpiderWebCandidate(Actor *actor);

void LoadSpiders(s32 firstSlot, s32 count);

void ResetSpiderGlobals(void);

BOOL ResetSpidersSettled(Actor *actor, void *item);

/* Sets an actor up as a spiderweb trampoline with the given radius and launch power. */
void InitTrampoline(struct Actor *actor, f32 radius, f32 launchPower);

extern s32 g_spiderWebCandidateCount;

/* What PlaceSpidersUnderRandomWebs has drawn so far: the pool indices, and the actors it
 * moved under their webs. */
extern s32 g_spiderWebIndex[2];

extern Actor *g_spiders[2];

extern s32 g_spiderCount;

/* [0]: how many spiders LoadSpiders loaded into g_spiders (cleared with them on level exit). */
extern s32 g_spiderLoadCount[2];

/* Set once the spiders have settled under their webs
 * (TickTrampoline). */
extern s32 g_spidersSettled;

/* The spiderweb a frog is on, or NULL. */
extern Actor *g_currentSpiderweb;

/* A pool of up to 30 candidate webs (AddSpiderWebCandidate pushes one, LoadSpiders
 * resets it) from which PlaceSpidersUnderRandomWebs draws distinct random ones. */
extern Actor *g_spiderWebCandidates[30];

/* The two ring-shape record indices a level creates lazily (-1 until
 * then, reset by ResetSpiderGlobals). InitTrampoline
 * creates both; the level-exit ring actors write them into their
 * `shapeIndex` (+0x14). */
extern s32 g_ringShapeIndex;
extern s32 g_ringTargetShapeIndex;

#endif

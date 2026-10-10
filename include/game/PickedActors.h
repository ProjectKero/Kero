#ifndef GAME_PICKEDACTORS_H
#define GAME_PICKEDACTORS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/ShapeRecord.h"
#include "game/SpiderwebExtraData.h"
#include "game/Scene.h"

f32 GetShapeVertexHeight(Actor *actor, s32 index);

void SetSpiderwebSpokeDepth(SpiderwebExtraData *web, ShapeRecord *shape, s32 spoke, f32 depth);

s32 CreateActorRingShapeRecord(s32 texId, f32 scale);

s32 FindNearestShapePoint(Actor *actor, Vec *pos);

/* Not yet landed - still a fully unclaimed asm blob. Subtype hit
 * handler, real call shape confirmed at game/DispatchActorHit.c's own
 * dispatch: `HitSpiderwebTrampoline(target, mover, moverPos)`, same triple every
 * other subtype handler in that dispatcher takes. */
s32 HitSpiderwebTrampoline(Actor *target, Actor *mover, Vec *moverPos);

void TickSpiderwebTrampoline(Scene *scene, Actor *actor);

s32 IsSpiderwebPicked(Actor *actor);

void PlaceActorsAtRandomCandidates(s32 count);

void PushCandidateActor(Actor *actor);

void LoadPickedActors(s32 firstSlot, s32 count);

void ResetPickedActorGlobals(void);

s32 ResetPickedActorsSettled(void);

/* Real signature confirmed via ground-truth disasm; landed TRUE 100%
 * (see game/InitActorCollisionShapeAndLevelExitCallback.c's own top
 * comment for the full writeup). r3 is an actor pointer treated as a
 * Actor* for its own flags/shapeIndex/extentMin/extentMax
 * fields, f1/f2 are the 2 float args. See game/
 * InitSpiderweb.c for a verified-matching
 * caller that legitimately declares this 0-arg instead - its own single
 * `actor` parameter is already sitting in r3 and no float op precedes
 * the call, so the 3 real args arrive "for free" via register reuse
 * without any explicit C-level argument (same dead-argument-setup
 * pattern as game/ReleasePoolNode.c's callers); not reconciled onto
 * this header there since doing so would add real register setup
 * instructions retail's own call site never has. */
void InitActorCollisionShapeAndLevelExitCallback(void *actor, f32 b, f32 c);

extern s32 g_candidateCount;

/* What PlaceActorsAtRandomCandidates has drawn so far: the pool indices, and the actors it
 * moved onto the candidates' positions. */
extern s32 g_pickedIndex[2];

extern Actor *g_pickedActors[2];

extern s32 g_pickedCount;

/* [0]: how many actors LoadPickedActors loaded into g_pickedActors (cleared with them on level exit). */
extern s32 g_pickedLoadCount[2];

/* Set once the picked actors have settled into their first positions
 * (TickSpiderwebTrampoline). */
extern s32 g_pickedActorsSettled;

/* The spiderweb a frog is on, or NULL. */
extern Actor *g_currentSpiderweb;

/* A pool of up to 30 candidate actors (PushCandidateActor pushes one, LoadPickedActors
 * resets it) from which PlaceActorsAtRandomCandidates draws distinct random ones. */
extern Actor *g_candidateActors[30];

/* The two ring-shape record indices a level creates lazily (-1 until
 * then, reset by ResetLevelExitGlobalsGroupA). InitActorCollisionShape...
 * creates both; the level-exit ring actors write them into their
 * `shapeIndex` (+0x14). */
extern s32 g_ringShapeIndex;
extern s32 g_ringTargetShapeIndex;

#endif

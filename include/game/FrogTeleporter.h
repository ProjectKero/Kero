#ifndef GAME_FROGTELEPORTER_H
#define GAME_FROGTELEPORTER_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/FrogTeleporterState.h"

void DrawParticleColorQuads(struct SceneView *view, Actor *node, void *item);
void AddPerpendicularXZ(void *a, void *b, void *out);
void SetSplashParticleFade(void *arg0, void *arg1, f32 farg0);
s32 IsChainedFieldClear(void *ctx);

/* The hook pairs InitActorSubStateType3 is given: the Set* function starts the
 * effect on the chained actors, the IsChainedFieldClear* function reports
 * whether it has cleared. */
s32 SetChainedFieldFlag(void *ctx);

s32 IsChainedFieldClear2(void *ctx);
s32 SetChainedFieldFlag2(void *ctx);
s32 IsChainedFieldClear3(void *ctx);
s32 SetChainedFieldFlag3(void *ctx);
void SetFrogTeleporterTextures(Actor *actor, Actor *owner, s32 *textureSlots);
void SetFrogTeleporterOrbitRadius(Actor *actor, f32 value);
void SetFrogTeleporterLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);
void SetFrogTeleporterLaunch(Actor *actor, f32 speed, f32 angle);
s32 HitFrogTeleporter(Actor *target, Actor *mover, Vec *moverPos);
s32 TickFrogTeleporter(Scene *scene, Actor *actor);
void LaunchFromFrogTeleporter(Scene *scene, Actor *actor, FrogTeleporterState *state);
void TickFrogTeleporterSpiral(Scene *scene, Actor *anchor, FrogTeleporterState *state);
void DecrementActorCounterByte0x1E_2(Actor *actor);
void IncrementActorCounterByte0x1E_2(Actor *actor);
Actor *InitFrogTeleporter(Actor *actor, Actor *a, s32 b, f32 c, f32 d);

#endif

#ifndef GAME_FROGTELEPORTER_H
#define GAME_FROGTELEPORTER_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include "game/Scene.h"
#include "game/FrogTeleporterState.h"
#include "game/ParticleEmitter.h"


struct Actor;

void DrawParticleColorQuads(struct SceneView *view, Actor *node, void *item);
void AddPerpendicularXZ(struct Actor *origin, Vec *point, Vec *out);
struct TaskParticle;
void SetSplashParticleFade(struct Actor *actor, struct TaskParticle *particle, f32 rate);
s32 AreTeleporterFollowerParticlesDone(Actor *node, AnimationFollow *follow);

/* The hook pairs StartFollowLimitTimer is given: the Set* function starts the
 * effect on the chained actors, the AreTeleporterFollowerParticlesDone* function reports
 * whether it has cleared. */
s32 StopTeleporterFollowerParticles(Actor *node, AnimationFollow *follow);

s32 AreTeleportMarkerParticlesDone(Actor *node, AnimationFollow *follow);
s32 StopTeleportMarkerParticles(Actor *node, AnimationFollow *follow);
s32 AreTeleportEntryParticlesDone(Actor *node, AnimationFollow *follow);
s32 StopTeleportEntryParticles(Actor *node, AnimationFollow *follow);
void SetFrogTeleporterTextures(Actor *actor, Actor *owner, s32 *textureSlots);
void SetFrogTeleporterOrbitRadius(Actor *actor, f32 value);
void SetFrogTeleporterLaunchSpread(Actor *ctx, f32 pitchDeg, f32 value, f32 yawDeg);
void SetFrogTeleporterLaunch(Actor *actor, f32 speed, f32 angle);
s32 HitFrogTeleporter(Actor *target, Actor *mover, Vec *moverPos);
s32 TickFrogTeleporter(Scene *scene, Actor *actor);
void LaunchFromFrogTeleporter(Scene *scene, Actor *actor, FrogTeleporterState *state);
void TickFrogTeleporterSpiral(Scene *scene, Actor *anchor, FrogTeleporterState *state);
void ResumeFrogTeleporter(Actor *actor);
void PauseFrogTeleporter(Actor *actor);
Actor *InitFrogTeleporter(Actor *actor, Actor *launchPad, s32 eventIndex, f32 targetX, f32 targetZ);

#endif

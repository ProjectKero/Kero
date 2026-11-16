#ifndef GAME_MYSTERYSPACE_H
#define GAME_MYSTERYSPACE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>

void DrawBalloonString(Actor *node, void *item);

/* Per-frame update of a crane arm: while turning, the saved
 * orientation is rotated by an eased quarter turn over two seconds; at the
 * end it stops (MYSTERY_SPACE_STATE_PAUSE) and plays another sound. */
void TickCraneArm(Scene *scene, Actor *node);

/* Puts `node` back to the orientation and position it saved, starts it
 * turning (MYSTERY_SPACE_STATE_WAIT_GRAB_EVENT) and plays its sound. Does nothing for NULL. */
void StartCraneArm(Actor *node);

/* Puts `node` back to the orientation and position it saved and stops its
 * turn (mode 0). Does nothing for NULL. */
void ResetCraneArm(Actor *node);

/* Makes `node` a crane arm (ACTOR_CODE_CRANE_ARM) and saves its
 * orientation and position in it, then resets it to them. */
void InitCraneArm(Actor *node);

void TickMysterySpace(Scene *scene, Actor *actor);

/* Where each balloon kind's burst appears relative to the balloon. */
extern Vec kMysterySpacePrizeOffsets[18];

s32 GetMysterySpaceKind(Actor *actor);

f32 GetMysterySpaceRadius(Actor *actor);
void PlaceActorOnMysterySpace(Actor *source, Actor *dest, f32 lift);

void SetMysterySpaceBobMode(Actor *actor, s32 value);

struct Actor;

void SetMysterySpacePrize(struct Actor *actor, s32 kind);

void SpawnMysterySpacePrizeModels(void);
void InitMysterySpace(Actor *ctx, Actor *link, f32 radius);
void InitMysterySpaceNoDecal(Actor *ctx, f32 radius);

/* The Mystery Space prize models, by prize kind - 1 (SpawnMysterySpacePrizeModels,
 * SetMysterySpacePrize). */
extern Actor *g_mysterySpacePrizeModels[18];

#endif

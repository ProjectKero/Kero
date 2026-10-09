#ifndef GAME_METEORCRATER_H
#define GAME_METEORCRATER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"
#include <dolphin/mtx.h>
#include "game/ExplosionExtraData.h"
#include "game/Scene.h"
#include "game/DrawItemList.h"

void DrawExplosion(Actor *node, void *item);
BOOL PreDrawExplosion(Actor *node, void *item);

/* A primitive draw callback: sets the alpha of the primitive's draw list
 * color from the node's owner and draws with it. Always returns 1. */
BOOL ApplyOwnerAlphaToDrawList(Actor *node, void *item);

void TickExplosion(Scene *scene, Actor *actor);

/* Makes `follower` a follower of `owner`: it takes the owner's position and is
 * drawn with the owner's alpha (ApplyOwnerAlphaToDrawList), and the owner keeps
 * it at +0xC0 of its extra data. A follower with no extra data gets it
 * (code 0x3F). Does nothing if either is NULL. */
void LinkAlphaFollower(Actor *owner, Actor *follower);

Actor *InitExplosion(Actor *parent, Actor *actor, ExplosionTemplate *tmpl, Vec *pos);
void TickMeteorCrater(Scene *scene, Actor *actor);
s32 ClassifySlotHeight(Actor *ctx);
s32 GetMeteorCraterMeteor(Actor *actor);

/* shortValue is s32-wide here, not s16: the real body (game/
 * ClassifySlotHeight.c) only ever STORES this into a 16-bit field
 * (`*(s16 *)(extraData+0x34) = shortValue`), which truncates
 * identically via `sth` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * KeroNatives_8002D488.c's OpSetMeteorCraterLaunch, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void SetMeteorCraterLaunch(Actor *actor, s32 shortValue, f32 floatValue);

Actor *InitMeteorCrater(Actor *actor, Actor *target, f32 value);

/* A draw-item list copied so the crater can recolour it before drawing. */
extern DrawItemList g_scratchDrawItemList;

#endif

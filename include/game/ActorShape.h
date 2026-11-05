#ifndef GAME_ACTORSHAPE_H
#define GAME_ACTORSHAPE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/Quads.h"
#include "game/RenderPipeline.h"

/* The shape record of `actor`'s model, from the scene's shape table. */
static inline ShapeRecord *GetActorShape(Actor *actor) {
    return g_scene->shapeTable->entries[actor->shapeIndex].shape;
}

/* Turns on blending and binds the first texture of `actor`'s shape. */
static inline void BindActorShape(Actor *actor) {
    ShapeRecord *shape = GetActorShape(actor);

    EnableBlendingB();
    BindTexture(shape->firstPrimitive.textureId);
}

/* BindActorShape through the shape's first primitive. The add of
 * &...->firstPrimitive folds into the textureId load, which leaves the shape
 * load as an unnamed value held across EnableBlendingB() and changes the
 * register it gets. Retail used this form at some call sites and the plain
 * one at others; the oracle picks which per site. */
static inline void BindActorPrimitive(Actor *actor) {
    ShapePrimitive *prim = &GetActorShape(actor)->firstPrimitive;

    EnableBlendingB();
    BindTexture(prim->textureId);
}

/* BindActorShape, then the textured-quad draw state. */
static inline void BindActorShapeQuads(Actor *actor) {
    BindActorShape(actor);
    SetTexturedQuadState(1);
}

/* BindActorShape, then the colored textured-quad draw state. */
static inline void BindActorShapeColoredQuads(Actor *actor) {
    BindActorShape(actor);
    SetColoredTexturedQuadState(1);
}

/* BindActorPrimitive, then the textured-quad draw state. */
static inline void BindActorPrimitiveQuads(Actor *actor) {
    BindActorPrimitive(actor);
    SetTexturedQuadState(1);
}

/* BindActorPrimitive, then the colored textured-quad draw state. */
static inline void BindActorPrimitiveColoredQuads(Actor *actor) {
    BindActorPrimitive(actor);
    SetColoredTexturedQuadState(1);
}

#endif

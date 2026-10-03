#ifndef _GAME_DEPTHSORTEDDRAWLIST
#define _GAME_DEPTHSORTEDDRAWLIST

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Draws queued with a depth, kept in a binary tree (nearer-or-equal depths
 * to the left) built in place over the list's entry array. */
typedef struct DepthSortedDraw {
    struct DepthSortedDraw *nearer;  /* 0x00: depth <= this one */
    struct DepthSortedDraw *farther; /* 0x04 */
    f32 depth;
    Actor *owner;
    void *item;
    void *vertices; /* the primitive's blended vertex buffer, or NULL */
} DepthSortedDraw;

/* A frame's depth-sorted draws (Scene::drawStream). */
typedef struct DepthSortedDrawList {
    DepthSortedDraw *root;
    s32 count;
    DepthSortedDraw entries[512];
} DepthSortedDrawList; /* size 0x3008 */

void AddDepthSortedDrawDepthFirst(DepthSortedDrawList *list, f32 depth, void *owner, void *item, void *vertices);
void AddDepthSortedDraw(DepthSortedDrawList *list, void *owner, void *item, void *vertices, f32 depth);
void AddDepthSortedDrawNoVertices(DepthSortedDrawList *list, f32 depth, void *owner, void *item);
void InsertDepthSortedDraw(DepthSortedDraw *root, DepthSortedDraw *draw);

/* The part of a queued draw item this file reads: its kind/flags halfword. */
typedef struct DrawItemHeader {
    u8 unk00[0xC];
    u16 kind; /* +0x0C */
} DrawItemHeader;

/* One of a particle node's items (Actor.particleItems). */
typedef struct ParticleItem {
    u8 unk00[0xC];
    u16 kind;      /* +0x0C: g_particleItemDrawFns index, as DrawItemHeader.kind */
    u8 unk0E[0xA];
    u16 drawFlags; /* +0x18: PARTICLE_ITEM_* */
    u8 unk1A[0x1E];
    s32 unk38;     /* +0x38: an item of kind 0 is only drawn while this is set */
    u8 unk3C[8];
    f32 timer;     /* +0x44: DrawGlowRings draws only while this is above zero */
    u8 unk48[0x40];
    Vec pos;       /* +0x88 */
} ParticleItem;

/* ParticleItem.drawFlags: draw the item at the depth of the node's
 * world-bounds min z, max z, or both (without either, at its centre). */
#define PARTICLE_ITEM_STOPPED 0x4 /* the emitter is stopped (pause hooks set it) */
#define PARTICLE_ITEM_AT_MIN_Z 0x80
#define PARTICLE_ITEM_AT_MAX_Z 0x100

/* Per-render-kind draw handlers, indexed by (render kind * 2 + item
 * flag bit 3); see DrawDepthSortedDraws. */
typedef void (*NodeItemDrawFn)(Actor *node, void *item);
typedef void (*NodeHandleDrawFn)(Actor *node, void *item, void *vertices);
typedef void (*ExtraDrawFn)(void *extra, void *item, void *vertices);

/* Per-item-kind draw handlers for the items of a particle node (tree
 * state 5), indexed by DrawItemHeader.kind. */
typedef void (*ParticleItemDrawFn)(struct SceneView *view, Actor *node, void *item);

extern NodeItemDrawFn g_nodeItemDrawFns[32];
extern ParticleItemDrawFn g_particleItemDrawFns[20];
extern NodeHandleDrawFn g_nodeHandleDrawFns[6];
extern ExtraDrawFn g_extraDrawFns[];

#endif

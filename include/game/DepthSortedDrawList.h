#ifndef _GAME_DEPTHSORTEDDRAWLIST
#define _GAME_DEPTHSORTEDDRAWLIST

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"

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

void DrawDepthSortedDraws(SceneView *view, DepthSortedDraw *draw);

void DrawDepthSortedDrawList(SceneView *view, DepthSortedDrawList *list);

void ClearDepthSortedDrawList(DepthSortedDrawList *list);

DepthSortedDrawList *AllocDepthSortedDrawList(void);

void AddDepthSortedDrawDepthFirst(DepthSortedDrawList *list, f32 depth, Actor *owner, void *item, void *vertices);
void AddDepthSortedDraw(DepthSortedDrawList *list, Actor *owner, void *item, void *vertices, f32 depth);
void AddDepthSortedDrawNoVertices(DepthSortedDrawList *list, f32 depth, Actor *owner, void *item);
void InsertDepthSortedDraw(DepthSortedDraw *root, DepthSortedDraw *draw);

/* DrawItemHeader.kind */
#define DRAW_ITEM_KIND_FLAGGED 0x8 /* drawn by DrawShapePrimitiveFlagged */

/* The part of a queued draw item this file reads: its kind/flags halfword. */
typedef struct DrawItemHeader {
    u8 pad00[0xC];
    u16 kind; /* +0x0C */
} DrawItemHeader;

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

#ifndef _GAME_BUILDNODELOCALTOWORLDMTX
#define _GAME_BUILDNODELOCALTOWORLDMTX

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/fn_80140120.h"

extern const f32 kMtxColumnZero;     /* 0.0f */
extern const f32 kMtxHomogeneousOne; /* 1.0f */

/* Builds a CollisionNode's own local-to-world (forward) transform Mtx44 -
 * see game/BuildNodeWorldToLocalMtx.c's doc comment. */
void BuildNodeLocalToWorldMtx(void *outMtx, void *node);

/* BuildNodeLocalToWorldMtx with the node's first basis row negated. */
void BuildNodeMirroredLocalToWorldMtx(void *outMtx, CollisionNode *node);

/* The bodies of the two builders above, which the model draw functions
 * (game/DrawModelNodes.c) have inlined. */
static inline void NodeLocalToWorldMtx(Mtx44 m, CollisionNode *node) {
    m[0][0] = node->basisRow0.x;
    m[0][1] = node->basisRow0.y;
    m[0][2] = node->basisRow0.z;
    m[0][3] = kMtxColumnZero;
    m[1][0] = node->basisRow1.x;
    m[1][1] = node->basisRow1.y;
    m[1][2] = node->basisRow1.z;
    m[1][3] = kMtxColumnZero;
    m[2][0] = node->basisRow2.x;
    m[2][1] = node->basisRow2.y;
    m[2][2] = node->basisRow2.z;
    m[2][3] = kMtxColumnZero;
    m[3][0] = node->pos.x;
    m[3][1] = node->pos.y;
    m[3][2] = node->pos.z;
    m[3][3] = kMtxHomogeneousOne;

    if (node->flags & COLLISION_NODE_FLAG_SCALED) {
        fn_80140120(m, &node->scale);
    }
}

static inline void NodeMirroredLocalToWorldMtx(Mtx44 m, CollisionNode *node) {
    m[0][0] = -node->basisRow0.x;
    m[0][1] = -node->basisRow0.y;
    m[0][2] = -node->basisRow0.z;
    m[0][3] = kMtxColumnZero;
    m[1][0] = node->basisRow1.x;
    m[1][1] = node->basisRow1.y;
    m[1][2] = node->basisRow1.z;
    m[1][3] = kMtxColumnZero;
    m[2][0] = node->basisRow2.x;
    m[2][1] = node->basisRow2.y;
    m[2][2] = node->basisRow2.z;
    m[2][3] = kMtxColumnZero;
    m[3][0] = node->pos.x;
    m[3][1] = node->pos.y;
    m[3][2] = node->pos.z;
    m[3][3] = kMtxHomogeneousOne;

    if (node->flags & COLLISION_NODE_FLAG_SCALED) {
        fn_80140120(m, &node->scale);
    }
}

#endif

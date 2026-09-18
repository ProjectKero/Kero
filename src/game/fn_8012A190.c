#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/fn_80140120.h"

extern const f32 kMtxColumnZero; /* 0.0f */
extern const f32 kMtxHomogeneousOne; /* 1.0f */

/**
 * @note Address: 0x8012A190
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * A 3rd sibling of game/BuildNodeWorldToLocalMtx.c/
 * game/BuildNodeLocalToWorldMtx.c, sitting address-contiguous between
 * them - builds a `CollisionNode`'s own local-to-world Mtx44 the same
 * way game/BuildNodeLocalToWorldMtx.c does (orientation basis rows
 * copied straight across, translation row is `pos` directly, same
 * `fn_80140120(outMtx, &node->scale)` tail-call when
 * COLLISION_NODE_FLAG_SCALED is set), except `basisRow0` is negated
 * before being copied into row 0 - a mirrored/reflected variant of the
 * forward transform. No caller found yet; real function name
 * unconfirmed.
 */
void fn_8012A190(register void *outMtx, register void *node) {
    CollisionNode *n = (CollisionNode *) node;
    Mtx44 *m = (Mtx44 *) outMtx;

    (*m)[0][0] = -n->basisRow0.x;
    (*m)[0][1] = -n->basisRow0.y;
    (*m)[0][2] = -n->basisRow0.z;
    (*m)[0][3] = kMtxColumnZero;
    (*m)[1][0] = n->basisRow1.x;
    (*m)[1][1] = n->basisRow1.y;
    (*m)[1][2] = n->basisRow1.z;
    (*m)[1][3] = kMtxColumnZero;
    (*m)[2][0] = n->basisRow2.x;
    (*m)[2][1] = n->basisRow2.y;
    (*m)[2][2] = n->basisRow2.z;
    (*m)[2][3] = kMtxColumnZero;
    (*m)[3][0] = n->pos.x;
    (*m)[3][1] = n->pos.y;
    (*m)[3][2] = n->pos.z;
    (*m)[3][3] = kMtxHomogeneousOne;

    if (n->flags & COLLISION_NODE_FLAG_SCALED) {
        fn_80140120(outMtx, &n->scale);
    }
}

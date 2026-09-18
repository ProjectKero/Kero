#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/fn_80140120.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kMtxColumnZero; /* 0.0f */
extern const f32 kMtxHomogeneousOne; /* 1.0f */

/* still-undecompiled orientation helper - ground-truth disasm confirms a
 * real 2-arg call (r3=outMtx untouched throughout this function, r4=&node->scale),
 * NOT a 1-arg K&R-truncated signature. Sibling of fn_80140174
 * (game/BuildNodeWorldToLocalMtx.c), which applies 1/scale instead of
 * scale directly. */

/**
 * @note Address: 0x8012A244
 * @note Size: 0xA8
 * @note Match: 100% (fuzzy)
 *
 * Sibling of game/BuildNodeWorldToLocalMtx.c: builds the FORWARD
 * (local-to-world, non-inverted) Mtx44 from the same `CollisionNode` -
 * the orientation basis rows are copied straight across (no transpose),
 * and the translation row is the node's own `pos` directly (no
 * negation, no dot-product projection - this is the simple forward
 * direction). When `COLLISION_NODE_FLAG_SCALED` is set, tail-calls the
 * still-undecompiled fn_80140120(outMtx, &node->scale) to apply `scale`
 * directly (the inverse direction divides by it instead - see
 * game/BuildNodeWorldToLocalMtx.c).
 *
 * Used to re-derive a face candidate's transform right after a sweep hit
 * in game/ResolveActorSweepCollision.c's own face branch, and to build
 * the matrix game/BuildNodeWorldAabbCorners.c transforms its 8 local
 * corners through for a rotated node.
 *
 * NonMatching first pass: control flow and every field offset confirmed
 * via full instruction cross-check against ground-truth disasm; not yet
 * chased to byte parity.
 */
void BuildNodeLocalToWorldMtx(register void *outMtx, register void *node) {
    CollisionNode *n = (CollisionNode *) node;
    Mtx44 *m = (Mtx44 *) outMtx;

    (*m)[0][0] = n->basisRow0.x;
    (*m)[0][1] = n->basisRow0.y;
    (*m)[0][2] = n->basisRow0.z;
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

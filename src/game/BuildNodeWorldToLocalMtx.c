#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/PSMathAsm.h"
#include "game/fn_80140174.h"
#include "game/fn_80140120.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kMtxColumnZero; /* 0.0f */
extern const f32 kMtxHomogeneousOne; /* 1.0f */

/* still-undecompiled orientation helper - ground-truth disasm confirms a
 * real 2-arg call (r3=outMtx untouched throughout this function, r4=&invScale),
 * NOT the 1-arg K&R-truncated signature m2c infers from this call site alone.
 * Sibling of fn_80140120 (game/BuildNodeLocalToWorldMtx.c), which applies
 * `scale` directly instead of its reciprocal. */

/**
 * @note Address: 0x8012A03C
 * @note Size: 0x154
 * @note Match: 100% (fuzzy)
 *
 * Builds a `CollisionNode`'s own world-to-local INVERSE-transform Mtx44:
 * the upper-left 3x3 is the TRANSPOSE of the node's own orientation basis
 * (`basisRow0`/`basisRow1`/`basisRow2` become columns instead of rows -
 * the inverse of an orthonormal rotation matrix is its transpose), with
 * the 4th column zeroed.
 *
 * The translation row (row 3) is built two different ways depending on
 * `COLLISION_NODE_FLAG_ROTATED`:
 *   - if clear (identity orientation): row 3 = -pos directly (the trivial
 *     case - a plain axis-aligned node's own inverse translation is just
 *     its negated position).
 *   - if set: row 3[i] = -(pos . basisRow_i), the real "rotate pos into
 *     the node's own local frame first" translation term, computed via
 *     the shared `PS_DOT_MADD_SUM0` paired-single dot-product fold (see
 *     game/PSMathAsm.h) - real Gekko SIMD m2c can't decode, hand-
 *     transcribed directly from disasm.
 *
 * When `COLLISION_NODE_FLAG_SCALED` is also set, tail-calls the still-
 * undecompiled fn_80140174(outMtx, invScale) with a 3-float per-axis
 * RECIPROCAL scale vector (1/scale.x, 1/scale.y, 1/scale.z) - consistent
 * with this being the INVERSE-transform direction (the forward transform,
 * game/BuildNodeLocalToWorldMtx.c, applies `scale` directly instead).
 *
 * 8 real callers project-wide (game/ResolveActorSweepCollision.c,
 * game/TestPointVsCollisionNode.c, game/TestSphereVsOrientedBoxNode.c,
 * game/TestPointInsideConvexFaceRegion.c, game/TestSegmentVsCapsuleNode.c,
 * game/TestSegmentVsFaceNode.c, and 2 more), each of which previously
 * carried its own separate untyped `extern void BuildNodeWorldToLocalMtx(void*, void*);`
 * - now consolidated onto this one real header.
 *
 * NonMatching first pass: control flow and every field offset confirmed
 * via full instruction cross-check against ground-truth disasm (both
 * branches, the scale tail-call's real 2-arg shape); not yet chased to
 * byte parity.
 */
void BuildNodeWorldToLocalMtx(register void *outMtx, register void *node) {
    CollisionNode *n = (CollisionNode *) node;
    Mtx44 *m = (Mtx44 *) outMtx;

    (*m)[0][0] = n->basisRow0.x;
    (*m)[0][1] = n->basisRow1.x;
    (*m)[0][2] = n->basisRow2.x;
    (*m)[0][3] = kMtxColumnZero;
    (*m)[1][0] = n->basisRow0.y;
    (*m)[1][1] = n->basisRow1.y;
    (*m)[1][2] = n->basisRow2.y;
    (*m)[1][3] = kMtxColumnZero;
    (*m)[2][0] = n->basisRow0.z;
    (*m)[2][1] = n->basisRow1.z;
    (*m)[2][2] = n->basisRow2.z;
    (*m)[2][3] = kMtxColumnZero;

    if (n->flags & COLLISION_NODE_FLAG_ROTATED) {
        register f32 ps_0, ps_1, ps_2;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_2, 0x38(node), 0, 0
            psq_l    ps_0, 0x44(node), 0, 0
            psq_l    ps_1, 0x40(node), 1, 0
            ps_mul   ps_2, ps_2, ps_0
            psq_l    ps_0, 0x4c(node), 1, 0
            PS_DOT_MADD_SUM0(ps_2, ps_1, ps_2, ps_1, ps_0)
            fneg     ps_0, ps_2
            stfs     ps_0, 0x30(outMtx)

            psq_l    ps_2, 0x38(node), 0, 0
            psq_l    ps_0, 0x50(node), 0, 0
            psq_l    ps_1, 0x40(node), 1, 0
            ps_mul   ps_2, ps_2, ps_0
            psq_l    ps_0, 0x58(node), 1, 0
            PS_DOT_MADD_SUM0(ps_2, ps_1, ps_2, ps_1, ps_0)
            fneg     ps_0, ps_2
            stfs     ps_0, 0x34(outMtx)

            psq_l    ps_2, 0x38(node), 0, 0
            psq_l    ps_0, 0x5c(node), 0, 0
            psq_l    ps_1, 0x40(node), 1, 0
            ps_mul   ps_2, ps_2, ps_0
            psq_l    ps_0, 0x64(node), 1, 0
            PS_DOT_MADD_SUM0(ps_2, ps_1, ps_2, ps_1, ps_0)
            fneg     ps_0, ps_2
            stfs     ps_0, 0x38(outMtx)
        }
#endif // clang-format on
    } else {
        (*m)[3][0] = -n->pos.x;
        (*m)[3][1] = -n->pos.y;
        (*m)[3][2] = -n->pos.z;
    }
    (*m)[3][3] = kMtxHomogeneousOne;

    if (n->flags & COLLISION_NODE_FLAG_SCALED) {
        f32 invScale[3];

        invScale[0] = kMtxHomogeneousOne / n->scale.x;
        invScale[1] = kMtxHomogeneousOne / n->scale.y;
        invScale[2] = kMtxHomogeneousOne / n->scale.z;
        fn_80140174(outMtx, invScale);
    }
}

/**
 * @note Address: 0x8012A190
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * A 3rd sibling of
 * game/BuildNodeWorldToLocalMtx.c/game/BuildNodeLocalToWorldMtx.c, sitting
 * address-contiguous between them - builds a `CollisionNode`'s own
 * local-to-world Mtx44 the same way game/BuildNodeLocalToWorldMtx.c does
 * (orientation basis rows copied straight across, translation row is `pos`
 * directly, same `fn_80140120(outMtx, &node->scale)` tail-call when
 * COLLISION_NODE_FLAG_SCALED is set), except `basisRow0` is negated before
 * being copied into row 0 - a mirrored/reflected variant of the forward
 * transform. Real function name unconfirmed.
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

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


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

#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/CollisionNode.h"
#include "game/ActorManager.h"
#include "game/fn_80011BA8.h"
#include "game/fn_800CA24C.h"
#include "game/fn_800C98EC.h"

extern f32 lbl_8029CAD4; /* 0.0f */
extern f32 lbl_8029CAE0; /* -FLT_MAX, "no candidate yet" sentinel */
extern f32 lbl_8029CAE4; /* 1.0f, TestVerticalProbeVsCollisionNode's own threshold constant -
                           * same global already used for this exact purpose at this function's
                           * own real callers (see game/UpdateSwingCorridorMovementState.c) */
extern f32 lbl_8029CAF0; /* 0.25f */

/* Not independently landed - real signatures inferred purely from THIS
 * function's own real disasm at each call site (ground-truth cross-check,
 * not m2c guesses). All 4 take `g_actorManager->field0x1C` (the "collision/
 * ground-probe context object", see include/game/ActorManager.h's own
 * comment on that field, which already lists this same family of callees) as
 * their first argument. */
extern s32 fn_800CAEE0(void *ctx, void *candidate, Vec *ptA, Vec *ptB, f32 *outDist);
extern s32 fn_800CB750(void *ctx, void *candidate, Vec *ptA, f32 *outVal);
/* 3rd arg is a genuine register-resident float (`f1`), loaded from
 * `obj->0x80` at EVERY path leading to this call (both the `fn_800CA24C`-
 * miss bypass and every fall-through of the block above it converge at the
 * same real PC right before this call) - not visible from the 2 GPR args
 * alone. */
extern CollisionNode *fn_800B6FE0(void *actor, Vec *pos, f32 arg2);
/* Opaque output struct - only 4 fields at offsets 0x1c/0x24/0x2c/0x30 are
 * ever read by this function; kept as a raw scratch buffer + offset casts
 * (real field layout unconfirmed, callee itself still unclaimed). Return
 * value is a 3-bit result mask (0x1/0x2/0x4). */
extern s32 fn_800B0384(void *outBuf);
/* Real landed 5-arg signature (game/TestVerticalProbeVsCollisionNode.c) -
 * NOT the stray 7-arg local extern some other callers in this cluster
 * carry (those extra 2 "z, x" args are a leftover port artifact, dead at
 * their own call sites; this file's own call site never materializes
 * them at all, confirming the real signature is 5 args). */
extern s32 TestVerticalProbeVsCollisionNode(void *node, void *self, f32 *pos, f32 *out, f32 threshold);

/**
 * @note Address: 0x80011BA8
 * @note Size: 0x228
 * @note Match: 84.99%
 *
 * Real signature derived from its own richest caller
 * (game/UpdateHoleCompletionMovementState.c) - see include/game/fn_80011BA8.h's own comment.
 *
 * A ground/ledge-probe classifier: tries a handful of already-existing
 * (still-unclaimed) search helpers against `g_actorManager->field0x1C`'s
 * collision context, then walks the `CollisionNode` result list returned
 * by `fn_800B6FE0` looking for the highest-Y steppable node
 * (`TestVerticalProbeVsCollisionNode`'s own `out[1]`), then runs one more
 * search (`fn_800B0384`) whose 3-bit result mask can either return `1`
 * immediately (a hard "hazard" classification) or feed 2 more
 * best-so-far updates. The whole thing funnels into a single running
 * `best` (highest Y value seen) plus `code` (the classification to
 * return), gated at the very end by whether `actor`'s own Y sits in the
 * half-open `[best, best + lbl_8029CAF0)` band - i.e. `code` is only
 * actually returned when `best` is a close, slightly-above match for the
 * actor's current Y; otherwise the whole search reports "no match" (-1).
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/fn_80011BA8.s / the retail DOL directly).
 */
s32 fn_80011BA8(void *actor, void *obj, void **hitOut) {
    Vec *actorPos = (Vec *) ((u8 *) actor + 0x38);
    Vec localPos = *actorPos;
    f32 best = lbl_8029CAE0;
    s32 code = -1;
    void *candidate;
    CollisionNode *node;
    u8 sp24[0x34];
    s32 bits;

    candidate = (void *) fn_800CA24C(g_actorManager->field0x1C, (Vec *) ((u8 *) obj + 0xec), actorPos);
    if (candidate != NULL) {
        void *hit = fn_800C98EC(g_actorManager->field0x1C, candidate, actorPos, NULL);
        if (hit != NULL && *(f32 *) ((u8 *) hit + 4) < lbl_8029CAD4) {
            code = 5;
        } else {
            f32 tmp;
            if (fn_800CAEE0(g_actorManager->field0x1C, candidate, (Vec *) ((u8 *) obj + 0xec), actorPos, &tmp) != 0) {
                best = tmp;
                code = 0;
            } else if (fn_800CB750(g_actorManager->field0x1C, candidate, actorPos, &best) != 0) {
                code = 0;
            }
        }
    }

    node = fn_800B6FE0(actor, &localPos, *(f32 *) ((u8 *) obj + 0x80));

    for (; node != NULL; node = node->resultNext) {
        if (node->flags & COLLISION_NODE_FLAG_STEPPABLE) {
            f32 out[3];
            if (TestVerticalProbeVsCollisionNode(node, actor, (f32 *) &localPos, out, lbl_8029CAE4) != 0) {
                if (best < out[1]) {
                    if (hitOut != NULL) {
                        *hitOut = node;
                    }
                    best = out[1];
                    code = 3;
                }
            }
        }
    }

    bits = fn_800B0384(sp24);

    if (bits & 1) {
        f32 v = *(f32 *) (sp24 + 0x24);
        if (best < v) {
            best = v;
            code = 1;
        }
    }

    if (bits & 2) {
        f32 a = *(f32 *) ((u8 *) obj + 0xf0);
        f32 b = *(f32 *) (sp24 + 0x1c);
        if (a >= b) {
            return 1;
        }
    }

    if (bits & 4) {
        f32 v = *(f32 *) (sp24 + 0x2c);
        if (best < v) {
            best = v;
            {
                void *ptr = *(void **) (sp24 + 0x30);
                if (*(u32 *) ((u8 *) ptr + 0x10) & 0x1000) {
                    code = 4;
                } else {
                    code = 2;
                }
            }
        }
    }

    if (actorPos->y <= best && actorPos->y + lbl_8029CAF0 > best) {
        return code;
    }

    return -1;
}

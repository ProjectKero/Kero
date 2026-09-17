#ifndef GAME_FN_800C9F34
#define GAME_FN_800C9F34

#include <dolphin/types.h>
#include "dolphin/vec.h"
#include "game/GroundProbeTreeNode.h"

/* Real signature confirmed via ground-truth disasm: `arg0` is really an
 * array of 8 GroundProbeTreeNode pointers (the top-level "row" of the
 * tree) - the recursive call at this function's own deepest hand-unrolled
 * level passes a just-found NODE itself as the next call's `arg0`, which
 * only type-checks because `children` sits at a node's own base address
 * (offset 0), so `(GroundProbeTreeNode **) node` and `node->children` are
 * the same address. `outFlag` keeps its original `s32 *` ABI type to
 * match the already-100%-matched game/CheckAabbOverlap.c/fn_800CA24C's own
 * `s32 outFlag` local (this project's "header type = caller's width, not
 * callee's narrow storage" convention) - the real runtime use of that
 * slot is as a singly-linked result-LIST HEAD, not a flag: matching leaf
 * nodes get pushed onto it via their own `next` field, and
 * game/UpdateGroundLedgeProbeMovementState.c's own already-landed doc
 * comment independently confirms this (fn_800CA24C's return value is
 * reused directly as fn_800C98EC's own list-to-walk `arg1`). */
void fn_800C9F34(GroundProbeTreeNode **arg0, Vec *box, s32 *outFlag);

#endif

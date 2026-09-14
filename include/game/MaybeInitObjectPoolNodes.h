#ifndef _GAME_MAYBEINITOBJECTPOOLNODES
#define _GAME_MAYBEINITOBJECTPOOLNODES

#include <dolphin/types.h>
#include "game/ActorManager.h"

/* Real 3-arg signature confirmed via direct disasm (0x800A14D4-0x800A150C).
 * `actorManager` (r3) is a genuine dead first argument - never read, the
 * function's very first instruction is `mr r3, r4` (discarding it) - kept
 * here only because it's really passed by every known caller, same class
 * of dead-arg convention as game/SetConfigStateWord.c's own documented
 * case. Paired with MaybeReleaseObjectPoolNodes (game/
 * MaybeReleaseObjectPoolNodes.h) - every known caller of this function
 * passes the SAME `node` pointer (a state's own `ctx+offset` pool-node
 * substruct) that its state's own exit routine later passes to
 * MaybeReleaseObjectPoolNodes, e.g. game/ShopState.c's
 * `MaybeInitObjectPoolNodes(g_actorManager, ctx + 0x334, 2)` /
 * `MaybeReleaseObjectPoolNodes(g_actorManager, ctx + 0x334)` pairing. */
s32 MaybeInitObjectPoolNodes(ActorManager *actorManager, void *node, s32 count);

#endif

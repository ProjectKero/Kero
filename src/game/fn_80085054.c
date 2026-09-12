#include <dolphin/types.h>
#include <stdlib.h>
#include "game/GameState.h"

extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own declaration */
extern void *g_currentSaveSlot;
extern u8 *lbl_8029C040; /* "who just leveled up an unlock" descriptor, real shape unconfirmed - see game/ResultsStateExit.c's own comment */
extern u8 lbl_80169560[]; /* 2-byte-stride lookup table, real size/shape unconfirmed */

/* fn_800850D0 (game/sweep/sweep_800850D0.c) is qsort's comparator here -
 * real 2-arg signature already confirmed there. */
extern s32 fn_800850D0(const void *elem1, const void *elem2);

/**
 * @note Address: 0x80085054
 * @note Size: 0x7C
 * @note Match: 55%
 *
 * First-time decompile of a previously fully-unclaimed gap. Sorts
 * `g_levelTransitionParams`'s own +0x4 array (element count at +0x2,
 * stride 0x24, real element type unconfirmed - matches the same
 * +0x4/0x90-byte region ActorEventHandlerCluster_8002A358.c's own
 * `memset(g_levelTransitionParams + 4, 0, 0x90)` clears) via
 * fn_800850D0. Then looks up a 2-byte {icon?, name?} pair from
 * `lbl_80169560`, indexed by `lbl_8029C040[5 + g_currentSaveSlot's own
 * +0x41 byte * 2] * 2`, and stores it into `g_levelTransitionParams`'s
 * own +0x94/+0x95 bytes (the same result bytes
 * ActorEventHandlerCluster_8002A358.c's own switch sets directly).
 * Real struct/field names and function name unconfirmed; no caller
 * found yet.
 *
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check. 14/31 real word diffs: retail computes `lbl_8029C040 +
 * 5` into its own register once and reaches the +2*idx element via
 * indexed addressing off that adjusted base, while this compiles to a
 * single combined `5 + idx*2` offset (indexed add, then a separate
 * +5-folded-in displacement load) instead - the same add-then-
 * displacement-vs-offset-then-indexed register/instruction-selection
 * tie this project documents elsewhere. Tried extracting `lbl_8029C040
 * + 5` into its own separately-named local (the technique that closes
 * this tie elsewhere) - MWCC's -O4 optimizer produced byte-identical
 * output regardless. Not chased further.
 */
void fn_80085054(void) {
    u8 idx;
    u8 *entry;

    qsort(g_levelTransitionParams + 4, g_levelTransitionParams[2], 0x24, (_compare_function) fn_800850D0);

    idx = lbl_8029C040[5 + *((u8 *) g_currentSaveSlot + 0x41) * 2];
    entry = &lbl_80169560[idx * 2];
    g_levelTransitionParams[0x94] = entry[0];
    g_levelTransitionParams[0x95] = entry[1];
}

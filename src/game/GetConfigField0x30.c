#include <dolphin/types.h>
#include "game/CardWorkerState.h"

/**
 * @note Address: 0x800AF1C4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Trivial getter for g_cardWorkerState's own `result` field (+0x30) -
 * the cached result of the last completed card-worker job (a raw
 * dolphin/card.h CARD_RESULT_* code, or -1 while a job is still
 * outstanding). One of a small cluster of pure getters (no argument
 * used) into this same struct (see this file's siblings
 * GetConfigField0x44.c/GetConfigFields0x38To0x64.c). Has real bl callers
 * throughout the save-screen state-handler cluster (game/fn_8009D238.c
 * and many more - grep this project for MaybeGetConfigField0x30), each
 * polling for job completion to pick their own next sub-state. See
 * include/game/CardWorkerState.h for the full struct writeup.
 */
s32 MaybeGetConfigField0x30(void) { // FIXME: update name, no longer maybe
    return g_cardWorkerState.result;
}

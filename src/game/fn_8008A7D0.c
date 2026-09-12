#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/AllocActorSlot.h"

extern s32 g_actorManager;

/**
 * @note Address: 0x8008A7D0
 * @note Size: 0x70
 *
 * First-time decompile of a previously fully-unclaimed gap. Address-
 * contiguous sibling of the already-landed game/fn_8008A758.c (same
 * `g_levelData+0x2A8` 4-slot per-player pointer array) - a lazy
 * get-or-create accessor: if `g_levelData->0x2A8`'s `idx`'th slot is
 * NULL, allocates a new actor slot from `g_actorManager->0x48`'s pool,
 * stores it into that slot, sets the new actor's own +0x16 kind byte
 * to 5, and zeroes its own +0x68/+0x6C/+0x70/+0x74 fields. Either way,
 * returns the (now valid) slot value - both paths naturally leave the
 * actor pointer live in the same register, the same "leftover live
 * register at return" idiom this project has confirmed elsewhere. No
 * caller found yet; real struct/field/function names unconfirmed.
 *
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check (same 112-byte length). 8/28 real word diffs: retail
 * computes `g_levelData + idx*4` into its own register at each of the
 * 2 use sites (read and write) and addresses +0x2A8 off that via plain
 * displacement loads/stores, while this compiles to a single combined
 * `idx*4+0x2A8` offset used via indexed (lwzx/stwx) addressing instead
 * - the same class of add-then-displacement-vs-offset-then-indexed
 * register/instruction-selection tie this project documents elsewhere
 * (e.g. game/MaybeShowSaveScreenMessage.c). Tried extracting the base
 * pointer into its own separately-named local (the technique that
 * closes this tie elsewhere) both shared and duplicated across the 2
 * use sites - MWCC's -O4 optimizer produced the exact same indexed-
 * addressing output regardless, or a genuinely shorter/wrong-shaped
 * 104-byte result when the base was cached across the `AllocActorSlot`
 * call. Not chased further.
 */
void *fn_8008A7D0(s32 idx) {
    void *actor = *(void **) ((u8 *) g_levelData + idx * 4 + 0x2A8);

    if (actor == NULL) {
        actor = AllocActorSlot(*(void **) ((u8 *) g_actorManager + 0x48));
        *(void **) ((u8 *) g_levelData + idx * 4 + 0x2A8) = actor;
        *(u8 *) ((u8 *) actor + 0x16) = 5;
        *(s32 *) ((u8 *) actor + 0x74) = 0;
        *(s32 *) ((u8 *) actor + 0x70) = 0;
        *(s32 *) ((u8 *) actor + 0x6C) = 0;
        *(s32 *) ((u8 *) actor + 0x68) = 0;
    }
    return actor;
}

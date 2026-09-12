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
 * TRUE 100% (was NonMatching: 8/28 real word diffs - retail computes
 * `g_levelData + idx*4` into its own register at each of the 2 use
 * sites (read and write) and addresses +0x2A8 off that via plain
 * displacement loads/stores, while this compiled to a single combined
 * `idx*4+0x2A8` offset used via indexed (lwzx/stwx) addressing
 * instead). Closed via permuter: a register-allocation perturbation
 * with NO confirmed basis in retail's real source - the first
 * (read-site) `g_levelData + idx*4` computation is routed through a
 * tiny identity `inline` helper (`return arg0;`), and the 2nd
 * (write-site) use gets its own named `base` local instead of an
 * inline expression; inside the `if`, `base` is then reused (re-
 * pointed at `actor`) for the +0x16/+0x74/+0x70/+0x68 stores, while
 * the +0x6C store keeps addressing off `actor` directly - the same
 * store order and same addresses, just split across 2 differently-
 * scoped local pointers instead of 1. Verified byte-for-byte identical
 * to retail via elfutil.py rawdiff after a real
 * `ninja build/GKREB2/main.dol` rebuild.
 */

/* Permuter-found register-allocation perturbation (see doc comment
 * above) - not confirmed to reflect retail's real source shape. */
static inline u8 *PermIdentity(u8 *arg0) {
    return arg0;
}

void *fn_8008A7D0(s32 idx) {
    void *actor = *(void **) (PermIdentity((u8 *) g_levelData + idx * 4) + 0x2A8);
    u8 *base;

    if (actor == NULL) {
        actor = AllocActorSlot(*(void **) ((u8 *) g_actorManager + 0x48));
        base = (u8 *) g_levelData + idx * 4;
        *(void **) (base + 0x2A8) = actor;
        base = (u8 *) actor;
        *(u8 *) (base + 0x16) = 5;
        *(s32 *) (base + 0x74) = 0;
        *(s32 *) (base + 0x70) = 0;
        *(s32 *) ((u8 *) actor + 0x6C) = 0;
        *(s32 *) (base + 0x68) = 0;
    }
    return actor;
}

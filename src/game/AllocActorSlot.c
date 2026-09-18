#include <dolphin/types.h>
#include <string.h>
#include "game/Actor.h"

extern f32 kOne;
extern f32 kZero;

/**
 * @note Address: 0x8012CB5C
 * @note Size: 0xD4
 * @note Match: 96.23% (fuzzy)
 *
 * The fixed-size actor pool's own raw slot allocator - what
 * game/AllocActor.c's `AllocActor` calls (via g_actorManager+0x48) to get
 * a fresh, zeroed `Actor` (game/Actor.h, 0x80 bytes) slot. `pool` layout:
 * +0x4 = capacity, +0x8 = high-water mark (slots ever bump-allocated),
 * +0xC = free-list head (freed slots relink via their OWN
 * `Actor.freeListNext` at +0x1C, a different field from
 * `Actor.poolBackLink` at +0xC below), slots start at `pool+0x10` with
 * stride 0x80. Tries the free list first; only bump-allocates a
 * brand-new slot (advancing the high-water mark) once the free list is
 * empty, and only up to `capacity`. On success, zeroes the whole slot
 * then sets: `subtype` to a 0xFF sentinel (the same byte `AllocActor`
 * later clears to 0 for types 5/6/8 - types that DON'T reach that code
 * leave this raw 0xFF sentinel in place), a default IDENTITY 3x3 `rot`
 * matrix (diagonal = kOne, off-diagonal = kZero), a default (1,1,1)
 * `scaleX/Y/Z`, and `poolBackLink` = `pool` itself. Confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_8012CB5C_text.s).
 *
 * 2/54 words differ (was 21/55): fixed the bump-allocate path's
 * register/scheduling gap by computing `slot` (the `slwi`+`addi`) BEFORE
 * incrementing the high-water mark, not after; and fixed the identity-
 * matrix `kOne`/`kZero` register mapping by loading `one = kOne` first
 * (declaration order `zero, one` also mattered - both together were
 * needed to land the right physical register for each). Remaining gap
 * is a pure instruction-scheduling tie: retail schedules the `kOne`
 * float load right after computing the 0xFF sentinel constant (still
 * before storing it), this compile always hoists that same load one
 * slot earlier (right after the `memset` call, before the sentinel
 * constant is even computed) - tried splitting the sentinel into its
 * own local, computing it before/after `one = kOne` in every order
 * (swapping to sentinel-first actively regresses to 13 diffs, worse -
 * confirms it's not a simple swap), and 2 separate decomp-permuter
 * randomization runs (an original short 180s pass, and a fresh
 * ~4300-iteration/300s run with real GC/2.7 flags for this near-100%
 * hunt pass) - neither found anything below the current score. Not
 * chased further. RE-RAN 2026-09-06 for ~30,200 iterations (testing for
 * the false-negative-short-run pattern found elsewhere this session) -
 * best score never left the base; reconfirms this is a genuine
 * plateau.
 */
Actor *AllocActorSlot(void *pool) {
    u8 *p = (u8 *) pool;
    Actor *slot = NULL;
    Actor *freed = *(Actor **) (p + 0xC);

    if (freed != NULL) {
        slot = freed;
        *(void **) (p + 0xC) = freed->freeListNext;
    } else {
        s32 highWater = *(s32 *) (p + 8);
        if (highWater < *(s32 *) (p + 4)) {
            slot = (Actor *) (p + (highWater << 7) + 0x10);
            *(s32 *) (p + 8) = highWater + 1;
        }
    }

    if (slot != NULL) {
        f32 zero, one;

        memset(slot, 0, 0x80);
        one = kOne;
        slot->subtype = 0xFF;
        zero = kZero;
        slot->scaleX = one;
        slot->scaleY = one;
        slot->scaleZ = one;
        slot->rot[0][0] = one;
        slot->rot[0][1] = zero;
        slot->rot[0][2] = zero;
        slot->rot[1][0] = zero;
        slot->rot[1][1] = one;
        slot->rot[1][2] = zero;
        slot->rot[2][0] = zero;
        slot->rot[2][1] = zero;
        slot->rot[2][2] = one;
        slot->poolBackLink = pool;
    }

    return slot;
}

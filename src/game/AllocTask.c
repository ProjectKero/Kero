#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/Mtx44Identity.h"
#include "game/ResetResourceSlotToUnloaded.h"
#include "game/fn_80136408.h"

extern void *lbl_8029C888;
extern const f32 lbl_8029FDF8;

/**
 * @note Address: 0x80136270
 * @note Size: 0x198
 * @note Match: 85.74% (fuzzy)
 *
 * The scheduler's generic task allocator+registrar. `lbl_8029C888` is a
 * task-manager global: +0x40 holds the max slot count, and a
 * pointer-array of that many task-object slots starts right after at
 * +0x44. Scans that array for the first NULL (free) slot; if the
 * manager is uninitialized, has zero slots, or every slot is taken,
 * returns NULL without allocating anything.
 *
 * On finding a free slot, allocates a `count`-element, `stride`-byte-
 * stride body via GameHeapAlloc(count*stride + 0x110) and zeroes it,
 * then sets +0x4 = -1 (a fresh-object sentinel), +0x10 = `tick` (the
 * per-frame callback - see game/CreateFadeTask.c's own real call for a
 * confirmed real tick function), +0x14 = `userData`. If `initVec` is
 * non-NULL, its first 3 words are copied into the body at +0x88/0x8C/
 * 0x90 AND duplicated at +0x7C/0x80/0x84 (looks like a "current" +
 * "previous"/"target" pair for a 3-float value, e.g. a position -
 * exact role unconfirmed, only ever called with NULL so far). Always
 * stores `count` at +0xE and `stride` at +0x1A; only when `stride` is
 * EXACTLY 0x70 does it also default-initialize a `count`-element array
 * of floats (stride 0x70, based at +0x110 - i.e. right after the
 * header) to the constant lbl_8029FDF8 via a plain `for` loop that MWCC
 * itself auto-unrolls by 8 (see the UPDATE below - this now reproduces
 * retail's real unrolled+remainder shape exactly). Finishes with
 * Mtx44Identity(body + 0xA0) (real name/signature confirmed - it
 * writes a 4x4 identity matrix, see game/Mtx44Identity.c) before
 * storing the body pointer (or
 * NULL, on allocation failure) into the claimed slot and returning
 * whatever ended up there. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_80136160_text.s). Called from
 * game/CreateFadeTask.c (now byte-exact against this function's real
 * name/signature).
 *
 * UPDATE 2026-09-05: closed the structural half of the previously-
 * documented 101/127-word gap. 3 real fixes, found via tools/elfutil.py
 * raw_symbol_bytes/disasm on the real retail object (not just
 * fuzzy_match_percent):
 * (1) The `lbl_8029FDF8` extern was missing `const` - a bare (non-const)
 * extern read of a global float inside the fill loop's body doesn't get
 * hoisted the way retail's real read does, so every one of the 8
 * unrolled `stfs` stores in the main loop (and the remainder loop's own
 * store) independently reloaded it via its own `lfs f0,0(0)`, inflating
 * the loop's real size. Retail's real fill loop IS MWCC's own automatic
 * "unroll a runtime-count ascending for-loop by 8 + 1-at-a-time
 * remainder" transform (same class as game/SongBankTable.c's
 * MaybeInitSongBankTable, and a different idiom from game/MTRandom.c's
 * `for(count=N;--count;)` trick, which is for a compile-time-constant
 * trip count) - `const`-qualifying the extern was the only change
 * needed for MWCC to load the constant once per loop (matching retail
 * exactly) instead of once per store.
 * (2) Restructured from "collect the manager-null/no-free-slot cases
 * into 2 separate early `return NULL;`, do the alloc work after the
 * scan loop with an explicit `if (index < maxSlots)` guard" into a
 * single trailing `return NULL;` with the ENTIRE allocation block moved
 * inline into the scan loop's own `if (slots[index] == NULL)` body,
 * ending in a direct `return slots[index];`. This matches retail's real
 * control-flow topology exactly: retail's free-slot scan is a genuine
 * `mtctr`/`bdnz` counted loop with NO separate post-loop
 * "did we find one" comparison at all - the "found" path falls straight
 * from the loop's own `if` into the alloc code (physically the
 * fallthrough of "slot occupied, continue scanning" NOT being taken),
 * and the "exhausted every slot" path falls through the loop's `bdnz`
 * directly into the same `li r3,0` the manager-null case also shares.
 * Both `if (manager == NULL) return NULL;`-style early-outs had to
 * become nested `if`s for this shared tail to reappear.
 * Combined, raw_bytes_match's overall LENGTH is now byte-IDENTICAL to
 * retail (408/408 bytes, was 452) and every remaining instruction is at
 * the exact same address as retail's real disasm, same mnemonics, same
 * branch targets - confirmed via a direct side-by-side disasm dump, not
 * just the diff count. The remaining 85/102 raw_bytes_match word-diffs
 * are a pure register-NUMBERING permutation, not a structural gap: e.g.
 * retail assigns `count` to r29 and the final `body` pointer to r27,
 * this version assigns them r27/r29 (swapped), and `stride`/the
 * alloc-size temp are similarly swapped (r26/r28 vs r28/r26) - same
 * roles, same live ranges, different specific saved-register numbers.
 * Tried and found no effect: reordering the `maxSlots`/`slots`/`index`
 * local declarations, and hoisting `body`'s declaration to function
 * scope instead of the innermost `if` block. Not chased further -
 * parameter order can't be permuted (fixed by the real call sites), and
 * every declaration-order variant tried gave identical or worse codegen.
 */
void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride) {
    void *manager = lbl_8029C888;
    s32 maxSlots;
    void **slots;
    s32 index;

    if (manager != NULL) {
        maxSlots = *(s32 *) ((u8 *) manager + 0x40);
        slots = (void **) ((u8 *) manager + 0x44);

        for (index = 0; index < maxSlots; index++) {
            if (slots[index] == NULL) {
                void *body = GameHeapAlloc(count * stride + 0x110);

                if (body != NULL) {
                    memset(body, 0, count * stride + 0x110);
                    *(s32 *) ((u8 *) body + 0x4) = -1;
                    *(s32 (**)(void *, f32)) ((u8 *) body + 0x10) = tick;
                    *(s32 *) ((u8 *) body + 0x14) = userData;

                    if (initVec != NULL) {
                        s32 *src = (s32 *) initVec;
                        s32 *dst = (s32 *) ((u8 *) body + 0x88);

                        dst[0] = src[0];
                        dst[1] = src[1];
                        dst[2] = src[2];
                        *(s32 *) ((u8 *) body + 0x7C) = dst[0];
                        *(s32 *) ((u8 *) body + 0x80) = dst[1];
                        *(s32 *) ((u8 *) body + 0x84) = dst[2];
                    }

                    *(u16 *) ((u8 *) body + 0xE) = (u16) count;
                    *(u16 *) ((u8 *) body + 0x1A) = (u16) stride;

                    if (stride == 0x70) {
                        s32 i;
                        for (i = 0; i < count; i++) {
                            *(f32 *) ((u8 *) body + 0x110 + i * 0x70) = lbl_8029FDF8;
                        }
                    }

                    Mtx44Identity((f32 (*)[4]) ((u8 *) body + 0xA0));
                }
                slots[index] = body;

                return slots[index];
            }
        }
    }

    return NULL;
}

/**
 * @note Address: 0x80136408
 * @note Size: 0xB0
 * @note Match: 95.68% (fuzzy)
 *
 * Task-manager teardown counterpart to AllocTask above: for each of
 * the manager's own `maxSlots` task-object slots (the same +0x44
 * pointer array AllocTask allocates into), frees any non-NULL slot via
 * GameHeapFree and clears it to NULL. Then, for each of the manager's
 * own 8 fixed "current task" fields at +0x20..+0x3C (see
 * game/AllocTaskManager.c's own doc comment) - confirmed here to
 * genuinely be resource-slot pointers, not plain IDs, since they're
 * passed directly to ResetResourceSlotToUnloaded - resets any non-NULL
 * one and clears it to NULL. No-op if the manager (lbl_8029C888) is
 * NULL.
 *
 * Only confirmed caller: game/Scene.c (scene teardown sequence).
 */
void fn_80136408(void) {
    void *manager = lbl_8029C888;

    if (manager != NULL) {
        s32 i;

        for (i = 0; i < *(s32 *) ((u8 *) manager + 0x40); i++) {
            void **slot = (void **) ((u8 *) manager + 0x44 + i * 4);

            if (*slot != NULL) {
                GameHeapFree(*slot);
                *slot = NULL;
            }
        }

        for (i = 0; i < 8; i++) {
            void **slot = (void **) ((u8 *) manager + 0x20 + i * 4);

            if (*slot != NULL) {
                ResetResourceSlotToUnloaded((s32 *) *slot);
                *slot = NULL;
            }
        }
    }
}

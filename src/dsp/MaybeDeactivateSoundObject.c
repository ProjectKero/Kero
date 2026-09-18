#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeDeactivateSoundObject.h"
#include "game/MaybeReleaseSoundObject.h"
#include "game/fn_80113148.h"

/* Same sound-object record/list layout as dsp/MaybeAllocateSoundObject.c's
 * own header comment (+0x0/+0x4 active/pending-list next/prev, +0x8 state
 * byte, +0x9 own pool-slot index). Both functions here share one identical
 * inlined "resolve a handle to its owning record" search (duplicated in
 * retail, not a real shared subroutine - confirmed via disasm, no `bl`):
 * walk the active list (lbl_8029C5A4) comparing node->0xC against the
 * caller's handle with its own top bit masked off; if exhausted, walk the
 * pending list (lbl_8029C5A0) the same way. The found node's own +0x9
 * slot-index byte is OR'd with the caller's ORIGINAL (unmasked) handle's
 * top bit to form the resolved "slot | pendingFlag" result - a `-1`
 * sentinel if not found in either list. Callers then branch on that top
 * bit: clear -> the record is truly live at that slot, safe to mutate
 * in-place; set -> only a "staged" write into the +0xED0-0xEDA pending-
 * param area (applied later once the record actually activates) is safe.
 *
 * +0xE64/+0xE68/+0xE6C are per-record freelist-style node-pool heads
 * (dsp/fn_80105FEC.c/dsp/fn_80104F48.c's own fields); fn_80113148 runs a
 * per-node cleanup callback (its own node's +0x8 field) while walking
 * them, and afterward each of the 3 sublists is spliced whole onto the
 * front of the global lbl_8029C594 freelist (same field dsp/fn_80105FEC.c
 * and dsp/fn_80104F48.c drain from) - recycling the record's own note
 * nodes back into the shared pool once it stops needing them.
 */
extern void *lbl_8029C5A0;
extern void *lbl_8029C5A4;
extern void *lbl_8029C594;
extern void *lbl_8029C59C;
extern u8 lbl_80271530[0x1868 * 16];

/* Splices the node list at `obj`'s own +0xE64/+0xE68/+0xE6C field onto the
 * front of the global lbl_8029C594 freelist, then clears that field. Each
 * node's own +0x0/+0x4 are next/prev links, matching the object record's
 * own list-link convention. Retail duplicates this 3x per caller inline
 * (confirmed via disasm - no shared `bl`), so it's reproduced here as a
 * macro rather than a real function to match that shape exactly. */
#define MAYBE_SPLICE_FREELIST_594(obj, fieldOffset)                          \
    do {                                                                     \
        void *_tail = M2C_FIELD((u8 *) (obj) + (fieldOffset), void **, 0x0); \
        if (_tail != NULL) {                                                 \
            while (M2C_FIELD(_tail, void **, 0x0) != NULL) {                 \
                _tail = M2C_FIELD(_tail, void **, 0x0);                      \
            }                                                                \
            if (lbl_8029C594 != NULL) {                                      \
                M2C_FIELD(_tail, void **, 0x0) = lbl_8029C594;               \
                M2C_FIELD(lbl_8029C594, void **, 0x4) = _tail;               \
            }                                                                \
            lbl_8029C594 = M2C_FIELD((u8 *) (obj) + (fieldOffset), void **, 0x0); \
            M2C_FIELD((u8 *) (obj) + (fieldOffset), void **, 0x0) = NULL;    \
        }                                                                    \
    } while (0)

/**
 * @note Address: 0x801037A8
 * @note Size: 0x27C
 * @note Match: 92.91% (fuzzy)
 *
 * If `handle` resolves to a record currently on the active list (state 1),
 * unlinks it and moves it onto the pending list (state 2) - the reverse
 * direction of dsp/MoveSoundObjectToPendingList.c's own unlink/push
 * pair - then runs fn_80113148 over and recycles the record's own
 * +0xE64/+0xE68/+0xE6C node sublists onto the global lbl_8029C594
 * freelist. If `handle` only resolves to a still-allocated (state != 0)
 * record via the "staged" path, just marks bit 0x8 of its own +0xEDA
 * pending-flags byte (a "deactivate pending" flag applied once the record
 * actually activates).
 *
 * NonMatching, 91/166 instructions match. Coordinator re-review (objdiff-cli)
 * caught a real bug in an earlier pass: the +0xE64/+0xE68 drain loop's own
 * counter was declared `s32 i`, compiling to a signed `cmpwi` where
 * retail's real counter is unsigned (`cmplwi`) - fixed by declaring it
 * `u32`, confirmed via disasm (retail never sign-extends or otherwise
 * treats this counter as signed). Search loop and unlink/push logic match
 * retail's control flow and field accesses one-for-one otherwise (cross-
 * checked instruction-by-instruction against ground-truth disasm). The
 * remaining residual is register allocation plus retail materializing a
 * couple of the record's own field addresses in a different order than
 * this compile - tried removing the cached `prev` local entirely (read
 * every field fresh via M2C_FIELD) and pre-staging the push's 0/2
 * constants together like retail's own "li r30,0; li r0,2" pairing,
 * neither changed the generated code. Ran a real (non-cosmetic) decomp-
 * permuter pass, ~15k iterations: best score found was 890 (not 0),
 * confirming this is a genuine register/instruction-scheduling residual,
 * not a further logic bug - not chased past that given this file's scope.
 */
void MaybeDeactivateSoundObject(s32 handle) {
    void *node = lbl_8029C5A4;
    u32 result;

    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    result = 0xFFFFFFFFu;

found:
    if (result == 0xFFFFFFFFu) {
        return;
    }

    if (!(result & 0x80000000)) {
        void *obj = &lbl_80271530[result * 0x1868];

        if (M2C_FIELD(obj, u8 *, 0x8) == 1) {
            void **prev = M2C_FIELD(obj, void **, 0x4);
            u32 i;
            void *n;

            if (prev != NULL) {
                *prev = M2C_FIELD(obj, void **, 0x0);
            } else {
                lbl_8029C5A4 = M2C_FIELD(obj, void **, 0x0);
            }
            if (M2C_FIELD(obj, void **, 0x0) != NULL) {
                M2C_FIELD(M2C_FIELD(obj, void **, 0x0), void **, 0x4) = M2C_FIELD(obj, void **, 0x4);
            }

            {
                void *pendingHead = lbl_8029C5A0;
                M2C_FIELD(obj, void **, 0x0) = pendingHead;
                if (pendingHead != NULL) {
                    M2C_FIELD(lbl_8029C5A0, void **, 0x4) = obj;
                }
            }
            M2C_FIELD(obj, void **, 0x4) = NULL;
            lbl_8029C5A0 = obj;
            M2C_FIELD(obj, u8 *, 0x8) = 2;

            for (i = 0; i < 2; i++) {
                void *sub = (u8 *) obj + i * 4;
                n = M2C_FIELD(sub, void **, 0xE64);
                while (n != NULL) {
                    fn_80113148(M2C_FIELD(n, s32 *, 0x8));
                    n = M2C_FIELD(n, void **, 0x0);
                }
            }
            n = M2C_FIELD(obj, void **, 0xE6C);
            while (n != NULL) {
                fn_80113148(M2C_FIELD(n, s32 *, 0x8));
                n = M2C_FIELD(n, void **, 0x0);
            }

            MAYBE_SPLICE_FREELIST_594(obj, 0xE64);
            MAYBE_SPLICE_FREELIST_594(obj, 0xE68);
            MAYBE_SPLICE_FREELIST_594(obj, 0xE6C);
        }
    } else {
        void *obj = &lbl_80271530[(result & 0x7FFFFFFF) * 0x1868];

        if (M2C_FIELD(obj, u8 *, 0x8) != 0) {
            M2C_FIELD(obj, u8 *, 0xEDA) = (u8) (M2C_FIELD(obj, u8 *, 0xEDA) | 8);
        }
    }
}

/**
 * @note Address: 0x80103A24
 * @note Size: 0x2B0
 * @note Match: 93.66% (fuzzy)
 *
 * If `handle` resolves to a record currently on the active OR pending
 * list, unlinks it from whichever list it's in - active (state 1) also
 * runs fn_80113148 over and recycles the +0xE64/+0xE68/+0xE6C node
 * sublists onto lbl_8029C594, same as MaybeDeactivateSoundObject; pending
 * (state 2) just unlinks - then either way resets state to 0 and pushes
 * the record onto the free list (lbl_8029C59C), fully releasing it. If
 * `handle` only resolves via the "staged" path, just clears its own
 * +0xEDC pending-rate field (canceling any not-yet-applied fade/volume
 * change) when the record is still allocated (state != 0).
 *
 * NonMatching, 77/176 instructions match. Coordinator re-review caught 2
 * real bugs in an earlier pass, both now fixed:
 *   1. The active/pending dispatch on the record's own +0x8 state byte
 *      was written as `if (state==1) {...} else if (state==2) {...}`,
 *      but retail's real dispatch (confirmed via disasm: `cmpwi r0,0x2`
 *      / `beq`/`bge` / `cmpwi r0,0x1` / `bge`) tests state==2 FIRST, not
 *      state==1 - restored as a real `switch (state) { case 1: ...;
 *      case 2: ...; }`, matching retail's actual comparison order and
 *      collapsing the earlier 1-comparison dispatch back into the real
 *      4-branch shape.
 *   2. The "patch `next->prev` after unlinking" step was duplicated
 *      inside both the state==1 and state==2 branches; retail's disasm
 *      shows this patch happens exactly ONCE, in a tail shared by both
 *      cases (right before the state=0/free-list-push code) - moved
 *      after the switch to match.
 *   3. Same `s32`-vs-`u32` loop-counter signedness bug as
 *      MaybeDeactivateSoundObject's own +0xE64/+0xE68 drain loop, fixed
 *      the same way.
 * These 3 fixes took the match from 66/184 to 77/176 real instructions
 * (raw diff count 150 -> 140). The residual left is the same class as
 * MaybeDeactivateSoundObject's own - register allocation plus a few
 * differently-ordered field-address materializations, confirmed via a
 * real (non-cosmetic) decomp-permuter pass (~10k iterations, best score
 * 1080, not 0) rather than assumed. This is the largest function in the
 * cluster (0x2B0 bytes, both list-unlink cases plus the shared 3-sublist
 * drain/splice) - not chased past the permuter attempt given scope.
 */
void MaybeReleaseSoundObject(s32 handle) {
    void *node = lbl_8029C5A4;
    u32 result;

    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    result = 0xFFFFFFFFu;

found:
    if (result == 0xFFFFFFFFu) {
        return;
    }

    if (!(result & 0x80000000)) {
        void *obj = &lbl_80271530[result * 0x1868];
        u8 state = M2C_FIELD(obj, u8 *, 0x8);

        switch (state) {
        case 1: {
            void **prev = M2C_FIELD(obj, void **, 0x4);
            u32 i;
            void *n;

            if (prev != NULL) {
                *prev = M2C_FIELD(obj, void **, 0x0);
            } else {
                lbl_8029C5A4 = M2C_FIELD(obj, void **, 0x0);
            }

            for (i = 0; i < 2; i++) {
                void *sub = (u8 *) obj + i * 4;
                n = M2C_FIELD(sub, void **, 0xE64);
                while (n != NULL) {
                    fn_80113148(M2C_FIELD(n, s32 *, 0x8));
                    n = M2C_FIELD(n, void **, 0x0);
                }
            }
            n = M2C_FIELD(obj, void **, 0xE6C);
            while (n != NULL) {
                fn_80113148(M2C_FIELD(n, s32 *, 0x8));
                n = M2C_FIELD(n, void **, 0x0);
            }

            MAYBE_SPLICE_FREELIST_594(obj, 0xE64);
            MAYBE_SPLICE_FREELIST_594(obj, 0xE68);
            MAYBE_SPLICE_FREELIST_594(obj, 0xE6C);
            break;
        }
        case 2: {
            void **prev = M2C_FIELD(obj, void **, 0x4);

            if (prev != NULL) {
                *prev = M2C_FIELD(obj, void **, 0x0);
            } else {
                lbl_8029C5A0 = M2C_FIELD(obj, void **, 0x0);
            }
            break;
        }
        }

        if (M2C_FIELD(obj, void **, 0x0) != NULL) {
            M2C_FIELD(M2C_FIELD(obj, void **, 0x0), void **, 0x4) = M2C_FIELD(obj, void **, 0x4);
        }

        M2C_FIELD(obj, u8 *, 0x8) = 0;
        if (lbl_8029C59C != NULL) {
            M2C_FIELD(lbl_8029C59C, void **, 0x4) = obj;
        }
        M2C_FIELD(obj, void **, 0x0) = lbl_8029C59C;
        M2C_FIELD(obj, void **, 0x4) = NULL;
        lbl_8029C59C = obj;
    } else {
        void *obj = &lbl_80271530[(result & 0x7FFFFFFF) * 0x1868];

        if (M2C_FIELD(obj, u8 *, 0x8) != 0) {
            M2C_FIELD(obj, s32 *, 0xEDC) = 0;
        }
    }
}

#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/SlotRecordFreeListCluster_80111BEC.h"
#include "game/fn_80113430.h"

/**
 * @file
 * 3 more functions (0x80111BEC-0x80112084, excluding AllocAndInitSlotRecord - see
 * that address's own still-open lead) in this same actor-event gap:
 * fn_80111BEC/fn_80111C54 are one-time init routines, fn_80111D34 is the
 * "detach a slot record" cleanup they set up for.
 *
 * fn_80111BEC resets every slot record's own +0x34 (active flag, 0),
 * +0x4C (list state, 2 = "detached"), and +0xAA field to 0, and clears
 * the 2 doubly-linked-list heads (`lbl_8029C650`/`lbl_8029C654`, same
 * globals ActorNodeListCluster_80111268.c's lists use) and their shared
 * "current timestamp" 64-bit counter (`lbl_8029C648`/`lbl_8029C64C`).
 *
 * fn_80111C54 builds a singly-linked freelist of fixed-size (0x10-byte)
 * nodes over only the FIRST 0x800 bytes of the `lbl_8028AEB0` buffer (128
 * nodes, NOT sizeof(buffer)/0x10 - the buffer's real total size, 0xF00,
 * also hosts the unrelated priority-tracking tables game/MaybeAssignSlotRecordPriorityBucket.c's
 * own doc comment documents at [0x800,0xF00); confirmed via this
 * function's own ground-truth disasm: `mtctr` loads 0x10 (16), the loop
 * body is unrolled 8x, so 16*8=128 real iterations, not 240 - previously
 * mis-derived from sizeof(lbl_8028AEB0)/0x10 before that later cluster's
 * own disasm cross-check exposed the real bound) - `lbl_8029C660` is the
 * freelist head, `lbl_8029C668`/`lbl_8029C664` a count/tail. MWCC
 * unrolled the real source loop 8x; reproduced here as a plain loop (NOT
 * expected to match the unrolled shape byte-for-byte).
 *
 * fn_80111D34 detaches a slot record's linked entries: if its own +0xF4
 * "self index" is valid, forwards (ctx, ctx+0xF4) to fn_80113430 (still
 * unclaimed - m2c's own raw guess dropped this real 2nd argument, r4 is
 * never reassigned between loading ctx+0xF4 and the `bl`), cross-links
 * sibling slot records via ctx+0xF0/+0xEC ("prev"/"next" self-indices"),
 * then unlinks 1 or 2 nodes (ctx+0xF8 and/or ctx+0xFC, depending on
 * whether they're equal) from wherever they currently live and pushes
 * each back onto the `lbl_8029C660` freelist - the exact same
 * unlink+push sequence appears 4 times (once per case), reached only by
 * `b` never `bl` in retail (confirmed via disasm) - same real branch-
 * duplication pattern as game/MaybeStartVoiceFade.c's own
 * VOICE_FADE_APPLY macro, reproduced here the same way via
 * PUSH_FREELIST_NODE.
 *
 * NonMatching (no permuter/codegen-tuning pass run on this batch). Logic
 * confirmed correct via direct disasm cross-check of every field/offset/
 * call-argument above. AllocAndInitSlotRecord (0x438 bytes, the largest remaining
 * function in this whole gap after fn_801101C0) is NOT landed here - see
 * kero_undecompiled_leads for its own m2c-derived 17-argument signature,
 * which needs disasm-verified arg types/count before landing (too much
 * risk of a silent miscompile to rush).
 *
 * fn_80111BEC's own per-record reset loop (runtime-bounded by `count`,
 * not compile-time constant) hits the SAME MWCC -O4 auto-unroll-by-8
 * behavior already documented above for fn_80111C54's freelist-build
 * loop - retail's own compile of this loop is NOT unrolled (a tight
 * single-iteration body reached via a test-at-bottom `b`-to-comparison
 * shape, 0x68 bytes total), but this compile's plain `for` loop gets
 * unrolled into an 8-wide steady-state block plus remainder handling
 * (0x170 bytes) despite reproducing the exact same per-record field
 * writes/global resets - logic 100% confirmed correct via disasm
 * cross-check, but the resulting object is far too structurally
 * different from retail's own for objdiff to produce a meaningful fuzzy
 * percentage (see fn_80111BEC's own tag block below). Not chased further
 * this pass (same "accept the auto-unroll plateau" class already
 * accepted for fn_80111C54 in this same file).
 */

extern u8 lbl_8027DBB0[0x214];
extern void *lbl_8029C5D8;
extern s32 lbl_8029C648;
extern s32 lbl_8029C64C;
extern void *lbl_8029C650;
extern void *lbl_8029C654;

extern u8 lbl_8028AEB0[0xF00];
extern void *lbl_8029C660;
extern void *lbl_8029C664;
extern s32 lbl_8029C668;

/**
 * @note Address: 0x80111BEC
 * @note Size: 0x68
 * @note Match: N/A (size mismatch, not a meaningful fuzzy percentage)
 *
 * Retail compiles to 0x68 bytes, this compile to 0x170 (MWCC -O4
 * auto-unrolled the reset loop 8x here where retail's own compile did
 * not) - see this file's own top comment's dedicated paragraph. Logic
 * confirmed correct via disasm.
 */
void fn_80111BEC(void) {
    u8 count = M2C_FIELD(lbl_8027DBB0, u8 *, 0x210);
    u8 i;

    lbl_8029C654 = NULL;
    lbl_8029C650 = NULL;
    lbl_8029C64C = 0;
    lbl_8029C648 = 0;

    for (i = 0; i < count; i++) {
        void *rec = (u8 *) lbl_8029C5D8 + (i * 0x404);
        M2C_FIELD(rec, u32 *, 0x34) = 0;
        M2C_FIELD(rec, s32 *, 0x4C) = 2;
        M2C_FIELD(rec, s32 *, 0xAA) = 0;
    }
}

/**
 * @note Address: 0x80111C54
 * @note Size: 0xE0
 * @note Match: 20.66% (fuzzy)
 */
void fn_80111C54(void) {
    /* Real bound is 128 (0x800 bytes), NOT sizeof(lbl_8028AEB0)/NODE_SIZE
     * (240) - see this file's own doc comment. */
    enum { NODE_SIZE = 0x10, NODE_COUNT = 0x800 / NODE_SIZE };
    void *prev = NULL;
    s32 i;

    lbl_8029C668 = 0;
    lbl_8029C664 = NULL;
    lbl_8029C660 = lbl_8028AEB0;

    for (i = 0; i < NODE_COUNT; i++) {
        void *node = lbl_8028AEB0 + (i * NODE_SIZE);
        void *next = (i + 1 < NODE_COUNT) ? (lbl_8028AEB0 + ((i + 1) * NODE_SIZE)) : NULL;

        M2C_FIELD(node, void **, 4) = prev;
        if (prev != NULL) {
            M2C_FIELD(prev, void **, 0) = node;
        }
        M2C_FIELD(node, void **, 0x14) = node;
        M2C_FIELD(node, void **, 0x10) = next;
        prev = node;
    }
}

/* Unlinks `node` from whatever doubly-linked list it currently sits in
 * (a real, general-purpose list with a fallback to the `lbl_8029C664`
 * tail when `node` has no "next" pointer of its own), then pushes it
 * onto the front of the `lbl_8029C660` freelist. */
#define PUSH_FREELIST_NODE(node)                                            \
    do {                                                                    \
        void *_node = (node);                                               \
        void **_next = M2C_FIELD(_node, void ***, 4);                       \
        if (_next != NULL) {                                                \
            *_next = M2C_FIELD(_node, void **, 0);                          \
        } else {                                                            \
            lbl_8029C664 = M2C_FIELD(_node, void **, 0);                    \
        }                                                                   \
        {                                                                   \
            void **_prev = M2C_FIELD(_node, void **, 0);                    \
            if (_prev != NULL) {                                            \
                M2C_FIELD(_prev, void ***, 4) = M2C_FIELD(_node, void ***, 4); \
            }                                                               \
        }                                                                   \
        M2C_FIELD(_node, void **, 0) = lbl_8029C660;                        \
        if (lbl_8029C660 != NULL) {                                         \
            M2C_FIELD(lbl_8029C660, void **, 4) = _node;                    \
        }                                                                   \
        M2C_FIELD(_node, void ***, 4) = NULL;                               \
        lbl_8029C660 = _node;                                               \
    } while (0)

/**
 * @note Address: 0x80111D34
 * @note Size: 0x350
 * @note Match: 76.83% (fuzzy)
 */
void fn_80111D34(void *arg0) {
    if ((u32) (M2C_FIELD(arg0, s32 *, 0xF4) + 0x10000) == 0xFFFF) {
        return;
    }

    fn_80113430(arg0, M2C_FIELD(arg0, s32 *, 0xF4));

    {
        s32 prevIdx = M2C_FIELD(arg0, s32 *, 0xF0);
        if ((u32) (prevIdx + 0x10000) != 0xFFFF) {
            M2C_FIELD((u8 *) lbl_8029C5D8 + ((u8) prevIdx * 0x404), s32 *, 0xEC) = M2C_FIELD(arg0, s32 *, 0xEC);

            {
                s32 nextIdx = M2C_FIELD(arg0, s32 *, 0xEC);
                if ((u32) (nextIdx + 0x10000) != 0xFFFF) {
                    M2C_FIELD((u8 *) lbl_8029C5D8 + ((u8) nextIdx * 0x404), s32 *, 0xF0) = M2C_FIELD(arg0, s32 *, 0xF0);
                }
            }

            PUSH_FREELIST_NODE(M2C_FIELD(arg0, void **, 0xF8));
            M2C_FIELD(arg0, void **, 0xF8) = NULL;
            return;
        }
    }

    {
        s32 nextIdx = M2C_FIELD(arg0, s32 *, 0xEC);
        if ((u32) (nextIdx + 0x10000) != 0xFFFF) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0xF8), s32 *, 0xC) = nextIdx;
            M2C_FIELD((u8 *) lbl_8029C5D8 + ((u8) nextIdx * 0x404), s32 *, 0xF0) = -1;
            M2C_FIELD((u8 *) lbl_8029C5D8 + ((u8) nextIdx * 0x404), void **, 0xFC) = M2C_FIELD(arg0, void **, 0xFC);

            if (M2C_FIELD(arg0, void **, 0xF8) != M2C_FIELD(arg0, void **, 0xFC)) {
                PUSH_FREELIST_NODE(M2C_FIELD(arg0, void **, 0xF8));
                M2C_FIELD(arg0, void **, 0xF8) = NULL;
            }
            M2C_FIELD(arg0, void **, 0xF8) = NULL;
            M2C_FIELD(arg0, void **, 0xFC) = NULL;
            return;
        }
    }

    if (M2C_FIELD(arg0, void **, 0xF8) != M2C_FIELD(arg0, void **, 0xFC)) {
        PUSH_FREELIST_NODE(M2C_FIELD(arg0, void **, 0xF8));
        M2C_FIELD(arg0, void **, 0xF8) = NULL;
        PUSH_FREELIST_NODE(M2C_FIELD(arg0, void **, 0xFC));
        M2C_FIELD(arg0, void **, 0xFC) = NULL;
        return;
    }

    PUSH_FREELIST_NODE(M2C_FIELD(arg0, void **, 0xF8));
    M2C_FIELD(arg0, void **, 0xF8) = NULL;
    M2C_FIELD(arg0, void **, 0xFC) = NULL;
}

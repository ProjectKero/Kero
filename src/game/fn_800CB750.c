#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/fn_800CB750.h"

extern f32 lbl_8029F13C; /* -FLT_MAX - "no candidate yet" sentinel, same idiom as
                           * game/fn_800C98EC.c's own lbl_8029F12C (+FLT_MAX, opposite
                           * sign since this search keeps the CLOSEST-TO-ptA->y candidate
                           * rather than the smallest magnitude). */

/* Not independently landed - real 3-arg signature and out-struct shape
 * inferred purely from THIS function's own real disasm at its only call
 * site: `(node, ptA, &scratch)`, `scratch` a caller-owned 0xC-byte
 * scratch struct (`{void *rec; f32 val; u16 tag;}`) the callee fills in on
 * success; the function's own r3 return is only ever null-tested here, the
 * real per-candidate data comes back through `scratch`. */
extern s32 fn_800CB3FC(void *node, Vec *ptA, void *scratchOut);

/* Real record shape re-derived from disasm: retail keeps the running
 * "winner" as a plain 0xC-byte struct on the stack (immediately after the
 * per-iteration `scratch` struct) and overwrites it with a flat 3-word
 * copy on a new best - NOT a float register move - so this is modeled as
 * a real struct assignment (`winner = scratch;`) rather than 3 separate
 * scalar field copies, to reproduce that exact shape. */
struct fn_800CB750_Rec {
    void *rec;
    f32 val;
    u16 tag;
    u16 pad;
};

/* Same in-place-register-reuse ps_abs idiom as game/fn_800C98EC.c's own
 * PsAbs - kept as a separate per-file copy rather than shared, matching
 * that file's own precedent (both are file-local `static` helpers). */
static f32 PsAbs(register f32 x) {
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs x, x
    }
#endif // clang-format on
    return x;
}

/**
 * @note Address: 0x800CB750
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * Ground/ledge-probe search helper, same family as game/fn_800C98EC.c/
 * game/fn_800CAEE0.c. Walks `candidate`'s own singly-linked list (next
 * pointer @0x40) calling `fn_800CB3FC(node, ptA, &scratch)` per node. On a
 * hit, compares `|scratch.val - ptA->y|` against the running `winner`'s
 * same magnitude (smallest absolute delta from `ptA->y` wins) and keeps
 * whichever candidate wins. After the walk, if any candidate ever won,
 * writes the winning value to `*outVal`, caches the winning record's own
 * `@0x0/0x4/0x8/0xc` floats and tag into `ctx`'s `@0x360-0x370` sub-record,
 * and returns 1; otherwise returns 0.
 */
s32 fn_800CB750(void *ctx, void *candidate, Vec *ptA, f32 *outVal) {
    u8 *self = (u8 *) ctx;
    void *node = candidate;
    struct fn_800CB750_Rec winner;
    s32 found = 0;

    winner.val = lbl_8029F13C;

    while (node != NULL) {
        struct fn_800CB750_Rec scratch;

        if (fn_800CB3FC(node, ptA, &scratch) != 0) {
            if (PsAbs(scratch.val - ptA->y) < PsAbs(winner.val - ptA->y)) {
                found = 1;
                winner = scratch;
            }
        }

        node = *(void **) ((u8 *) node + 0x40);
    }

    if (found) {
        *outVal = winner.val;
        *(f32 *) (self + 0x360) = *(f32 *) ((u8 *) winner.rec + 0x0);
        *(f32 *) (self + 0x364) = *(f32 *) ((u8 *) winner.rec + 0x4);
        *(f32 *) (self + 0x368) = *(f32 *) ((u8 *) winner.rec + 0x8);
        *(f32 *) (self + 0x36C) = *(f32 *) ((u8 *) winner.rec + 0xC);
        *(u16 *) (self + 0x370) = winner.tag;
        return 1;
    }

    return 0;
}

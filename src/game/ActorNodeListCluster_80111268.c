#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ActorNodeListCluster_80111268.h"
#include "game/InvokeListEntryKinds0And1.h"

/**
 * @file
 * @note Address: 0x80111268 (fn_80111268), 0x80111314 (fn_80111314), 0x80111404 (fn_80111404), 0x8011150C (fn_8011150C), 0x801115B0 (fn_801115B0), 0x801116B8 (fn_801116B8), through 0x801117B4
 * @note Match: 82.30% (fn_80111268), 72.17% (fn_80111314), 68.61% (fn_80111404), 100% (fn_8011150C), 87.70% (fn_801115B0), 88.22% (fn_801116B8)
 *
 * 6 functions (0x80111268-0x801117B4), all operating on the same
 * per-actor ctx struct used throughout this gap (0x114/0x118 flag words,
 * matching game/PercentEffectHandlerCluster_8010E8BC.c's own "already
 * applied" bit-test idiom, hiMask always 0 against ctx+0x114).
 *
 * Two independent doubly-linked lists live inside each ctx node:
 * - ctx+0x3C (prev) / ctx+0x40 (next), with lbl_8029C654 as the list
 *   head global (LIFO push - see fn_801115B0/fn_801116B8).
 * - ctx+0x44 (next) / ctx+0x48 (prev), with lbl_8029C650 as its own
 *   separate head global - a SORTED insertion list, ordered ascending by
 *   the 64-bit key at ctx+0x98:0x9C (see fn_8011150C, a real
 *   insertion-sort insert confirmed via its subfc/subfe/subfe/neg 64-bit
 *   unsigned-less-than idiom).
 * ctx+0x4C is a small integer "state" (0/1/2 observed).
 *
 * fn_80111268/fn_80111314/fn_80111404 are 3 near-identical "promote a
 * pending pointer or self-trigger" handlers (real per-caller identity
 * unconfirmed - same fn_ opaque-naming situation as the sibling percent-
 * effect cluster): each tests+sets one bit pair in ctx+0x114/0x118 (or,
 * for fn_80111404, an incoming arg1 flag), and if ctx has a pending
 * pointer (0x50 or 0x54, depending on handler) plus a nonzero ctx+0x68
 * "ready" flag, promotes it (source field -> ctx+0x38, pending pointer ->
 * ctx+0x34, pending slot cleared) and calls fn_801115B0(ctx) - NOT on
 * the promoted pointer itself, despite m2c's own raw per-call-site guess
 * initially suggesting otherwise; confirmed by direct re-reading of the
 * raw instruction stream, since r3 (ctx) is never reassigned between
 * function entry and that specific `bl`. Otherwise, if a second,
 * different bit is already set, calls fn_801115B0(ctx) directly instead.
 *
 * fn_8011150C(ctx) inserts ctx into the sorted (by ctx+0x98:0x9C, 64-bit
 * unsigned) ctx+0x44/0x48 list rooted at lbl_8029C650.
 *
 * fn_801115B0(ctx) is a "deactivate and push to the 0x3C/0x40 list"
 * helper: if ctx+0x4C is nonzero, and ctx+0x98/0x9C aren't both 0 (never
 * inserted) or both -1 (a detached sentinel), unlinks ctx from the
 * ctx+0x44/0x48 sorted list, then always (when ctx+0x4C != 0) calls
 * InvokeListEntryKinds0And1(ctx) (landed at game/InvokeListEntryKinds0And1.c,
 * outside this gap) and resets
 * ctx+0x98/0x9C/0xA0/0xA4 plus 2 bits (0x4, 0x40000) in ctx+0x118.
 * Finally, unconditionally pushes ctx onto the FRONT of the 0x3C/0x40
 * list (lbl_8029C654 = ctx) and clears ctx+0x4C back to 0.
 *
 * fn_801116B8(ctx, newState) is the general state-transition entry
 * point: leaving state 0 unlinks ctx from the 0x3C/0x40 list; entering
 * state 2 additionally performs the same 0x44/0x48 unlink + field reset
 * as fn_801115B0's inner block. Finally stores newState to ctx+0x4C.
 *
 * 5 of the 6 (all but fn_8011150C) are NonMatching: logic confirmed
 * correct via direct disasm cross-check of every field/offset/global
 * above (including fixing the real fn_801115B0 call-argument bug noted
 * above, which m2c's own raw output got wrong for all 3 "promote"
 * handlers). Residual is the same register-tiebreak/mask-fold plateau
 * documented in PercentEffectHandlerCluster_8010E8BC.c's own comment (the
 * "& 0"/"& -1" xor-or idiom folds to a single rlwinm test under MWCC -O4
 * instead of retail's un-folded and/xor/or), plus assorted pure
 * register-number swaps. fn_8011150C is TRUE 100%, once written to
 * re-read ctx+0x98:0x9C fresh on every loop iteration instead of caching
 * it in a local (see kero_dont_cache_pointer_fields memory) and to
 * re-read cur->0x48 a second time for the final store instead of reusing
 * the already-loaded value - both match retail's own redundant-reload
 * style.
 */

extern s32 lbl_8029C648;
extern s32 lbl_8029C64C;
extern void *lbl_8029C650;
extern void *lbl_8029C654;

void fn_80111268(void *arg0) {
    u32 var_r0;
    void *temp_r4;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x4C) == 1) {
        if (((u8) M2C_FIELD(arg0, u8 *, 0x68) != 0) && ((void *) M2C_FIELD(arg0, void **, 0x54) != NULL)) {
            M2C_FIELD(arg0, s32 *, 0x38) = (s32) M2C_FIELD(arg0, s32 *, 0x60);
            temp_r4 = M2C_FIELD(arg0, void **, 0x54);
            M2C_FIELD(arg0, void **, 0x34) = temp_r4;
            M2C_FIELD(arg0, void **, 0x54) = NULL;
            fn_801115B0(arg0);
            var_r0 = 1U;
        } else {
            var_r0 = 0U;
        }
        if ((var_r0 == 0U) && ((((M2C_FIELD(arg0, s32 *, 0x118) & 0x40000) ^ 0) | ((M2C_FIELD(arg0, s32 *, 0x114) & 0) ^ 0)) != 0)) {
            fn_801115B0(arg0);
        }
    }
}

void fn_80111314(void *arg0) {
    s32 temp_r6;
    s32 temp_r7;
    u32 var_r0;

    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) | 8);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x34) != 0U) {
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x114);
        temp_r7 = M2C_FIELD(arg0, s32 *, 0x118);
        if ((((temp_r7 & 0) ^ 0) | ((temp_r6 & 0x100) ^ 0)) == 0) {
            if (((u8) M2C_FIELD(arg0, u8 *, 0x68) != 0) && ((u32) M2C_FIELD(arg0, u32 *, 0x50) != 0U)) {
                M2C_FIELD(arg0, s32 *, 0x38) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) M2C_FIELD(arg0, u32 *, 0x50);
                M2C_FIELD(arg0, u32 *, 0x50) = 0U;
                fn_801115B0(arg0);
                var_r0 = 1U;
            } else {
                var_r0 = 0U;
            }
            if ((var_r0 == 0U) && ((((M2C_FIELD(arg0, s32 *, 0x118) & 4) ^ 0) | ((M2C_FIELD(arg0, s32 *, 0x114) & 0) ^ 0)) != 0)) {
                fn_801115B0(arg0);
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x118) = temp_r7;
            M2C_FIELD(arg0, s32 *, 0x114) = (s32) (temp_r6 | 0x400);
        }
    }
}

void fn_80111404(void *arg0, u32 arg1) {
    u32 var_r0;

    if (arg1 != 0U) {
        M2C_FIELD(arg0, s32 *, 0x114) = (s32) (M2C_FIELD(arg0, s32 *, 0x114) | 0x100);
        return;
    }
    if (((u32) M2C_FIELD(arg0, u32 *, 0x34) != 0U) && ((((M2C_FIELD(arg0, s32 *, 0x118) & 0) ^ 0) | ((M2C_FIELD(arg0, s32 *, 0x114) & 0x400) ^ 0)) != 0)) {
        if (((u8) M2C_FIELD(arg0, u8 *, 0x68) != 0) && ((u32) M2C_FIELD(arg0, u32 *, 0x50) != 0U)) {
            M2C_FIELD(arg0, s32 *, 0x38) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) M2C_FIELD(arg0, u32 *, 0x50);
            M2C_FIELD(arg0, u32 *, 0x50) = 0U;
            fn_801115B0(arg0);
            var_r0 = 1U;
        } else {
            var_r0 = 0U;
        }
        if ((var_r0 == 0U) && ((((M2C_FIELD(arg0, s32 *, 0x118) & 4) ^ 0) | ((M2C_FIELD(arg0, s32 *, 0x114) & 0) ^ 0)) != 0)) {
            fn_801115B0(arg0);
        }
    }
    M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) & ~0);
    M2C_FIELD(arg0, s32 *, 0x114) = (s32) (M2C_FIELD(arg0, s32 *, 0x114) & ~0x500);
}

void fn_8011150C(void *arg0) {
    void *cur;
    void *prev;
    void *curPrev;

    prev = NULL;
    cur = lbl_8029C650;
    while (cur != NULL && M2C_FIELD(cur, u64 *, 0x98) < M2C_FIELD(arg0, u64 *, 0x98)) {
        prev = cur;
        cur = M2C_FIELD(cur, void **, 0x44);
    }
    if (cur == NULL) {
        if (prev == NULL) {
            lbl_8029C650 = arg0;
            M2C_FIELD(arg0, void **, 0x44) = NULL;
            M2C_FIELD(arg0, void **, 0x48) = NULL;
            return;
        }
        M2C_FIELD(prev, void **, 0x44) = arg0;
        M2C_FIELD(arg0, void **, 0x48) = prev;
        M2C_FIELD(arg0, void **, 0x44) = NULL;
        return;
    }
    M2C_FIELD(arg0, void **, 0x44) = cur;
    curPrev = M2C_FIELD(cur, void **, 0x48);
    M2C_FIELD(arg0, void **, 0x48) = curPrev;
    if (curPrev != NULL) {
        M2C_FIELD(M2C_FIELD(cur, void **, 0x48), void **, 0x44) = arg0;
    } else {
        lbl_8029C650 = arg0;
    }
    M2C_FIELD(cur, void **, 0x48) = arg0;
}

void fn_801115B0(void *arg0) {
    s32 temp_r4;
    s32 temp_r5;
    void *temp_r3;
    void *temp_r3_2;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x4C) != 0) {
        temp_r4 = M2C_FIELD(arg0, s32 *, 0x98);
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x9C);
        if (((temp_r5 ^ 0) | (temp_r4 ^ 0)) != 0) {
            if (((temp_r5 ^ -1) | (temp_r4 ^ -1)) != 0) {
                temp_r3 = M2C_FIELD(arg0, void **, 0x48);
                if (temp_r3 == NULL) {
                    lbl_8029C650 = M2C_FIELD(arg0, void **, 0x44);
                } else {
                    M2C_FIELD(temp_r3, void **, 0x44) = (void *) M2C_FIELD(arg0, void **, 0x44);
                }
                temp_r3_2 = M2C_FIELD(arg0, void **, 0x44);
                if (temp_r3_2 != NULL) {
                    M2C_FIELD(temp_r3_2, void **, 0x48) = (void *) M2C_FIELD(arg0, void **, 0x48);
                }
            }
            InvokeListEntryKinds0And1(arg0);
            M2C_FIELD(arg0, s32 *, 0x9C) = 0;
            M2C_FIELD(arg0, s32 *, 0x98) = 0;
            {
                s32 a0 = lbl_8029C648;
                s32 a1 = lbl_8029C64C;
                M2C_FIELD(arg0, s32 *, 0xA4) = a1;
                M2C_FIELD(arg0, s32 *, 0xA0) = a0;
            }
            M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) & 0xFFFBFFFB);
            M2C_FIELD(arg0, s32 *, 0x114) = (s32) (M2C_FIELD(arg0, s32 *, 0x114) & ~0);
        }
        M2C_FIELD(arg0, void **, 0x3C) = (void *) lbl_8029C654;
        if ((void *) lbl_8029C654 != NULL) {
            M2C_FIELD(lbl_8029C654, void **, 0x40) = arg0;
        }
        M2C_FIELD(arg0, s32 *, 0x40) = 0;
        lbl_8029C654 = arg0;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    }
}

void fn_801116B8(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r6;
    s32 temp_r7;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_r0 != arg1) {
        if (temp_r0 == 0) {
            temp_r5 = M2C_FIELD(arg0, void **, 0x40);
            if (temp_r5 == NULL) {
                lbl_8029C654 = M2C_FIELD(arg0, void **, 0x3C);
            } else {
                M2C_FIELD(temp_r5, void **, 0x3C) = (void *) M2C_FIELD(arg0, void **, 0x3C);
            }
            temp_r5_2 = M2C_FIELD(arg0, void **, 0x3C);
            if (temp_r5_2 != NULL) {
                M2C_FIELD(temp_r5_2, void **, 0x40) = (void *) M2C_FIELD(arg0, void **, 0x40);
            }
        }
        if (arg1 == 2) {
            temp_r6 = M2C_FIELD(arg0, s32 *, 0x98);
            temp_r7 = M2C_FIELD(arg0, s32 *, 0x9C);
            if (((temp_r7 ^ 0) | (temp_r6 ^ 0)) != 0) {
                if (((temp_r7 ^ -1) | (temp_r6 ^ -1)) != 0) {
                    temp_r5_3 = M2C_FIELD(arg0, void **, 0x48);
                    if (temp_r5_3 == NULL) {
                        lbl_8029C650 = M2C_FIELD(arg0, void **, 0x44);
                    } else {
                        M2C_FIELD(temp_r5_3, void **, 0x44) = (void *) M2C_FIELD(arg0, void **, 0x44);
                    }
                    temp_r5_4 = M2C_FIELD(arg0, void **, 0x44);
                    if (temp_r5_4 != NULL) {
                        M2C_FIELD(temp_r5_4, void **, 0x48) = (void *) M2C_FIELD(arg0, void **, 0x48);
                    }
                }
                M2C_FIELD(arg0, s32 *, 0x9C) = 0;
                M2C_FIELD(arg0, s32 *, 0x98) = 0;
                {
                    s32 a0 = lbl_8029C648;
                    s32 a1 = lbl_8029C64C;
                    M2C_FIELD(arg0, s32 *, 0xA4) = a1;
                    M2C_FIELD(arg0, s32 *, 0xA0) = a0;
                }
                M2C_FIELD(arg0, s32 *, 0x118) = (s32) (M2C_FIELD(arg0, s32 *, 0x118) & 0xFFFBFFFB);
                M2C_FIELD(arg0, s32 *, 0x114) = (s32) (M2C_FIELD(arg0, s32 *, 0x114) & ~0);
            }
        }
        M2C_FIELD(arg0, s32 *, 0x4C) = arg1;
    }
}

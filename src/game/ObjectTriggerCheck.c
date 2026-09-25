#include <dolphin/types.h>
#include "game/GetGlobalStateField.h"
#include <game/GameState.h>
#include "game/TestPointInsideConvexFaceRegion.h"
#include "game/fn_80134D70.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): both trivial
 * `return 0` stubs with zero real bl callers. Located (via a raw .data
 * word scan) at .data:0x801665AC (fn_80022850) and 0x801665B0
 * (fn_80022848, note the reversed order vs. the functions' own address
 * order) - part of a run of small NULL-separated function-pointer
 * groups in 0x80166590-0x801665F0, all targeting addresses in the
 * 0x80022xxx region this project's g_hubTransitionHandlers/g_gameStates/
 * LogoState/HubTransition machinery already occupies (see
 * game/HubTransition.c's own top comment), but NOT the same table as
 * g_hubTransitionHandlers itself (that one starts later, at
 * .data:0x80166658) - a separate, smaller, not-yet-identified table in
 * the same neighborhood. Not graduated since neither the table's real
 * purpose nor these entries' sibling functions (0x80022630/0x8002258C/
 * 0x80022554/0x8002254C/0x800226C4/0x80022B8C/0x8002299C/0x80022934,
 * all still undecompiled) give an independently-confirmed name.
 *
 * @note Address: 0x80022848
 * @note Size: 0x8
 */
s32 fn_80022848(void) {
    return 0;
}

/**
 * @note Address: 0x80022850
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 */
s32 fn_80022850(void) {
    return 0;
}

/**
 * @note Address: 0x80022858
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Checks whether `trigger` (arg1, a s16 id field at +0x18 must be >= 0 to
 * even run) overlaps a target object - the current level's boss/actor at
 * g_levelData+0x294, or a special one from MaybeGetGlobalStateField when
 * g_gameStateIndex is GAME_STATE_COURSE_SELECT (3) - via
 * TestPointInsideConvexFaceRegion(trigger, target). If it overlaps, and
 * either flag bit 0x2000 (of trigger+0x10) is clear or the target's own
 * nested state (target+0x74, byte +0x7A) equals 6, dispatches via
 * fn_80134D70(owner+0x44, trigger's id, trigger, 0) once (guarded by flag bit
 * 0x4000, set right after dispatching so it only fires once per trigger) -
 * otherwise clears flag bit 0x4000 so it can fire again once the object stops
 * overlapping and re-enters.
 */
s32 MaybeCheckObjectTrigger(void *owner, void *trigger) {
    void *target;
    s32 flags;

    if (*(s16 *) ((u8 *) trigger + 0x18) >= 0) {
        if (g_gameStateIndex == GAME_STATE_COURSE_SELECT) {
            target = MaybeGetGlobalStateField();
        } else {
            target = *(void **) ((u8 *) g_levelData + 0x294);
        }
        if (target != NULL) {
            if ((TestPointInsideConvexFaceRegion(trigger, target) != 0) &&
                ((((flags = *(s32 *) ((u8 *) trigger + 0x10)) & 0x2000) == 0) ||
                 (*(u8 *) (*(u8 **) ((u8 *) target + 0x74) + 0x7A) == 6))) {
                if (!(flags & 0x4000)) {
                    fn_80134D70(*(s32 *) ((u8 *) owner + 0x44), *(s16 *) ((u8 *) trigger + 0x18), trigger, 0);
                    *(s32 *) ((u8 *) trigger + 0x10) |= 0x4000;
                }
            } else {
                *(s32 *) ((u8 *) trigger + 0x10) &= ~0x4000;
            }
        }
    }
    return 0;
}

#include "game/sweep_data/fn_80022934.h"

extern void fn_80136918(void *a, f32 b); /* still fully unclaimed - real
                                            * signature confirmed via this
                                            * caller's own disasm (r3=a
                                            * unchanged across the loop,
                                            * f1=a->4, constant across
                                            * every iteration). */

/**
 * @note Address: 0x80022934
 * @note Size: 0x68
 * @note Match: 91.92% (fuzzy)
 *
 * NonMatching: register-allocation tiebreak (retail keeps `a` directly
 * in its own callee-saved register at the call site, this materializes
 * an extra `mr r3,r29`) - 10/27-instruction residual, accepted as an
 * honest tiebreak.
 *
 * Walks 4 consecutive 4-byte-stride elements starting at `b`; for each
 * one, if its own +0x68 word is nonzero, calls fn_80136918(a, a->4)
 * (still fully unclaimed - note the 2nd arg reads `a` itself, not the
 * loop element). Was previously unclaimed, address-contiguous right
 * after this file's own MaybeCheckObjectTrigger. The pre-existing
 * header stub's `void(void)` signature was stale/wrong (fixed to its
 * real 2-arg shape here) - only stored as a function-pointer table
 * entry (game/GameStates_2.c's own lbl_801665A8), so no other file
 * needed updating.
 */
void fn_80022934(void *a, void *b) {
    u8 *elem = (u8 *) b;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (*(u32 *) (elem + 0x68) != 0) {
            fn_80136918(a, *(f32 *) ((u8 *) a + 4));
        }

        elem += 4;
    }
}

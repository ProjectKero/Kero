#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/MaybeSetUnlockFlag.h"
#include "game/fn_8006F550.h"
#include "game/fn_8006F650.h"
#include "game/fn_8006F690.h"
#include "game/GetMessageTexCacheSlot.h"

#include "game/SaveSlotState.h"
#include "game/OpForwardActorInitValueWithResolvedOffset.h"
#include "game/OpForwardActorInitValueWithResolvedOffsetAlt.h"
#include "game/OpForwardFourValues1.h"
#include "game/OpGetIndirectU16ArrayField0x94.h"
#include "game/OpUnlockBottleCapAndAdvanceMilestone.h"
extern u8 *lbl_8029C0D8;
extern u8 lbl_8029A810[0x1420];
 /* still undecompiled */
 /* still undecompiled */

/**
 * @note Address: 0x80026A30
 * @note Size: 0x5C
 * @note Match: 100%
 *
 * Entry 446 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if g_currentSaveSlot's own +0x70 field plus
 * lbl_8029C0D8's own +0x13D8 field is less than `stack[-1]`, dest->result
 * is 0. Otherwise stores `(lbl_8029C0D8's own +0x13D8) - stack[-1]` into
 * lbl_8029C0D8's own +0x13E0 field, clamps it to 999999 if it exceeds
 * that, and dest->result is 1. Real struct/field names unconfirmed.
 */
void OpTrySpendClampedCounterField0x13D8(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u32 total = (u32) ((SaveSlotData *) g_currentSaveSlot)->money + *(u32 *) (lbl_8029C0D8 + 0x13D8);
    u32 arg = (u32) listI[-1];

    if (total >= arg) {
        *(s32 *) (lbl_8029C0D8 + 0x13E0) = *(s32 *) (lbl_8029C0D8 + 0x13D8) - arg;

        if (*(s32 *) (lbl_8029C0D8 + 0x13E0) > 999999) {
            *(s32 *) (lbl_8029C0D8 + 0x13E0) = 999999;
        }
        record->result = 1;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026A8C
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * Entry 432 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same table-lookup +
 * chain-walk shape as game/ActorEventHandlerCluster_80026630.c's
 * OpOrChainElementField: looks up `stack[-3]` in an array reached via
 * `stack[-4]`'s own +0x74/+0xD0 pointer chain, then walks that entry's
 * own linked chain (own +0x20 stride) looking for the `stack[-2]`'th
 * element; when found, looks up a texture cache slot via
 * GetMessageTexCacheSlot (lbl_8029A810's own +0x1168 base, the matched
 * element's own +0xE texture id - same helper game/BindTextRenderState.c
 * uses) and writes `stack[-1]` plus the table root's own +0x58 field into
 * the slot's own +0x20 pointer's own +0x8 u16 field (the slot is itself
 * a pointer to the real destination, one more indirection than
 * OpOrChainElementField's plain element write).
 */
void OpSetMessageTexCacheSlotField0x8(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *a = (u8 *) listI[-4];
    u8 *table = *(u8 **) (a + 0x74);
    u8 *root = *(u8 **) (table + 0xD0);
    u8 **arrBase = *(u8 ***) (root + 0x4);
    u8 *elem = arrBase[listI[-3]];
    s32 n = *(u16 *) (elem + 0xE);
    u8 *cur = elem + 0x20;
    s32 i;

    for (i = 0; i < n; i++) {
        if (i == listI[-2]) {
            s32 texId = *(u16 *) (cur + 0xE);
            void *base = *(void **) (lbl_8029A810 + 0x1168);
            void *slot = GetMessageTexCacheSlot(base, texId);
            u16 val = (u16) (listI[-1] + *(u16 *) (root + 0x58));

            *(u16 *) (*(u8 **) ((u8 *) slot + 0x20) + 0x8) = val;
            return;
        }
        cur += *(s32 *) (cur + 0x20);
    }
}

/**
 * @note Address: 0x80026B38
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Entry 439 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (0x80166C58, see include/game/ActorEventRecord.h). Forwards
 * `(stack[-3], stack[-2], ResolveRelOffsetEntry(dest->ownerPtr, stack[-1]))`
 * to fn_8006F550 (still undecompiled).
 */
void OpForwardActorInitValueWithResolvedOffset(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8006F550(stack[-3], stack[-2], ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]));
}

/**
 * @note Address: 0x80026B7C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Entry 438 of the g_actorEventOpcodeTable dispatch table - a trivial
 * void(void) forwarder to fn_8006F650 (still undecompiled), ignoring
 * both of the dispatcher's own (dest, list) arguments entirely.
 */
void OpForwardActorInitValueWithResolvedOffsetAlt(ActorEventRecord *record, void *stack) {
    fn_8006F650();
}

/**
 * @note Address: 0x80026B9C
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (all int/pointer) to a 4-arg target, no result stored. Target
 * not independently landed.
 */
void OpForwardFourValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8006F690(stack[-4], stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80026BD0
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Reads g_currentSaveSlot's own u16 array element at index
 * `stack[-1]+74` (byte offset 0x94) into dest->result, or 0 if
 * g_currentSaveSlot is NULL. Reached only through
 * g_actorEventOpcodeTable, entry 431 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpGetIndirectU16ArrayField0x94(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_currentSaveSlot != NULL) {
        u16 *arr = (u16 *) g_currentSaveSlot;
        dest->result = arr[stack[-1] + 74];
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80026C00
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Entry 430 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same
 * g_currentSaveSlot-indirect-u16-array shape as
 * OpGetIndirectU16ArrayField0x94 above, but OR-in-place: if
 * g_currentSaveSlot is non-NULL, ORs `stack[-1]` into its own element at
 * `stack[-2]`'s own +0x94 u16 (index `stack[-2]+74`), then writes the
 * combined value to dest->result; otherwise dest->result is 0.
 */
void OpOrSoundEngineField(ActorEventRecord *record, void *stack) {

    if (g_currentSaveSlot != NULL) {
        u8 *elemBase = (u8 *) g_currentSaveSlot + ((s32 *) stack)[-2] * 2;
        s32 val = *(u16 *) (elemBase + 0x94) | ((s32 *) stack)[-1];

        *(u16 *) (elemBase + 0x94) = (u16) val;
        record->result = (u16) val;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026C40
 * @note Size: 0x4C
 * @note Match: 86.32%
 *
 * Entry 429 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h).
 *
 * CONFIRMED (2026-09) to be the real "is Bottle Cap #N unlocked?" test -
 * part of the collectible "Bottle Cap" encyclopedia/gallery system (the
 * user-visible in-game name; internal state naming is "Bocap", see
 * game/BottleCapState.c). `g_currentSaveSlot`'s own +0x32 byte array is a
 * 50-bit (7-byte, ceil(50/8)) bitmask, one bit per Bottle Cap ID
 * (0-based, IDs 0-49 correspond to the in-game "#1".."#50" labels found
 * in the 5-language, 50-entry x {name,tagline,description} string table
 * at game/sweep_data/sweep_data_8024B138.c's g_bottleCapTableEnglish (English)/
 * g_bottleCapTableItalian (Italian)/g_bottleCapTableGerman (German)/g_bottleCapTableSpanish (Spanish)/
 * g_bottleCapTableFrench (French) - see that file's own top comment for the full
 * #1-50 identity list and the language-select mechanism
 * (SetLanguageStringTables) that picks one of these 5 tables into
 * g_activeBottleCapTable). This SAME bit array is read directly (inline, not via
 * this Op) by the real gallery screen itself: game/BottleCapState.c's
 * MaybeInitBottleCapState (0x8008C3C0, populates all 50 grid slots' "unlocked"
 * flag at init) and game/MaybeDrawBottleCapGalleryPanel.c (0x8008BEFC, its
 * own +0x1C4-byte-offset bit-test tests the currently-selected slot's bit
 * to decide whether to show the cap's real name or its locked-state
 * tagline - landed 2026-09-05 as a NonMatching first-cut). See
 * OpUnlockBottleCapAndAdvanceMilestone below for the real SET side.
 *
 * Real logic confirmed via ground-truth disasm: same bit-index shape as
 * OpClearBottleCapUnlocked below / game/ClearBitFlagInRecordArray1.c
 * (bit `stack[-1] & 7` of byte `stack[-1] >> 3`), but a pure test - writes
 * 1 or 0 to dest->result depending on whether the bit is set, or 0 if
 * g_currentSaveSlot is NULL.
 *
 * NonMatching, improved 2026-09-05 from 14/20 to 11/20 raw instruction
 * diffs (permuter, ~18000 iterations, isolated single-function base.c):
 * aliasing the second `stack[-1]` read through its own `idx` local (same
 * value, different access path) nudges the register allocator enough to
 * close 4 of the diffs. Remaining gap is a genuine structural residual,
 * NOT a register tie-break: retail's real bit-test/branch is compiled as
 * `beq set_zero; b store` (an extra unconditional jump skipping the
 * zero-set code on the taken path) where every semantically-equivalent
 * C shape tried here - the original `if (!cond) result = 0;`, an
 * explicit `if/else` assigning both arms, an empty-true-branch
 * `if (cond) {} else {...}`, an explicit `== 0` comparison, and a
 * `goto`-based skip - all get canonicalized by MWCC -O4 to the more
 * efficient `bne store` (no extra jump) instead. The permuter did find
 * one candidate matching retail's exact `beq/b` shape by making
 * `result` alias the raw loaded byte instead of the boolean 0/1 this
 * function's own contract documents above - rejected as a real
 * behavioral change (any caller doing `result == 1` rather than a
 * truthy check would break), not landed. Not chased further.
 */
void OpTestBottleCapUnlocked(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *snd = (u8 *) g_currentSaveSlot;

    if (snd != NULL) {
        s32 result = 1;
        s32 idx = -1;

        if (!(snd[(listI[-1] >> 3) + 0x32] & (1 << (listI[idx] & 7)))) {
            result = 0;
        }
        record->result = result;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026C8C
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Entry 428 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Re-locks Bottle Cap
 * `stack[-1]` (clears its bit in g_currentSaveSlot's own +0x32 50-bit
 * unlock bitmask) - see OpTestBottleCapUnlocked above for the full
 * identification writeup (table/gallery/language-table cross-references).
 * If g_currentSaveSlot is non-NULL, clears bit `stack[-1] & 7` of byte
 * g_currentSaveSlot[(stack[-1]>>3) + 0x32]. No dest->result write. No
 * confirmed caller found yet (debug/cheat-menu "reset a cap" utility?).
 */
void OpClearBottleCapUnlocked(ActorEventRecord *record, void *stack) {

    if (g_currentSaveSlot != NULL) {
        u8 *bits = (u8 *) g_currentSaveSlot;
        s32 idx = ((s32 *) stack)[-1];

        bits[(idx >> 3) + 0x32] &= ~(1 << (idx & 7));
    }
}

/**
 * @note Address: 0x80026CC0
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Entry 427 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). The real, game-wide
 * "unlock Bottle Cap #N" trigger for the collectible "Bottle Cap"
 * encyclopedia system: `stack[-1]` is the 0-based Bottle Cap ID (IDs
 * 0-49 = in-game "#1".."#50", see game/sweep_data/sweep_data_8024B138.c's
 * string table). Sets bit `idx & 7` of byte
 * g_currentSaveSlot[(idx>>3)+0x32] (see OpTestBottleCapUnlocked above
 * for the matching test side). On a newly-unlocked cap, also increments
 * a "how many caps unlocked so far" milestone counter at
 * g_currentSaveSlot+0xF8 (capped at 30), firing
 * MaybeSetUnlockFlag(1)/(4)/(6) on crossing 10/20/30.
 */
void OpUnlockBottleCapAndAdvanceMilestone(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 idx;
    s32 mask;
    u8 *snd = (u8 *) g_currentSaveSlot;

    if (snd == NULL) {
        return;
    }

    idx = stack[-1];

    {
        u8 byteVal = snd[(idx >> 3) + 0x32];
        mask = 1 << (idx & 7);

        if (byteVal & mask) {
            return;
        }
        snd[(idx >> 3) + 0x32] |= mask;
    }

    *((u8 *) g_currentSaveSlot + 0x6E) = 1;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        return;
    }
    (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount)++;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0xA) {
        MaybeSetUnlockFlag(1);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x14) {
        MaybeSetUnlockFlag(4);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        MaybeSetUnlockFlag(6);
    }
}

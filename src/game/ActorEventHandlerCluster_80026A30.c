#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/MaybeSetUnlockFlag.h"
#include "game/fn_8006F550.h"
#include "game/fn_8006F650.h"
#include "game/fn_8006F690.h"
#include "game/GetMessageTexCacheSlot.h"

#include "game/SaveSlotState.h"
extern u8 *lbl_8029C0D8;
extern u8 lbl_8029A810[0x1420];
 /* still undecompiled */
 /* still undecompiled */

/**
 * @note Address: 0x80026A30
 * @note Size: 0x5C
 *
 * Entry 446 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if g_currentSaveSlot's own +0x70 field plus
 * lbl_8029C0D8's own +0x13D8 field is less than `list[-1]`, dest->result
 * is 0. Otherwise stores `(lbl_8029C0D8's own +0x13D8) - list[-1]` into
 * lbl_8029C0D8's own +0x13E0 field, clamps it to 999999 if it exceeds
 * that, and dest->result is 1. Real struct/field names unconfirmed.
 */
void OpTrySpendClampedCounterField0x13D8(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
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
 *
 * Entry 432 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same table-lookup +
 * chain-walk shape as game/ActorEventHandlerCluster_80026630.c's
 * OpOrChainElementField: looks up `list[-3]` in an array reached via
 * `list[-4]`'s own +0x74/+0xD0 pointer chain, then walks that entry's
 * own linked chain (own +0x20 stride) looking for the `list[-2]`'th
 * element; when found, looks up a texture cache slot via
 * GetMessageTexCacheSlot (lbl_8029A810's own +0x1168 base, the matched
 * element's own +0xE texture id - same helper game/BindTextRenderState.c
 * uses) and writes `list[-1]` plus the table root's own +0x58 field into
 * the slot's own +0x20 pointer's own +0x8 u16 field (the slot is itself
 * a pointer to the real destination, one more indirection than
 * OpOrChainElementField's plain element write).
 */
void OpSetMessageTexCacheSlotField0x8(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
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
 *
 * Confirmed member of the g_actorInitValueHandlers dispatch table
 * (0x80166C58, 508 entries, see include/game/ActorEventRecord.h) - no
 * direct `bl` callers found (expected, called only through the table),
 * but this exact function's address is present in the table at index
 * 439. Same "(ActorEventRecord *dest, s32 *list)" handler shape as
 * every other landed table entry: `list[-1]`/`list[-2]`/`list[-3]` are
 * `argSlots[argSlotIndex-1]` etc (real array indexing into `dest`'s own
 * argSlots), and `arg0[10]` is `dest->ownerPtr` (offset 0x28, s32 index
 * 10) - confirmed real usage of ResolveRelOffsetEntry(ownerPtr, relOffset)
 * exactly as ActorEventRecord.h's own ownerPtr field comment documents.
 * Forwards `(list[-3], list[-2], ResolveRelOffsetEntry(ownerPtr, list[-1]))`
 * to fn_8006F550 (still undecompiled, real purpose unconfirmed). True
 * 100%. Real name unconfirmed beyond the table membership and confirmed
 * field usage above.
 */
void OpForwardActorInitValueWithResolvedOffset(ActorEventRecord *dest, s32 *list) {
    fn_8006F550(ARG(s32, 3), ARG(s32, 2), ResolveRelOffsetEntry((s32) dest->ownerPtr, ARG(s32, 1)));
}

/**
 * @note Address: 0x80026B7C
 * @note Size: 0x10
 *
 * Sibling table entry (index 438, code 0x1B6) right before
 * OpForwardActorInitValueWithResolvedOffset above in the
 * g_actorInitValueHandlers table (0x1B7) - a trivial void(void)
 * forwarder to fn_8006F650 (still undecompiled), ignoring both of the
 * dispatcher's own (dest, list) arguments entirely - same "handler
 * doesn't need its own args" shape as this project's other bare
 * `Thunk_XXXXXXXX(void)` table-entry forwarders (e.g. Thunk_8002ABF4 ->
 * Thunk_800CC500). True 100%.
 */
void OpForwardActorInitValueWithResolvedOffsetAlt(void) {
    fn_8006F650();
}

/**
 * @note Address: 0x80026B9C
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (all int/pointer) to a 4-arg target, no result stored. Target
 * not independently landed.
 */
void OpForwardFourValues1(ActorEventRecord *dest, s32 *list) {
    fn_8006F690(ARG(s32, 4), ARG(s32, 3), ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x80026BD0
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ActorEventHandlerCluster_80026630.c's
 * OpGetIndirectU16ArrayField0x46, reading offset +0x94 instead -
 * re-derived as index+74's own element (`index*2 + 0x94 ==
 * (index+74)*2 + 0`, remainder 0).
 */
void MaybeGetIndirectU16ArrayField0x94(ActorEventRecord *dest, s32 *list) {
    if (g_currentSaveSlot != NULL) {
        u16 *arr = (u16 *) g_currentSaveSlot;
        dest->result = arr[list[-1] + 74];
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80026C00
 * @note Size: 0x40
 *
 * Entry 430 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same
 * g_currentSaveSlot-indirect-u16-array shape as
 * MaybeGetIndirectU16ArrayField0x94 above, but OR-in-place: if
 * g_currentSaveSlot is non-NULL, ORs `list[-1]` into its own element at
 * `list[-2]`'s own +0x94 u16 (index `list[-2]+74`), then writes the
 * combined value to dest->result; otherwise dest->result is 0.
 */
void OpOrSoundEngineField(ActorEventRecord *record, void *list) {

    if (g_currentSaveSlot != NULL) {
        u8 *elemBase = (u8 *) g_currentSaveSlot + ARG(s32, 2) * 2;
        s32 val = *(u16 *) (elemBase + 0x94) | ARG(s32, 1);

        *(u16 *) (elemBase + 0x94) = (u16) val;
        record->result = (u16) val;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026C40
 * @note Size: 0x4C
 *
 * Entry 429 of the 508-entry g_actorInitValueHandlers dispatch table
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
 * (MaybeSetLanguageStringTables) that picks one of these 5 tables into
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
 * (bit `list[-1] & 7` of byte `list[-1] >> 3`), but a pure test - writes
 * 1 or 0 to dest->result depending on whether the bit is set, or 0 if
 * g_currentSaveSlot is NULL.
 *
 * NonMatching, improved 2026-09-05 from 14/20 to 11/20 raw instruction
 * diffs (permuter, ~18000 iterations, isolated single-function base.c):
 * aliasing the second `list[-1]` read through its own `idx` local (same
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
void OpTestBottleCapUnlocked(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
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
 *
 * Entry 428 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Re-locks Bottle Cap
 * `list[-1]` (clears its bit in g_currentSaveSlot's own +0x32 50-bit
 * unlock bitmask) - see OpTestBottleCapUnlocked above for the full
 * identification writeup (table/gallery/language-table cross-references).
 * If g_currentSaveSlot is non-NULL, clears bit `list[-1] & 7` of byte
 * g_currentSaveSlot[(list[-1]>>3) + 0x32]. No dest->result write. No
 * confirmed caller found yet (debug/cheat-menu "reset a cap" utility?).
 */
void OpClearBottleCapUnlocked(ActorEventRecord *record, void *list) {

    if (g_currentSaveSlot != NULL) {
        u8 *bits = (u8 *) g_currentSaveSlot;
        s32 idx = ARG(s32, 1);

        bits[(idx >> 3) + 0x32] &= ~(1 << (idx & 7));
    }
}

/**
 * @note Address: 0x80026CC0
 * @note Size: 0xBC
 *
 * Entry 427 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h).
 *
 * CONFIRMED (2026-09) to be the real, game-wide "unlock Bottle Cap #N"
 * trigger - the single ROSETTA-STONE function the collectible "Bottle
 * Cap" encyclopedia system hangs off of. `ARG(s32,1)` is the 0-based
 * Bottle Cap ID (IDs 0-49 = in-game "#1".."#50"; the full 50-name list,
 * covering #1-17 playable characters and #18-50 environmental
 * objects/creatures/items, is documented at the top of
 * game/sweep_data/sweep_data_8024B138.c next to the real 5-language
 * string table it indexes). Sets bit `idx & 7` of byte
 * g_currentSaveSlot[(idx>>3)+0x32] - see OpTestBottleCapUnlocked above
 * for the full cross-reference writeup (gallery screen, string table,
 * language tables). This is ONLY reached through the 508-entry dispatch
 * table (find_bl_callers against 0x80026CC0 found zero direct `bl`
 * callers project-wide) - i.e. every "you just discovered/unlocked
 * Bottle Cap N" trigger in the game is a scripted actor-event record
 * (entry 427 + a literal N argument) living in still-largely-opaque
 * per-level actor/event script DATA, not a C call site with a visible
 * literal argument. This means the "cross-reference every call site's
 * literal ID to identify anonymous handlers" approach doesn't apply
 * here as hoped - there is no in-.text caller to chase; the IDs are
 * baked into level-script bytecode that hasn't been decoded into named
 * C tables yet (a separate, larger reverse-engineering task).
 *
 * Bonus confirmed behavior: also drives a SEPARATE small "how many caps
 * unlocked so far" milestone tracker at g_currentSaveSlot's own +0xF8
 * u16 counter (capped at 30, incremented once per NEWLY-unlocked cap -
 * already-unlocked caps take the early return above and don't
 * increment it) - crossing 10/20/30 fires MaybeSetUnlockFlag(1)/(4)/(6)
 * respectively (a genuinely different, unrelated 8-flag byte-array at
 * g_currentSaveSlot+0xF0/+0xF1, confirmed via that function's own
 * disasm - NOT the same mechanism as the 50-bit Bottle Cap array despite
 * the similar bit-test/set shape). g_currentSaveSlot is deliberately
 * re-read fresh at each step (never cached across calls), matching
 * retail's own repeated sda21 reloads.
 *
 * (The task memory's original SetUnlockRecordFlag1/3 lead -
 * game/SetUnlockRecordFlag3.c's `g_currentSaveSlot[dynamicIdx+9] = 1/3`
 * - was checked and RULED OUT as the Bottle Cap mechanism: it writes a
 * plain byte VALUE at a different offset with no bit-shift at all, a
 * structurally different and unrelated flag scheme.)
 *
 * TRUE 100% (raw_bytes_match 47/47). Two independent register-allocation
 * fixes were needed: declaring `idx`/`mask` BEFORE the cached
 * `g_currentSaveSlot` pointer local (declaration order, not fill
 * order - same class as game/ActorEventHandlerCluster_8002E2AC.c) closed
 * 7 of 8 diffs; the last (a pure `and r0,r3,r4` vs `and r0,r4,r3`
 * operand-order tie-break) needed reading the bitmask byte into its own
 * temp BEFORE computing `mask` - permuter-found insight, applied here
 * in clean form rather than its raw messy diff.
 */
void OpUnlockBottleCapAndAdvanceMilestone(ActorEventRecord *dest, s32 *list) {
    s32 idx;
    s32 mask;
    u8 *snd = (u8 *) g_currentSaveSlot;

    if (snd == NULL) {
        return;
    }

    idx = ARG(s32, 1);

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

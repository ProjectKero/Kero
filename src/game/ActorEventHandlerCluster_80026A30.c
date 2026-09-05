#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/MaybeSetUnlockFlag.h"
#include "game/fn_8006F550.h"
#include "game/fn_8006F650.h"
#include "game/fn_8006F690.h"
#include "game/GetMessageTexCacheSlot.h"

extern void *g_soundEngineState;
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
 * via ground-truth disasm: if g_soundEngineState's own +0x70 field plus
 * lbl_8029C0D8's own +0x13D8 field is less than `list[-1]`, dest->result
 * is 0. Otherwise stores `(lbl_8029C0D8's own +0x13D8) - list[-1]` into
 * lbl_8029C0D8's own +0x13E0 field, clamps it to 999999 if it exceeds
 * that, and dest->result is 1. Real struct/field names unconfirmed.
 */
void OpTrySpendClampedCounterField0x13D8(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u32 total = *(u32 *) ((u8 *) g_soundEngineState + 0x70) + *(u32 *) (lbl_8029C0D8 + 0x13D8);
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
    if (g_soundEngineState != NULL) {
        u16 *arr = (u16 *) g_soundEngineState;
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
 * g_soundEngineState-indirect-u16-array shape as
 * MaybeGetIndirectU16ArrayField0x94 above, but OR-in-place: if
 * g_soundEngineState is non-NULL, ORs `list[-1]` into its own element at
 * `list[-2]`'s own +0x94 u16 (index `list[-2]+74`), then writes the
 * combined value to dest->result; otherwise dest->result is 0.
 */
void OpOrSoundEngineField(ActorEventRecord *record, void *list) {

    if (g_soundEngineState != NULL) {
        u8 *elemBase = (u8 *) g_soundEngineState + ARG(s32, 2) * 2;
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
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: same bit-index shape as OpClearSoundEngineBit
 * below / game/ClearBitFlagInRecordArray1.c (g_soundEngineState's own
 * +0x32 byte array, bit `list[-1] & 7` of byte `list[-1] >> 3`), but a
 * pure test - writes 1 or 0 to dest->result depending on whether the
 * bit is set, or 0 if g_soundEngineState is NULL. NonMatching: correct
 * control flow/values, but a residual register-allocation gap remains
 * in the bit-test/select codegen.
 */
void OpTestSoundEngineBit(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *snd = (u8 *) g_soundEngineState;

    if (snd != NULL) {
        s32 result = 1;

        if (!(snd[(listI[-1] >> 3) + 0x32] & (1 << (listI[-1] & 7)))) {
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
 * (.data:0x80166C58, see game/ActorEventRecord.h). If g_soundEngineState
 * is non-NULL, clears bit `list[-1] & 7` of byte
 * g_soundEngineState[(list[-1]>>3) + 0x32] - same bit-clear shape as
 * game/ClearBitFlagInRecordArray1.c but against g_soundEngineState's own
 * +0x32 byte array. No dest->result write.
 */
void OpClearSoundEngineBit(ActorEventRecord *record, void *list) {

    if (g_soundEngineState != NULL) {
        u8 *bits = (u8 *) g_soundEngineState;
        s32 idx = ARG(s32, 1);

        bits[(idx >> 3) + 0x32] &= ~(1 << (idx & 7));
    }
}

/**
 * @note Address: 0x80026CC0
 * @note Size: 0xBC
 *
 * Entry 427 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if g_soundEngineState is NULL, or bit
 * `ARG(s32,1) & 7` of its own +0x32 byte array (index `ARG(s32,1) >> 3`)
 * is already set, does nothing. Otherwise sets that bit, sets its own
 * +0x6E byte to 1, and (if its own +0xF8 u16 counter is below 30)
 * increments it, then calls MaybeSetUnlockFlag(1)/(4)/(6) once the
 * counter crosses 10/20/30 respectively - almost certainly a "sound
 * event heard N times" unlock-progress tracker. g_soundEngineState is
 * deliberately re-read fresh at each step (never cached across calls),
 * matching retail's own repeated sda21 reloads.
 *
 * TRUE 100% (raw_bytes_match 47/47). Two independent register-allocation
 * fixes were needed: declaring `idx`/`mask` BEFORE the cached
 * `g_soundEngineState` pointer local (declaration order, not fill
 * order - same class as game/ActorEventHandlerCluster_8002E2AC.c) closed
 * 7 of 8 diffs; the last (a pure `and r0,r3,r4` vs `and r0,r4,r3`
 * operand-order tie-break) needed reading the bitmask byte into its own
 * temp BEFORE computing `mask` - permuter-found insight, applied here
 * in clean form rather than its raw messy diff.
 */
void OpMarkSoundEventFlagAndAdvanceUnlock(ActorEventRecord *dest, s32 *list) {
    s32 idx;
    s32 mask;
    u8 *snd = (u8 *) g_soundEngineState;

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

    *((u8 *) g_soundEngineState + 0x6E) = 1;

    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0x1E) {
        return;
    }
    (*(u16 *) ((u8 *) g_soundEngineState + 0xF8))++;

    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0xA) {
        MaybeSetUnlockFlag(1);
    }
    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0x14) {
        MaybeSetUnlockFlag(4);
    }
    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0x1E) {
        MaybeSetUnlockFlag(6);
    }
}

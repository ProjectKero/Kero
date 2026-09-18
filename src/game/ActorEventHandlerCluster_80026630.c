#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/MaybeLinkPoolNodeToChain.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/ActorManager.h"
#include "game/OpGetIndirectU16ArrayField0x46.h"

extern void *g_currentSaveSlot;
extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x80026630
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Entry 483 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: dest->result defaults to 0; if
 * g_currentSaveSlot is non-NULL, a 5-way branch chain on `stack[-1]`
 * (0..4) reads different g_currentSaveSlot fields - case 1 packs 3
 * separate bytes (+0x3B/+0x3C/+0x3D) into one little-endian-style value
 * rather than a plain word read. Real struct/field names unconfirmed.
 */
void OpReadSoundEngineField(ActorEventRecord *record, void *stack) {
    u8 *snd = (u8 *) g_currentSaveSlot;

    record->result = 0;
    if (snd == NULL) {
        return;
    }

    switch (((s32 *) stack)[-1]) {
    case 0:
        record->result = snd[0x3A];
        break;
    case 1:
        record->result = snd[0x3B] + (snd[0x3C] << 8) + (snd[0x3D] << 16);
        break;
    case 2:
        record->result = snd[0x40];
        break;
    case 3:
        record->result = snd[0x41];
        break;
    case 4:
        record->result = *(s32 *) (snd + 0x70);
        break;
    }
}

/**
 * @note Address: 0x800266C8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. If the global table
 * g_currentSaveSlot is non-NULL, reads its own element at `stack[-1]` (a
 * u16-stride array) offset +0x46 - re-derived as index+35's own
 * element (`index*2 + 0x46 == (index+35)*2 + 0`, remainder 0, same
 * technique as game/GetIndirectArrayField0x24.c) - into dest->result;
 * otherwise dest->result is 0. Real struct/field names unconfirmed.
 */
void OpGetIndirectU16ArrayField0x46(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_currentSaveSlot != NULL) {
        u16 *arr = (u16 *) g_currentSaveSlot;
        dest->result = arr[stack[-1] + 35];
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x800266F8
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * Entry 451 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: walks the linked list at `stack[-1]`'s own
 * +0x8 field (each node's own +0x4 is the next pointer), calling
 * MaybeLinkPoolNodeToChain(g_actorManager's own +0x4C field, `stack[-2]`'s own +0x14
 * u16, node's own +0x14 u16) for each node (not independently landed -
 * a pool/link-table helper); if the node's own +0x10 bit 0x4 is set, ORs
 * 0x20 into the returned pointer's own +0xC byte. After the loop, ORs
 * 0x20000240 into `stack[-1]`'s own +0x10 field (real disasm uses
 * `oris`/`ori` separately - 0x20000000 and 0x240, not one 16-bit
 * constant).
 */
void OpForwardFlagsToChain(ActorEventRecord *record, void *stack) {
    u8 *arg1 = (u8 *) ((s32 *) stack)[-2];
    u8 *arg2 = (u8 *) ((s32 *) stack)[-1];
    u8 *node = *(u8 **) (arg2 + 0x8);

    while (node != NULL) {
        void *ret = MaybeLinkPoolNodeToChain(g_actorManager->shapeTable,
                                 *(u16 *) (arg1 + 0x14),
                                 *(u16 *) (node + 0x14));

        if (*(u32 *) (node + 0x10) & 4) {
            *(u8 *) ((u8 *) ret + 0xC) |= 0x20;
        }
        node = *(u8 **) (node + 0x4);
    }
    {
        u32 flags = *(u32 *) (arg2 + 0x10);
        flags |= 0x20000000;
        flags |= 0x240;
        *(u32 *) (arg2 + 0x10) = flags;
    }
}

/**
 * @note Address: 0x80026784
 * @note Size: 0x74
 * @note Match: 100%
 *
 * Entry 450 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: looks up `stack[-3]` in an array (bounds-
 * checked against a u16 count) reached via `stack[-4]`'s own +0x74/+0xD0
 * pointer chain, then walks that entry's own linked chain (each
 * element's own +0x20 field is the stride to the next) up to its own
 * +0xE count, looking for the `stack[-2]`'th element and ORing `stack[-1]`
 * into its own +0xC u16 field. Real struct/field names unconfirmed.
 */
void OpOrChainElementField(ActorEventRecord *record, void *stack) {
    u8 *a = (u8 *) ((s32 *) stack)[-4];
    s32 idx = ((s32 *) stack)[-3];
    u8 *table = *(u8 **) (a + 0x74);
    u8 *arr = *(u8 **) (table + 0xD0);
    u16 count = *(u16 *) (arr + 0x2);

    if (idx < count) {
        u8 **arrBase = *(u8 ***) (arr + 0x4);
        u8 *elem = arrBase[idx];
        s32 n = *(u16 *) (elem + 0xE);
        s32 i;
        u8 *cur = elem + 0x20;

        for (i = 0; i < n; i++) {
            if (i == ((s32 *) stack)[-2]) {
                s32 val = *(u16 *) (cur + 0xC) | ((s32 *) stack)[-1];
                *(u16 *) (cur + 0xC) = (u16) val;
                return;
            }
            cur += *(s32 *) (cur + 0x20);
        }
    }
}

/**
 * @note Address: 0x800267F8
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Entry 449 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same walk-and-OR
 * shape as OpOrChainElementField above (no dedicated bounds check here,
 * only "count <= 0 -> return"): looks up `stack[-3]`'s own +0x14 u16 in
 * an 8-byte-stride table reached via lbl_8029A810's own +0x1168 pointer
 * (same shared blob used elsewhere, e.g. game/DrawEngineFlush.c), then
 * walks that entry's own linked chain looking for the `stack[-2]`'th
 * element and ORing `stack[-1]` into its own +0xC u16 field.
 */
void OpOrChainElementFieldAlt(ActorEventRecord *record, void *stack) {
    u8 *src = (u8 *) ((s32 *) stack)[-3];
    s32 idx2 = *(u16 *) (src + 0x14);
    u8 *base = *(u8 **) (lbl_8029A810 + 0x1168);
    u8 *elem = *(u8 **) (base + idx2 * 8 + 8);
    s32 n = *(u16 *) (elem + 0xE);
    s32 i;
    u8 *cur = elem + 0x20;

    for (i = 0; i < n; i++) {
        if (i == ((s32 *) stack)[-2]) {
            s32 val = *(u16 *) (cur + 0xC) | ((s32 *) stack)[-1];
            *(u16 *) (cur + 0xC) = (u16) val;
            return;
        }
        cur += *(s32 *) (cur + 0x20);
    }
}

/**
 * @note Address: 0x80026864
 * @note Size: 0x1A8
 * @note Match: 80.51%
 *
 * Entry 482 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: resolves a source array via
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-1]), copies its own
 * +0x4/+0x8/+0xC/+0x10 fields into g_levelTransitionParams' own
 * +0x0..+0x3 header bytes (the +0xC one, at +0x2, becomes a count),
 * then for each of that count's own 0x1C-strided source entries builds
 * a 0x24-strided "candidate" record at g_levelTransitionParams+0x4
 * (fields at +0x4/+0x10/+0x18/+0x1C/+0x20/+0x22, the record's own
 * "weight" living at +0x10). Runs a fixed 4-slot selection sort over an
 * `order[4]` array on the stack, ranking candidate indices by
 * descending weight, then gathers the first `count` sorted candidates'
 * own +0x4/+0x10 fields into g_levelTransitionParams' own +0xA8/+0x98
 * trailing arrays. Real struct/field names entirely unconfirmed -
 * mechanically transcribed from raw offsets, not independently
 * understood at a semantic level. NonMatching: structurally very close
 * to retail (nearly every instruction shape matches 1:1 on inspection),
 * but a substantial register-allocation/addressing-mode gap remains
 * (retail keeps the source pointer and per-field stride offsets in
 * separate registers with indexed addressing; our codegen strength-
 * reduces them into incrementing pointers with immediate addressing) -
 * not chased further given remaining time budget.
 */
void OpSelectLevelTransitionCandidates(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *src = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);
    u8 *base = (u8 *) &g_levelTransitionParams;
    u8 *cur = src;
    u8 *entry = base;
    s32 strideA = 0x1C;
    s32 strideB = 0x20;
    s32 i;
    u8 order[4];
    u8 *readPtr;
    u8 *dstA;
    u8 *dstB;

    base[0] = *(s32 *) (src + 0x4);
    base[1] = *(s32 *) (src + 0x8);
    base[2] = *(s32 *) (src + 0xC);
    base[3] = *(s32 *) (src + 0x10);

    for (i = 0; i < base[2]; i++) {
        entry[4] = *(s32 *) (cur + 0x14);
        *(s32 *) (entry + 0x10) = *(s32 *) (cur + 0x18);
        *(f32 *) (entry + 0x1C) = *(f32 *) (src + strideA);
        strideA += 0x1C;
        *(f32 *) (entry + 0x18) = *(f32 *) (src + strideB);
        strideB += 0x1C;
        *(u16 *) (entry + 0x20) = *(s32 *) (cur + 0x24);
        *(u16 *) (entry + 0x22) = *(s32 *) (cur + 0x28);
        *(u16 *) (entry + 0x24) = *(s32 *) (cur + 0x2C);
        cur += 0x1C;
        entry += 0x24;
    }

    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;

    for (i = 0; i < 4; i++) {
        s32 j;

        for (j = i + 1; j < 4; j++) {
            u8 *entryI = base + order[i] * 0x24;
            s32 weightI = *(s32 *) (entryI + 0x10);
            u8 *entryJ = base + order[j] * 0x24;
            s32 weightJ = *(s32 *) (entryJ + 0x10);

            if (weightI < weightJ) {
                u8 tmp = order[i];

                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    readPtr = order;
    dstA = base + 0xA8;
    dstB = base + 0x98;

    for (i = 0; i < base[2]; i++) {
        u8 *entryK = base + *readPtr * 0x24;

        readPtr++;
        *dstA = entryK[4];
        dstA++;
        *(s32 *) dstB = *(s32 *) (entryK + 0x10);
        dstB += 4;
    }
}

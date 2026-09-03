#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);

/**
 * @note Address: 0x80026864
 * @note Size: 0x1A8
 *
 * Entry 482 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: resolves a source array via
 * ResolveRelOffsetEntry(record->ownerPtr, list[-1]), copies its own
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
void OpSelectLevelTransitionCandidates(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *src = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);
    u8 *base = g_levelTransitionParams;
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

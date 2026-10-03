#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/GetItemPurchaseCount.h"
#include "game/OpGetSlotByteField0x84.h"
#include "game/SaveSlotState.h"


/**
 * @note Address: 0x8002A9B4
 * @note Size: 0x140
 * @note Match: 99.31% (fuzzy)
 *
 * Entry 351 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Decompiled via m2c
 * against the retail disasm (no unknown instructions) - real logic now
 * fully confirmed, using the already-established `PlayerRecord` array
 * (game/GameState.h, confirmed `g_levelData+0` stride 0xA0) and the
 * already-documented `g_currentSaveSlot+0x1D..0x22` per-category
 * counter mechanism (see game/SaveSlotState.h, discovered via this
 * exact function and sibling OpIncrementSoundCategoryCounter).
 *
 * `itemId = stack[-1]` (one-based category id, skip entirely if 0). If
 * `g_levelData` is NULL (no level loaded), just bumps the per-category
 * overflow counter exactly like OpIncrementSoundCategoryCounter below. Otherwise: counts how
 * many of the 5 counters at `g_currentSaveSlot+0x1E..0x22` already equal
 * `itemId`, then scans `g_levelData[stack[-2]]` (the player record
 * selected by `stack[-2]`)'s own `field0x85..field0x89` 5-byte slot array
 * for an empty (0) slot. On the first empty slot found: clamps the
 * counter to `0x63-count` (a SET, not an increment - only fires if the
 * raw counter read via `GetItemPurchaseCount` would otherwise exceed that cap),
 * records `itemId` into the slot, and returns. If all 5 slots are
 * already occupied, and the player's own `field0x17` byte is 0 (a
 * different reuse of the same physical byte `PlayerRecord`'s own doc
 * comment already names for an unrelated exit-time purpose - real
 * retail byte-level reuse, not a naming conflict), falls back to the
 * same plain overflow-counter increment as OpIncrementSoundCategoryCounter below/the NULL branch.
 * Real-world reading: "collecting a 6th copy of a category's item once
 * this player's own 5 on-screen slots are full just bumps the overall
 * counter instead."
 *
 * NonMatching (85.54% fuzzy, was 78.58%): retail's real disasm shows the
 * NULL branch AND the field0x17==0 fallback both independently re-verify
 * `itemId != 0` and independently re-load `g_currentSaveSlot`, matching
 * OpIncrementSoundCategoryCounter's own body duplicated inline at both
 * spots (kero_branch_duplication_pattern) rather than one shared
 * hoisted `state` local - reproducing that duplication (an actual call
 * to OpIncrementSoundCategoryCounter compiles as a real un-inlined
 * `bl`, so it's duplicated by hand instead) closed most of the gap.
 * Retail also computes `(u8*)player + 0x14` as its own intermediate
 * pointer, reused for both field0x17 (+3) and the field0x85 slot array
 * (+0x71) - expressing that split explicitly (instead of 2 separate
 * `player->` member accesses) closed more. Remaining gap: the item-
 * count loop over g_currentSaveSlot+0x1E..0x22 is a real MWCC auto-
 * unroller trip-count-heuristic plateau (retail keeps mtctr/bdnz; every
 * for/do-while phrasing tried unrolls fully or uses a compare-branch
 * loop instead - see this file's own configure.py Object() comment),
 * and the slot-scan loop's `slots[i]` read uses register-indexed
 * addressing in retail vs this compile's immediate-offset addressing -
 * not chased further.
 */
void OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 itemId = argStack[-1];

    if (itemId == 0) {
        return;
    }

    if (g_levelData == NULL) {
        /* Real disasm re-verifies itemId != 0 here and re-loads
         * g_currentSaveSlot independently of the branch below - same
         * duplicated-block shape as the field0x17==0 fallback below,
         * both matching OpIncrementSoundCategoryCounter's own body
         * verbatim (kero_branch_duplication_pattern) - an actual call
         * to that function compiles as a real `bl` (not inlined),
         * too small; duplicated inline instead. */
        SaveSlotData *state = g_currentSaveSlot;
        if (itemId == 0) {
            return;
        }
        if (GetItemPurchaseCount(state, itemId - 1) < 0x63) {
            state->itemCounts[itemId - 1]++;
        }
    } else {
        PlayerRecord *player = &((PlayerRecord *) g_levelData)[argStack[-2]];
        SaveSlotData *state = g_currentSaveSlot;
        s32 i;
        s32 count;
        u8 *sub = (u8 *) player + 0x14; /* real disasm computes this partial offset once
                                          * and reuses it for both field0x17 (sub+3) and
                                          * field0x85 (sub+0x71) below. */

        /* Retail compares the first five item counts here, where the
         * stocked items (stockedItems) would make sense. */
        for (i = count = 0; i < 5; i++) {
            if (state->itemCounts[i] == itemId) {
                count++;
            }
        }

        for (i = 0; i < 5; i++) {
            if (sub[i + 0x71] == 0) {
                if (GetItemPurchaseCount(state, itemId - 1) > 0x63 - count) {
                    state->itemCounts[itemId - 1] = 0x63 - count;
                }
                sub[i + 0x71] = (u8) itemId;
                return;
            }
        }

        if (sub[3] == 0) {
            if (itemId == 0) {
                return;
            }
            if (GetItemPurchaseCount(state, itemId - 1) < 0x63) {
                state->itemCounts[itemId - 1]++;
            }
        }
    }
}

/**
 * @note Address: 0x8002AAF4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Entry 334 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused. If
 * stack[-1] is nonzero, calls GetItemPurchaseCount(g_currentSaveSlot, stack[-1]-1)
 * (target not independently landed - signature is a working guess from
 * this call site); if the result is less than 99, increments the byte
 * counter at g_currentSaveSlot[stack[-1]]+0x1D.
 */
void OpIncrementSoundCategoryCounter(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    SaveSlotData *state = g_currentSaveSlot;
    s32 index = argStack[-1];

    if (index != 0) {
        if (GetItemPurchaseCount(state, index - 1) < 0x63) {
            state->itemCounts[index - 1]++;
        }
    }
}

/**
 * @note Address: 0x8002AB54
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Indexes g_levelData's per-player record
 * array (`stack[-1]` selects the player). If that player's own `+0x8B`
 * byte is 0, writes `dest->result = 0`; otherwise adds that same byte
 * as a raw pointer offset from the player record (real retail
 * behavior - not independently understood why) and writes the
 * resulting sub-record's `+0x84` byte into `dest->result`.
 */
void OpGetSlotByteField0x84(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    u8 *player = (u8 *) &records[stack[-1]];
    u8 flag = *(u8 *) (player + 0x8B);

    if ((s32) flag == 0) {
        dest->result = 0;
    } else {
        player += flag;
        dest->result = *(u8 *) (player + 0x84);
    }
}

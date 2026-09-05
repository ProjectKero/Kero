#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/fn_8006E3DC.h"

extern void *g_soundEngineState;

/**
 * @note Address: 0x8002A9B4
 * @note Size: 0x140
 *
 * Entry 351 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Decompiled via m2c
 * against the retail disasm (no unknown instructions) - real logic now
 * fully confirmed, using the already-established `PlayerRecord` array
 * (game/GameState.h, confirmed `g_levelData+0` stride 0xA0) and the
 * already-documented `g_soundEngineState+0x1D..0x22` per-category
 * counter mechanism (see game/SoundEngineState.h, discovered via this
 * exact function and sibling OpIncrementSoundCategoryCounter).
 *
 * `itemId = list[-1]` (one-based category id, skip entirely if 0). If
 * `g_levelData` is NULL (no level loaded), just bumps the per-category
 * overflow counter exactly like OpIncrementSoundCategoryCounter below. Otherwise: counts how
 * many of the 5 counters at `g_soundEngineState+0x1E..0x22` already equal
 * `itemId`, then scans `g_levelData[list[-2]]` (the player record
 * selected by `list[-2]`)'s own `field0x85..field0x89` 5-byte slot array
 * for an empty (0) slot. On the first empty slot found: clamps the
 * counter to `0x63-count` (a SET, not an increment - only fires if the
 * raw counter read via `fn_8006E3DC` would otherwise exceed that cap),
 * records `itemId` into the slot, and returns. If all 5 slots are
 * already occupied, and the player's own `field0x17` byte is 0 (a
 * different reuse of the same physical byte `PlayerRecord`'s own doc
 * comment already names for an unrelated exit-time purpose - real
 * retail byte-level reuse, not a naming conflict), falls back to the
 * same plain overflow-counter increment as OpIncrementSoundCategoryCounter below/the NULL branch.
 * Real-world reading: "collecting a 6th copy of a category's item once
 * this player's own 5 on-screen slots are full just bumps the overall
 * counter instead."
 */
void OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *state = (u8 *) g_soundEngineState;
    s32 itemId = args[-1];

    if (itemId == 0) {
        return;
    }

    if (g_levelData == NULL) {
        if (fn_8006E3DC(state, itemId - 1) < 0x63) {
            state[itemId + 0x1D]++;
        }
    } else {
        PlayerRecord *player = &((PlayerRecord *) g_levelData)[args[-2]];
        u8 *slots = &player->field0x85;
        s32 count = 0;
        s32 i = 0;

        do {
            if (state[i + 0x1E] == itemId) {
                count++;
            }
            i++;
        } while (i < 5);

        for (i = 0; i < 5; i++) {
            if (slots[i] == 0) {
                s32 remaining = 0x63 - count;

                if (fn_8006E3DC(state, itemId - 1) > remaining) {
                    state[itemId + 0x1D] = (u8) remaining;
                }
                slots[i] = (u8) itemId;
                return;
            }
        }

        if (player->field0x17 == 0 && fn_8006E3DC(state, itemId - 1) < 0x63) {
            state[itemId + 0x1D]++;
        }
    }
}

/**
 * @note Address: 0x8002AAF4
 * @note Size: 0x60
 *
 * Entry 334 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused. If
 * list[-1] is nonzero, calls fn_8006E3DC(g_soundEngineState, list[-1]-1)
 * (target not independently landed - signature is a working guess from
 * this call site); if the result is less than 99, increments the byte
 * counter at g_soundEngineState[list[-1]]+0x1D.
 */
void OpIncrementSoundCategoryCounter(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *state = (u8 *) g_soundEngineState;
    s32 index = args[-1];

    if (index != 0) {
        if (fn_8006E3DC(state, index - 1) < 0x63) {
            state[index + 0x1D]++;
        }
    }
}

/**
 * @note Address: 0x8002AB54
 * @note Size: 0x38
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Indexes g_levelData's per-player record
 * array (`list[-1]` selects the player). If that player's own `+0x8B`
 * byte is 0, writes `dest->result = 0`; otherwise adds that same byte
 * as a raw pointer offset from the player record (real retail
 * behavior - not independently understood why) and writes the
 * resulting sub-record's `+0x84` byte into `dest->result`.
 */
void OpGetSlotByteField0x84(ActorEventRecord *dest, s32 *list) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    u8 *player = (u8 *) &records[ARG(s32, 1)];
    u8 flag = *(u8 *) (player + 0x8B);

    if ((s32) flag == 0) {
        dest->result = 0;
    } else {
        player += flag;
        dest->result = *(u8 *) (player + 0x84);
    }
}

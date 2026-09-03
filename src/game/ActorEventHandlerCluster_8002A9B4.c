#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern void *g_soundEngineState;
extern s32 fn_8006E3DC(void *state, s32 index);

/**
 * @note Address: 0x8002A9B4
 * @note Size: 0x140
 *
 * Entry 351 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. Left as an empty stub: disasm
 * shows an item/inventory-slot handler keyed by `itemId = list[-1]`
 * (skips entirely if 0). If `g_levelData` is NULL, it just bumps a
 * per-item overflow counter (`g_soundEngineState[itemId]->unk1d`) via
 * `fn_8006E3DC(g_soundEngineState, itemId-1)` gated `< 0x63`(99).
 * Otherwise it scans `g_soundEngineState`'s own `unk1e..unk22` (5
 * bytes) counting how many equal `itemId`, then scans a per-level
 * 5-slot table at `g_levelData[list[-2]]->unk14->unk71..unk75` for an
 * empty (0) slot to place `itemId` into (with the same
 * fn_8006E3DC-gated overflow-counter bump first); if all 5 slots are
 * full and a `+0x14->unk3` "full" flag isn't set, falls back to the
 * same overflow-counter bump. Plausible real-world reading: "have you
 * collected N copies of item `itemId` on this level, cap at 99, track
 * per-level occupied slots" - but `g_levelData`'s struct isn't
 * established elsewhere in the codebase and `fn_8006E3DC`'s real
 * return-value meaning is unconfirmed, so this isn't guessed into code.
 */
void fn_8002A9B4(ActorEventRecord *record, void *list) {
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
void fn_8002AAF4(ActorEventRecord *record, void *list) {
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

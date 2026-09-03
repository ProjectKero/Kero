#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SoundEngineState.h"

/**
 * @note Address: 0x8002A22C
 * @note Size: 0x64
 *
 * Entry 484 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `key = list[-1] + 1`. If `key` matches
 * `g_soundEngineState`'s own `unk6`/`unk7`/`unk8` byte, `record->result
 * = 3`; otherwise `record->result = g_soundEngineState[list[-1]]->
 * unk9` (a byte, indexed by `list[-1]` directly off the state base).
 *
 * NonMatching, close (6/0x64 bytes) - `key`/`list[-1]` register roles
 * swapped versus retail; not resolved by declaration-order variants
 * tried, not chased further.
 */
void fn_8002A22C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *state = (u8 *) g_soundEngineState;
    s32 raw = args[-1];
    s32 key = raw + 1;

    if (state[6] == key) {
        record->result = 3;
        return;
    }
    if (state[7] == key) {
        record->result = 3;
        return;
    }
    if (state[8] == key) {
        record->result = 3;
        return;
    }
    record->result = state[raw + 9];
}

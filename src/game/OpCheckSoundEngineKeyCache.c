#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SoundEngineState.h"

/**
 * @note Address: 0x8002A22C
 * @note Size: 0x64
 *
 * Entry 484 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `key = ARG(s32,1) + 1`. If `key` matches
 * `g_soundEngineState`'s own `unk6`/`unk7`/`unk8` byte (a small 3-slot
 * recently-used key cache), `dest->result = 3`; otherwise `dest->result
 * = g_soundEngineState[ARG(s32,1)]->unk9` (a byte, indexed by
 * ARG(s32,1) directly off the state base - likely a per-key data table
 * starting right after the 3-slot cache).
 *
 * TRUE 100% (raw_bytes_match 25/25). The old `raw`/`key` register-role
 * swap (raw in retail's r6/key in r4, opposite in ours) was fixed by
 * declaring `key` textually BEFORE `raw` (even though `raw` is computed
 * first and `key` depends on it) - declaration order affects register
 * class assignment here independent of the actual init/use order,
 * same general class as [[kero_and_operand_order_byte_temp]] but for
 * plain register choice rather than a commutative-op operand order.
 */
void OpCheckSoundEngineKeyCache(ActorEventRecord *dest, s32 *list) {
    u8 *state = (u8 *) g_soundEngineState;
    s32 key;
    s32 raw = ARG(s32, 1);
    key = raw + 1;

    if (state[6] == key) {
        dest->result = 3;
        return;
    }
    if (state[7] == key) {
        dest->result = 3;
        return;
    }
    if (state[8] == key) {
        dest->result = 3;
        return;
    }
    dest->result = state[raw + 9];
}

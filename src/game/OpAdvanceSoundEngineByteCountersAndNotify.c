#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SoundEngineState.h"
#include "game/fn_80026D7C.h"


/**
 * @note Address: 0x8002A850
 * @note Size: 0x134
 *
 * Entry 457 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record`/`list` are dead. Counts how many of
 * `g_soundEngineState`'s `unk6`/`unk7`/`unk8` bytes are non-zero, then
 * for each of `unk9`..`unk23` (15 bytes): if the byte is 2 it becomes
 * 3, if it's 1 it becomes 2 (else unchanged), and each byte that ends
 * up > 2 also increments the count. If the final count reaches 12,
 * calls `fn_80026D7C(0x2D)`.
 *
 * NonMatching: values/control-flow confirmed correct (count init, the
 * 3-wide/5-iteration unrolled loop shape, and the threshold call all
 * match). Retail addresses each byte via `lbzx`/`stbx` (indexed off a
 * fixed base + per-iteration offset); our compile walks an
 * incrementing byte pointer instead - the project's known
 * indexed_load_store_plateau codegen class - not chased further.
 */
void OpAdvanceSoundEngineByteCountersAndNotify(ActorEventRecord *record, void *list) {
    u8 *state = (u8 *) g_soundEngineState;
    s32 count = 0;
    s32 i;

    if (state[6] != 0) {
        count++;
    }
    if (state[7] != 0) {
        count++;
    }
    if (state[8] != 0) {
        count++;
    }

    for (i = 9; i < 24; i++) {
        if (state[i] == 2) {
            state[i] = 3;
        } else if (state[i] == 1) {
            state[i] = 2;
        }
        if (state[i] > 2) {
            count++;
        }
    }

    if (count >= 12) {
        fn_80026D7C(0x2d);
    }
}

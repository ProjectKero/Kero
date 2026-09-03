#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;

/**
 * @note Address: 0x80026C40
 * @note Size: 0x4C
 *
 * Entry 429 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: same bit-index shape as
 * game/OpClearSoundEngineBit.c/game/ClearBitFlagInRecordArray1.c
 * (g_soundEngineState's own +0x32 byte array, bit `list[-1] & 7` of byte
 * `list[-1] >> 3`), but a pure test - writes 1 or 0 to dest->result
 * depending on whether the bit is set, or 0 if g_soundEngineState is
 * NULL. NonMatching: correct control flow/values, but a residual
 * register-allocation gap remains in the bit-test/select codegen.
 */
void fn_80026C40(ActorEventRecord *record, void *list) {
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

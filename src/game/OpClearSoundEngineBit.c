#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;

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
    s32 *listI = (s32 *) list;

    if (g_soundEngineState != NULL) {
        u8 *bits = (u8 *) g_soundEngineState;
        s32 idx = listI[-1];

        bits[(idx >> 3) + 0x32] &= ~(1 << (idx & 7));
    }
}

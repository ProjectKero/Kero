#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;

/**
 * @note Address: 0x80026C00
 * @note Size: 0x40
 *
 * Entry 430 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same
 * g_soundEngineState-indirect-u16-array shape as
 * game/GetIndirectU16ArrayField0x94.c, but OR-in-place: if
 * g_soundEngineState is non-NULL, ORs `list[-1]` into its own element at
 * `list[-2]`'s own +0x94 u16 (index `list[-2]+74`), then writes the
 * combined value to dest->result; otherwise dest->result is 0.
 */
void OpOrSoundEngineField(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;

    if (g_soundEngineState != NULL) {
        u8 *elemBase = (u8 *) g_soundEngineState + listI[-2] * 2;
        s32 val = *(u16 *) (elemBase + 0x94) | listI[-1];

        *(u16 *) (elemBase + 0x94) = (u16) val;
        record->result = (u16) val;
    } else {
        record->result = 0;
    }
}

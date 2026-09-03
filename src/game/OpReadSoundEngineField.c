#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;

/**
 * @note Address: 0x80026630
 * @note Size: 0x98
 *
 * Entry 483 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: dest->result defaults to 0; if
 * g_soundEngineState is non-NULL, a 5-way branch chain on `list[-1]`
 * (0..4) reads different g_soundEngineState fields - case 1 packs 3
 * separate bytes (+0x3B/+0x3C/+0x3D) into one little-endian-style value
 * rather than a plain word read. Real struct/field names unconfirmed.
 */
void OpReadSoundEngineField(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *snd = (u8 *) g_soundEngineState;

    record->result = 0;
    if (snd == NULL) {
        return;
    }

    switch (listI[-1]) {
    case 0:
        record->result = snd[0x3A];
        break;
    case 1:
        record->result = snd[0x3B] + (snd[0x3C] << 8) + (snd[0x3D] << 16);
        break;
    case 2:
        record->result = snd[0x40];
        break;
    case 3:
        record->result = snd[0x41];
        break;
    case 4:
        record->result = *(s32 *) (snd + 0x70);
        break;
    }
}

#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybePlayUISound(s32 soundId);
extern void *g_levelData;
extern u8 lbl_8016902C[];

/**
 * @note Address: 0x80027464
 * @note Size: 0x16C
 *
 * Entry 270 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Indexes into lbl_8016902C (a large raw table,
 * stride 0xE bytes per `list[-2]` entry) at `+list[-1]*2+2` for an s16
 * value. If non-negative, picks a UI sound id from g_levelData's own
 * +0x77B byte counter (0/1/2/other -> 0x133/0x134/0x135/0x136);
 * otherwise substitutes g_levelData's pending-event-id (+0x29C, unless
 * the +0x4 0x08000000 flag is set, in which case it's -1) - if that
 * equals 0xF, the s16 value from the table is treated as 0 instead;
 * otherwise the sound id becomes 0x169. If a sound id was picked (>=0),
 * plays it. Sets record->result to `(g_levelData->0x77B + 1) *
 * <the s16 value, possibly zeroed above>`. Finally, using
 * `1 << list[-1]` as a bit mask against the same table entry's own
 * +1/+0 bytes: resets g_levelData->0x77B to 0, or increments it
 * (capped at 3).
 */
void fn_80027464(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *entry = lbl_8016902C + listI[-2] * 0xE;
    s16 *row = (s16 *) entry;
    s32 level = row[listI[-1] + 1];
    s32 soundId = -1;

    if (level >= 0) {
        switch (*(u8 *) ((u8 *) g_levelData + 0x77B)) {
        case 0:
            soundId = 0x133;
            break;
        case 1:
            soundId = 0x134;
            break;
        case 2:
            soundId = 0x135;
            break;
        default:
            soundId = 0x136;
            break;
        }
    } else {
        s32 pendingId = (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29C);

        if (pendingId == 0xF) {
            level = 0;
        } else {
            soundId = 0x169;
        }
    }

    if (soundId >= 0) {
        MaybePlayUISound(soundId);
    }
    {
        s32 counter = *(u8 *) ((u8 *) g_levelData + 0x77B);

        record->result = (counter + 1) * level;
    }

    if (entry[1] & (1 << listI[-1])) {
        *(u8 *) ((u8 *) g_levelData + 0x77B) = 0;
        return;
    }
    if (entry[0] & (1 << listI[-1])) {
        *(u8 *) ((u8 *) g_levelData + 0x77B) += 1;
        if (*(u8 *) ((u8 *) g_levelData + 0x77B) > 3) {
            *(u8 *) ((u8 *) g_levelData + 0x77B) = 3;
        }
    }
}

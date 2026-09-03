#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern void MaybePlayUISound(s32 soundId);
extern u8 lbl_8016902C[];

/**
 * @note Address: 0x80027464
 * @note Size: 0x16C
 *
 * Entry 270 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: looks up a 16-bit `code` in a 2D table at
 * lbl_8016902C (row stride 0xE via `list[-2]`, column stride 2 via
 * `list[-1]`, field at +2). If `code` is negative, the same g_levelData
 * +0x4/+0x29C "flag" check used in game/fn_80027694.c decides whether
 * to zero `code` (no sound) or play soundId 0x169. Otherwise, a small
 * state machine on g_levelData's own +0x77B "mode" byte (0-3) picks a
 * soundId (0x133+mode, clamped at 0x136 for mode>=3) to play via
 * MaybePlayUISound. dest->result is set to `(mode+1) * code` (mode
 * re-read fresh). Finally, `1 << list[-1]` is tested against the
 * table row's own +0x1 byte (resets mode to 0 if set) or +0x0 byte
 * (increments mode, clamped to 3, if set). Real struct/field names
 * unconfirmed. NonMatching: correct control flow/values throughout
 * (verified byte-exact through the sound-selection state machine and
 * the flag-check branch), but a residual register-pairing gap remains
 * in the final result-write/mask-test tail.
 */
void fn_80027464(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *row = lbl_8016902C + listI[-2] * 0xE;
    s16 *entries = (s16 *) row;
    s32 code = entries[listI[-1] + 1];
    s32 soundId = -1;

    if (code >= 0) {
        s32 mode = *((u8 *) g_levelData + 0x77B);

        switch (mode) {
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
        s32 flag;

        if (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x08000000) {
            flag = -1;
        } else {
            flag = *(s32 *) ((u8 *) g_levelData + 0x29C);
        }
        if (flag == 0xF) {
            code = 0;
        } else {
            soundId = 0x169;
        }
    }

    if (soundId >= 0) {
        MaybePlayUISound(soundId);
    }

    {
        s32 mode2 = *((u8 *) g_levelData + 0x77B);
        s32 arg;
        s32 rowByte;
        s32 mask;

        record->result = (mode2 + 1) * code;
        arg = listI[-1];
        rowByte = row[1];
        mask = 1 << arg;

        if (rowByte & mask) {
            *((u8 *) g_levelData + 0x77B) = 0;
        } else if (row[0] & mask) {
            s32 newMode = *((u8 *) g_levelData + 0x77B) + 1;

            *((u8 *) g_levelData + 0x77B) = (u8) newMode;
            if (*((u8 *) g_levelData + 0x77B) > 3) {
                *((u8 *) g_levelData + 0x77B) = 3;
            }
        }
    }
}

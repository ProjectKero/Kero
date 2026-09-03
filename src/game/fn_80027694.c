#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80027694
 * @note Size: 0x78
 *
 * Entry 174 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: `delta` (`list[-1]`) is normally added to a
 * per-level-index tally at g_levelData's own +0xE-indexed (stride 0xA0)
 * sub-struct's own +0x7C field, clamped to [0, 999999]. If `delta` is
 * negative, it's first replaced with 0 UNLESS g_levelData's own +0x4
 * bit 0x08000000 is clear and its own +0x29C field equals 0xF, in which
 * case `delta` is instead forced to -1 (matching the tally's own sign
 * check exactly, i.e. effectively "subtract 1"). g_levelData is
 * deliberately re-read fresh at each step. Real struct/field names
 * unconfirmed. NonMatching: correct control flow/values throughout,
 * but a residual register-allocation gap remains (two locals swap
 * physical registers relative to retail).
 */
void fn_80027694(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    s32 val = listI[-1];

    if (val < 0) {
        s32 flag;

        if (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x08000000) {
            flag = -1;
        } else {
            flag = *(s32 *) ((u8 *) g_levelData + 0x29C);
        }
        if (flag == 0xF) {
            val = 0;
        }
    }

    {
        u8 *sub = (u8 *) g_levelData + *((u8 *) g_levelData + 0xE) * 0xA0;

        val = *(s32 *) (sub + 0x7C) + val;

        if (val < 0) {
            val = 0;
        } else if (val > 999999) {
            val = 999999;
        }
        *(s32 *) (sub + 0x7C) = val;
        record->result = val;
    }
}

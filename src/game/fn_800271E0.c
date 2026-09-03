#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x800271E0
 * @note Size: 0x78
 *
 * Entry 304 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: dest->result defaults to -1. If `list[-1]` is
 * negative, resets g_levelTransitionParams' own +0xA8..+0xAB bytes to
 * -1 and its own +0x2 byte (a small ring-buffer count/cursor) to 0, and
 * returns. Otherwise, if that count is already >= 4 it's clamped to 3
 * for this call's own use (the persistent counter is left untouched in
 * that case); otherwise the persistent counter is written back as
 * count+1, but THIS call still uses the pre-increment count. Either
 * way, the resulting count selects a slot at +0xA8+count that gets
 * `list[-1]` written into it, and dest->result is set to that count.
 * NonMatching: correct control flow/values throughout (the second half
 * is byte-exact), but the first (negative) branch has a residual
 * register-reuse gap - retail reuses the same register that holds -1
 * for both dest->result and the 4 byte stores, our codegen loads a
 * fresh 0xFF byte constant instead.
 */
void fn_800271E0(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;

    record->result = -1;

    if (listI[-1] < 0) {
        g_levelTransitionParams[0xAB] = -1;
        g_levelTransitionParams[0xAA] = -1;
        g_levelTransitionParams[0xA9] = -1;
        g_levelTransitionParams[0xA8] = -1;
        g_levelTransitionParams[0x2] = 0;
        return;
    }

    {
        s32 count = g_levelTransitionParams[0x2];

        if (count < 4) {
            g_levelTransitionParams[0x2] = (u8) (count + 1);
        } else {
            count = 3;
        }

        g_levelTransitionParams[count + 0xA8] = (u8) listI[-1];
        record->result = count;
    }
}

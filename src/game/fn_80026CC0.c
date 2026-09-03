#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;
extern void MaybeSetUnlockFlag(s32 a);

/**
 * @note Address: 0x80026CC0
 * @note Size: 0xBC
 *
 * Entry 427 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if g_soundEngineState is NULL, or bit
 * `list[-1] & 7` of its own +0x32 byte array (index `list[-1] >> 3`) is
 * already set, does nothing. Otherwise sets that bit, sets its own
 * +0x6E byte to 1, and (if its own +0xF8 u16 counter is below 30)
 * increments it, then calls MaybeSetUnlockFlag(1)/(4)/(6) once the
 * counter crosses 10/20/30 respectively. g_soundEngineState is
 * deliberately re-read fresh at each step (never cached across calls),
 * matching retail's own repeated sda21 reloads. NonMatching: correct
 * control flow/values throughout, but a residual register-allocation
 * gap remains in the bit-test/set region.
 */
void fn_80026CC0(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *snd = (u8 *) g_soundEngineState;
    s32 idx;
    s32 mask;

    if (snd == NULL) {
        return;
    }

    idx = listI[-1];
    mask = 1 << (idx & 7);

    if (snd[(idx >> 3) + 0x32] & mask) {
        return;
    }
    snd[(idx >> 3) + 0x32] |= mask;

    *((u8 *) g_soundEngineState + 0x6E) = 1;

    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0x1E) {
        return;
    }
    (*(u16 *) ((u8 *) g_soundEngineState + 0xF8))++;

    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0xA) {
        MaybeSetUnlockFlag(1);
    }
    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0x14) {
        MaybeSetUnlockFlag(4);
    }
    if (*(u16 *) ((u8 *) g_soundEngineState + 0xF8) >= 0x1E) {
        MaybeSetUnlockFlag(6);
    }
}

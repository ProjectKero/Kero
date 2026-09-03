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
 * `ARG(s32,1) & 7` of its own +0x32 byte array (index `ARG(s32,1) >> 3`)
 * is already set, does nothing. Otherwise sets that bit, sets its own
 * +0x6E byte to 1, and (if its own +0xF8 u16 counter is below 30)
 * increments it, then calls MaybeSetUnlockFlag(1)/(4)/(6) once the
 * counter crosses 10/20/30 respectively - almost certainly a "sound
 * event heard N times" unlock-progress tracker. g_soundEngineState is
 * deliberately re-read fresh at each step (never cached across calls),
 * matching retail's own repeated sda21 reloads.
 *
 * TRUE 100% (raw_bytes_match 47/47). Two independent register-allocation
 * fixes were needed: declaring `idx`/`mask` BEFORE the cached
 * `g_soundEngineState` pointer local (declaration order, not fill
 * order - same class as game/OpForwardTableLookupThreeVectors.c) closed
 * 7 of 8 diffs; the last (a pure `and r0,r3,r4` vs `and r0,r4,r3`
 * operand-order tie-break) needed reading the bitmask byte into its own
 * temp BEFORE computing `mask` - permuter-found insight, applied here
 * in clean form rather than its raw messy diff.
 */
void OpMarkSoundEventFlagAndAdvanceUnlock(ActorEventRecord *dest, s32 *list) {
    s32 idx;
    s32 mask;
    u8 *snd = (u8 *) g_soundEngineState;

    if (snd == NULL) {
        return;
    }

    idx = ARG(s32, 1);

    {
        u8 byteVal = snd[(idx >> 3) + 0x32];
        mask = 1 << (idx & 7);

        if (byteVal & mask) {
            return;
        }
        snd[(idx >> 3) + 0x32] |= mask;
    }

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

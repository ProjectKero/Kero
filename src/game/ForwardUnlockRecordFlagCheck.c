#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SoundEngineState.h"

/**
 * @note Address: 0x8002A6FC
 * @note Size: 0x1C
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Forwards a boolean (g_soundEngineState's own +0xB6 byte
 * non-zero) into dest->result - g_soundEngineState is the same
 * already-confirmed struct game/GetSoundEngineField.c/
 * game/ApplyUnlockMask.c operate on (a different field, +0xB6 vs +0x7C).
 * Graduated out of the sweep pile - real meaning of the +0xB6 flag
 * unconfirmed.
 */
void MaybeForwardUnlockRecordFlagCheck(ActorEventRecord *dest) {
    dest->result = (*((u8 *) g_soundEngineState + 0xB6) != 0);
}

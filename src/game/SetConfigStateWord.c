#include <dolphin/types.h>
#include "game/ConfigState.h"
#include "game/SetConfigStateWord.h"

extern ConfigState lbl_80263D90;

/**
 * @note Address: 0x80066E34
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - trivial setter for lbl_80263D90.word10.
 * Part of a small cluster of getters/setters into this same struct (see
 * siblings GetConfigStateWord.c/ResetConfigStateByte.c/
 * GetConfigStateWord0x4.c). 4 direct bl callers found, none yet
 * identified. Real struct/field names unconfirmed.
 */
void MaybeSetConfigStateWord(s32 unused, s32 value) {
    lbl_80263D90.word10 = value;
}

/**
 * @note Address: 0x80066E44
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Pure getter for lbl_80263D90.word10, pairing with
 * MaybeSetConfigStateWord (game/SetConfigStateWord.c). Real signature has
 * an s32 argument (see game/SetConfigStateWord.h) even though this body
 * never reads it. Sole bl caller at 0x8002ADC0
 * (OpForwardValueToDestField0x10_8, game/
 * ActorEventHandlerCluster_8002AD5C.c).
 */
s32 MaybeGetConfigStateWord(s32 arg) {
    return lbl_80263D90.word10;
}

/**
 * @note Address: 0x80066E54
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Confirmed real signature has an s32 argument (see game/
 * SetConfigStateWord.h) even though this body never reads it - both real
 * callers set up a genuine r3 argument before the `bl`. Resets
 * lbl_80263D90.active to 0. 2 direct bl callers found, neither yet
 * identified.
 */
void ResetConfigStateByte(s32 value) {
    lbl_80263D90.active = 0;
}

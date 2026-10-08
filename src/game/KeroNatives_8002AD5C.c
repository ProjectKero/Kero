#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/ResetConfigThreshold.h"
#include "game/ResetConfigState.h"
#include "game/SetConfigStateWord.h"
#include "game/GetConfigStateWord0x4.h"
#include "game/OpResetConfigThreshold.h"
#include "game/OpResetConfigStateByte.h"
#include "game/OpResetConfigState.h"
#include "game/OpSetConfigStateWord.h"
#include "game/OpGetConfigStateWord0x4.h"
#include "game/OpGetConfigStateWord.h"

/**
 * @note Address: 0x8002AD5C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Restores g_configState.threshold from its baseline while active
 * (ResetConfigThreshold); stack[-1] is passed but unused.
 */
void OpResetConfigThreshold(KeroFiber *unused, void *ctx) {
    ResetConfigThreshold(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD80
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets g_configState.word10 to stack[-1] (SetConfigStateWord); stack[-2]
 * is unused.
 */
void OpSetConfigStateWord(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetConfigStateWord(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ADA8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns g_configState.word10 (GetConfigStateWord); stack[-1] is passed
 * but unused.
 */
void OpGetConfigStateWord(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord(stack[-1]);
}

/**
 * @note Address: 0x8002ADDC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Clears g_configState.active (ResetConfigStateByte); stack[-1] is passed
 * but unused.
 */
void OpResetConfigStateByte(KeroFiber *unused, void *ctx) {
    ResetConfigStateByte(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AE00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns g_configState.threshold (GetConfigStateWord0x4); stack[-1] is
 * passed but unused.
 */
void OpGetConfigStateWord0x4(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord0x4(stack[-1]);
}

/**
 * @note Address: 0x8002AE34
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Activates g_configState with baseline stack[-1], scaling the threshold
 * by the active player's CPU accuracy when no pad drives it
 * (ResetConfigState); stack[-2] is unused.
 */
void OpResetConfigState(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ResetConfigState(stack[-2], stack[-1]);
}

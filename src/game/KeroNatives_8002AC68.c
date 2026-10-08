#include <dolphin/types.h>
#include <game/KeroVM.h>
#include <game/GameState.h>
#include "game/SetTimingCountdownStep.h"
#include "game/StartTimingCountdown.h"
#include "game/GetKeroResource.h"
#include "game/StopTimingCountdown.h"
#include "game/GetTimingPressError.h"
#include "game/ApplyCustomizationEntry.h"
#include "game/OpStopTimingCountdown.h"
#include "game/OpStartTimingCountdown.h"
#include "game/OpSetTimingCountdownStep.h"
#include "game/OpGetTimingPressError.h"
#include "game/OpApplyCustomizationEntry.h"

/**
 * @note Address: 0x8002AC68
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns the timing countdown's press error (GetTimingPressError);
 * stack[-1] is passed but unused.
 */
void OpGetTimingPressError(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetTimingPressError(stack[-1]);
}

/**
 * @note Address: 0x8002AC9C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Stops the timing countdown (StopTimingCountdown); stack[-1] is passed
 * but unused.
 */
void OpStopTimingCountdown(KeroFiber *unused, void *ctx) {
    StopTimingCountdown(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ACC0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the timing countdown's remaining step to stack[-1] and plays its
 * tick sound (SetTimingCountdownStep); stack[-2] is unused.
 */
void OpSetTimingCountdownStep(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetTimingCountdownStep(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ACE8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Starts the timing countdown at 4 (StartTimingCountdown); stack[-1] is
 * passed but unused.
 */
void OpStartTimingCountdown(KeroFiber *unused, void *ctx) {
    StartTimingCountdown(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD0C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Passes the player customization block (g_levelData + 0x808), resource
 * stack[-1] past its 4-byte header and g_levelData to
 * ApplyCustomizationEntry, which is empty in this build.
 */
void OpApplyCustomizationEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    ApplyCustomizationEntry((s32) g_levelData + 0x808, (u8 *) GetKeroResource(dest->vm, stack[-1]) + 4, (s32) g_levelData);
}

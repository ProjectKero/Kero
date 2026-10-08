#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/SetTimingCountdownStep.h"
#include "game/StartTimingCountdown.h"
#include "game/ResolveRelOffsetEntry.h"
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
 * Part of the large batch-mined ForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. True
 * 100%. Graduated out of the sweep pile - target GetTimingPressError not
 * independently landed.
 */
void OpGetTimingPressError(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetTimingPressError(stack[-1]);
}

/**
 * @note Address: 0x8002AC9C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpAssignResultsPlaceScaleRecords
 * (game/ForwardActorInitValue.c), forwarding to
 * StopTimingCountdown instead - which takes no real argument,
 * so this just discards its own forwarded value.
 */
void OpStopTimingCountdown(ActorEventRecord *unused, void *ctx) {
    StopTimingCountdown(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ACC0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpSetTimingCountdownStep(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetTimingCountdownStep(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ACE8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to StartTimingCountdown (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpStartTimingCountdown(ActorEventRecord *unused, void *ctx) {
    StartTimingCountdown(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD0C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Script op: resolves the entry named by `stack[-1]` and hands it, with the
 * player customization block (LevelData + 0x808), to ApplyCustomizationEntry,
 * which is empty in this build.
 */
void OpApplyCustomizationEntry(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    ApplyCustomizationEntry((s32) g_levelData + 0x808, (u8 *) ResolveRelOffsetEntry(dest->ownerPtr, stack[-1]) + 4, (s32) g_levelData);
}

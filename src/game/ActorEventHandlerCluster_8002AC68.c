#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/fn_8006E2F4.h"
#include "game/fn_8006E37C.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/ResetConfigStateByte2.h"
#include "game/fn_8006E288.h"
#include "game/Nop_80069BDC.h"
#include "game/OpForwardActorInitValue8.h"
#include "game/OpForwardActorInitValue9.h"
#include "game/OpForwardTwoValues22.h"
#include "game/OpForwardValueToDestField0x10_9.h"
#include "game/Thunk_8002AD0C.h"

/**
 * @note Address: 0x8002AC68
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. True
 * 100%. Graduated out of the sweep pile - target fn_8006E288 not
 * independently landed.
 */
void OpForwardValueToDestField0x10_9(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8006E288(stack[-1]);
}

/**
 * @note Address: 0x8002AC9C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to OpForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * ResetConfigStateByte2 instead - which takes no real argument,
 * so this just discards its own forwarded value.
 */
void OpForwardActorInitValue8(ActorEventRecord *unused, void *ctx) {
    ResetConfigStateByte2(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ACC0
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues22(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8006E2F4(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ACE8
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to fn_8006E37C (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue9(ActorEventRecord *unused, void *ctx) {
    fn_8006E37C(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD0C
 * @note Size: 0x38
 * @note Match: 100%
 *
 * True 100%. Reached only through g_actorEventOpcodeTable. Computes
 * ResolveRelOffsetEntry(dest->ownerPtr, stack[-1])+4 (the same "resolve
 * then +4" idiom as game/ActorEventHandlerCluster_80027300.c's OpSetLevelDataField0x85F8) and forwards it,
 * along with g_levelData+0x808 and g_levelData itself, to the confirmed
 * no-op Nop_80069BDC (see game/sweep/sweep_80069BDC.c) - the computed
 * arguments are discarded, so this call is observably a no-op in
 * retail too. Kept its existing "Thunk_" name (assigned before this
 * call chain was traced) rather than renaming. Graduated out of the
 * sweep pile.
 */
void Thunk_8002AD0C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    Nop_80069BDC((s32) g_levelData + 0x808, ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]) + 4, (s32) g_levelData);
}

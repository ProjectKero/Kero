#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern void MaybeResetConfigStateByte2(s32 value);
extern void fn_8006E2F4(s32 a, s32 b);
extern void fn_8006E37C(s32 value);

/**
 * @note Address: 0x8002AC68
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. True
 * 100%. Graduated out of the sweep pile - target fn_8006E288 not
 * independently landed.
 */
void MaybeForwardValueToDestField0x10_9(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_8006E288(s32 arg);

    dest->result = fn_8006E288(list[-1]);
}

/**
 * @note Address: 0x8002AC9C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeResetConfigStateByte2 instead - which takes no real argument,
 * so this just discards its own forwarded value. Same per-actor-type
 * dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl` callers found.
 */
void MaybeForwardActorInitValue8(s32 unused, void *ctx) {
    MaybeResetConfigStateByte2(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ACC0
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues22(ActorEventRecord *dest, s32 *list) {
    fn_8006E2F4(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002ACE8
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8006E37C instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue9(s32 unused, void *ctx) {
    fn_8006E37C(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD0C
 * @note Size: 0x38
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Computes
 * ResolveRelOffsetEntry(dest->ownerPtr, list[-1])+4 (the same "resolve
 * then +4" idiom as game/ActorEventHandlerCluster_80027300.c's MaybeSetLevelDataField0x85F8) and forwards it,
 * along with g_levelData+0x808 and g_levelData itself, to the confirmed
 * no-op Nop_80069BDC (see game/sweep/sweep_80069BDC.c) - the computed
 * arguments are discarded, so this call is observably a no-op in
 * retail too. Kept its existing "Thunk_" name (assigned before this
 * call chain was traced) rather than renaming. Graduated out of the
 * sweep pile.
 */
void Thunk_8002AD0C(ActorEventRecord *dest, s32 *list) {
    extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
    extern void Nop_80069BDC(s32 a, s32 b, s32 c);

    Nop_80069BDC((s32) g_levelData + 0x808, ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4, (s32) g_levelData);
}

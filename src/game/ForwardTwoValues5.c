#include <dolphin/types.h>

extern void MaybeInvokeMarkerCallbackC(s32 a, s32 b);

/**
 * @note Address: 0x8002B578
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: a stack frame just to forward 2 values
 * from list-8/list-4 to a 2-arg target - the same "dead first arg,
 * real data via list pointer" event-forwarder convention as
 * game/ActorEventForwarders.c, but forwarding a PAIR of values instead
 * of one. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table, see kero_dispatch_table_clusters_session
 * memory), no direct bl callers. Target function not independently
 * landed/verified.
 */
void MaybeForwardTwoValues5(s32 owner, void *list) {
    MaybeInvokeMarkerCallbackC(*(s32 *) ((u8 *) list - 8), *(s32 *) ((u8 *) list - 4));
}

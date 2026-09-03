#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x800272C4
 * @note Size: 0x20
 *
 * Entry 477 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: sets bit 0x4 of g_levelTransitionParams' own
 * +0x96 u16 flags field (same field ForwardLevelTransitionFlagBits.c
 * ORs into), then writes `list[-1]` into its own +0x28 byte.
 */
void OpSetLevelTransitionByte(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;

    *(u16 *) (g_levelTransitionParams + 0x96) |= 0x4;
    g_levelTransitionParams[0x28] = (u8) listI[-1];
}

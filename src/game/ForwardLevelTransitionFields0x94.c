#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include <game/GameState.h>
#include "game/OpForwardLevelTransitionFields0x94.h"

/**
 * @note Address: 0x80027620
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; field names
 * unconfirmed (same offsets NewGameSetup.c writes directly: entry[1]
 * into +0x95, entry[2] into +0x94). Event-forwarder shape (owner,
 * list) - list-8 into g_levelTransitionParams+0x95, list-4 into +0x94.
 * Reached only through g_actorEventOpcodeTable, entry 263 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpForwardLevelTransitionFields0x94(ActorEventRecord *owner, void *stack) {
    g_levelTransitionParams.mode1 = *(s32 *) ((u8 *) stack - 8);
    g_levelTransitionParams.mode0 = *(s32 *) ((u8 *) stack - 4);
}

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include <game/GameState.h>
#include "game/OpForwardLevelTransitionFlagBits0x96.h"

/**
 * @note Address: 0x800272E4
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; field name unconfirmed
 * (bit meanings not known). Event-forwarder shape (owner, list) - ORs
 * the low 16 bits of the event value into g_levelTransitionParams+0x96
 * (a u16 flags field; same struct NewGameSetup.c writes byte 0x96=1
 * into directly). Reached only through g_actorEventOpcodeTable, entry
 * 417 (no direct `bl` callers found anywhere else in the project).
 */
void OpForwardLevelTransitionFlagBits0x96(ActorEventRecord *owner, void *stack) {
    s32 value = *(s32 *) ((u8 *) stack - 4);
    g_levelTransitionParams.flags |= value;
}

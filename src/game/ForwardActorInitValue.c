#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/fn_8006FC38.h"
#include "game/OpForwardActorInitValue.h"


/**
 * @note Address: 0x80026A0C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * A tiny forwarding wrapper: forwards `*(ctx-4)` to fn_8006FC38. The
 * first parameter (`unused`) is genuinely dead - retail never touches
 * r3, only reads r4. Reached only through the per-actor-type
 * function-pointer table at g_actorEventOpcodeTable (508 entries).
 */
void OpForwardActorInitValue(ActorEventRecord *unused, void *ctx) {
    fn_8006FC38(*(s32 *) ((u8 *) ctx - 4));
}

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/fn_80086384.h"
#include "game/fn_8008645C.h"
#include "game/OpForwardIntEvent5.h"
#include "game/OpForwardIntEvent6.h"


/**
 * @note Address: 0x8002F1A0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to fn_80086384. Reached only through
 * g_actorEventOpcodeTable, entry 384 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardIntEvent5(ActorEventRecord *owner, void *stack) {
    fn_80086384(*(s32 *) ((u8 *) stack - 4));
}

/**
 * @note Address: 0x8002F1C4
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to fn_8008645C. Reached only through
 * g_actorEventOpcodeTable, entry 383 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardIntEvent6(ActorEventRecord *owner, void *stack) {
    fn_8008645C(*(s32 *) ((u8 *) stack - 4));
}

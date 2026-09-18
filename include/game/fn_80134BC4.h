#ifndef GAME_FN_80134BC4
#define GAME_FN_80134BC4

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

/* Still-undecompiled (0x80134BC4, size 0xB0). Sole confirmed caller:
 * game/ResolveCourseHandle.c, as `fn_80134BC4(actorManager->eventRecords, blob)`.
 * Per include/game/ActorEventRecord.h's own doc comment (found by tracing
 * `owner+4`/`owner+0xC`'s only real writer): this is the real "bind an
 * actor-event record pool to its course/state's shared bytecode
 * container" step - `owner->4 = &blob's codes[0]`,
 * `owner->0xC = &blob's offsetTable[0]`. Real body not yet read. */
void fn_80134BC4(ActorEventRecord *owner, void *blob);

#endif

#ifndef GAME_INITACTORSUBSTATETYPE3_H
#define GAME_INITACTORSUBSTATETYPE3_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The two hooks a sub-state type 3 carries: the first starts the state's
 * effect on the chained actors (SetChainedFieldFlag*), the second asks
 * whether it has cleared (IsChainedFieldClear*). */
typedef s32 (*SubStateHook)(void *ctx);

void InitActorSubStateType3(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear);

/* ApplyActorInitValue35(s32 arg): a real no-op that genuinely takes an argument it
 * never reads - NOT a caller/callee arg-count mismatch (a prior pass
 * wrongly inferred a 0-arg signature from the empty body alone, which is
 * unfalsifiable: an empty body compiles identically regardless of
 * declared parameter count). The sole caller's own disasm-confirmed
 * behavior of setting up a real argument is the actual evidence, and it
 * points the other way - same "dead-but-real parameter" pattern as
 * ReleasePoolNode/ProjectActorDecal elsewhere in this project. */
void ApplyActorInitValue35(s32 arg);

void SetActorExtraDataByteFlag0x10(void *actor);

#endif

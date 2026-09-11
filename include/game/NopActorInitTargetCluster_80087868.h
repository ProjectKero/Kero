#ifndef _GAME_NOPACTORINITTARGETCLUSTER_80087868
#define _GAME_NOPACTORINITTARGETCLUSTER_80087868

#include <dolphin/types.h>

void MaybeSetActorExtraDataByteFlag0x10(void *actor);

/* Nop_80087868(s32 arg): a real no-op that genuinely takes an argument it
 * never reads - NOT a caller/callee arg-count mismatch (a prior pass
 * wrongly inferred a 0-arg signature from the empty body alone, which is
 * unfalsifiable: an empty body compiles identically regardless of
 * declared parameter count). The sole caller's own disasm-confirmed
 * behavior of setting up a real argument is the actual evidence, and it
 * points the other way - same "dead-but-real parameter" pattern as
 * MaybeReleasePoolNode/MaybeSpawnMarkerDecalSlot elsewhere in this project. */
void Nop_80087868(s32 arg);

#endif

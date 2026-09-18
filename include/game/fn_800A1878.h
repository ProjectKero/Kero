#ifndef GAME_FN_800A1878
#define GAME_FN_800A1878

#include <dolphin/types.h>

/* Still-undecompiled (0x800A1878, size 0x368 - the immediate address-
 * contiguous sibling right after game/ResolveCourseHandle.c). Sole confirmed
 * caller: game/ResolveCourseHandle.c, which stores this call's return value
 * directly into `actorManager->poolNodeListHead`. Real 6-arg shape
 * confirmed via direct disasm of the caller (every one of r3-r8 is
 * explicitly set immediately before the `bl`, including a real
 * `mr r8, r23` the naive m2c reading of the caller alone missed): builds
 * some kind of pool-node/actor list from a raw record blob, given the
 * actor pool base, a count, a data pointer, a secondary count, and a
 * generation-like bias value read from `actorManager->shapeTable`'s own
 * +4 field. Real parameter names/semantics beyond that are unconfirmed -
 * this function's own body has not been read yet. */
void *fn_800A1878(void *actorPool, s32 flags, s32 count, void *data, s32 extra, u32 shapeTableGeneration);

#endif

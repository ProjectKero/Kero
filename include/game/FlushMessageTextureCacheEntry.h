#ifndef _GAME_FLUSHMESSAGETEXTURECACHEENTRY
#define _GAME_FLUSHMESSAGETEXTURECACHEENTRY

#include <dolphin/types.h>
#include "game/MessageTextureCacheEntry.h"

/* Real 4-arg ABI signature, confirmed via ground-truth disasm at 11
 * independent real call sites (game/Message.c's FlushTextRingSegment1/2
 * plus 9 more in game/CharacterSelectState.c and siblings) - every one
 * sets up r3(entry)/r4(srcPtr)/r5(size)/r6(flags). `size` (r5) is a
 * real, always-passed value that this function's OWN body
 * (game/FlushMessageTextureCacheEntry.c) never reads - a genuine
 * wider-caller/narrower-callee dead argument, not a nonexistent one
 * (matches this project's established pattern, see
 * kero_wider_caller_type_than_callee_storage memory). Previously
 * declared 3-arg here because earlier investigation, without
 * cross-referencing all 11 real callers, mistook the dead 4th slot for
 * a caller-side anomaly. */
void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);

#endif

#ifndef _GAME_FLUSHMESSAGETEXTURECACHEENTRY
#define _GAME_FLUSHMESSAGETEXTURECACHEENTRY

#include <dolphin/types.h>
#include "game/MessageTextureCacheEntry.h"

/* NOTE: this function's own real call-site shape is still unresolved -
 * game/HubTransitionEntry.c's 5 real call sites all populate a 4th
 * register (a genuine `srcPtr`/size pair beyond `entry`/`value`/`flags`)
 * and locally shadow this canonical 3-arg declaration instead of including
 * this header - see that file's own top comment. Kept as the 3-arg shape
 * here since this function's OWN disasm (game/FlushMessageTextureCacheEntry.c)
 * only ever reads r3(entry)/r4(value)/r6(flags). */
void MaybeFlushMessageTextureCacheEntry(void *entry, s32 value, s32 flags);

#endif

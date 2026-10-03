#ifndef GAME_BINDACTOREVENTRECORD_H
#define GAME_BINDACTOREVENTRECORD_H

#include <dolphin/types.h>

/* Real canonical signature - see game/ActorEventVM.c's own doc comment.
 * `b` indexes a shared type table (base+4), so it's a small int, not a
 * pointer; `c`/`d` are stored verbatim into the claimed slot and are
 * genuinely pointers at some real call sites, small int codes at
 * others - kept void* (cast at call sites that pass an int). */
s32 BindActorEventRecord(void *base, s32 b, void *c, void *d);

#endif

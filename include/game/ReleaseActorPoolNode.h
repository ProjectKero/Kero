#ifndef _GAME_RELEASEACTORPOOLNODE
#define _GAME_RELEASEACTORPOOLNODE

#include <dolphin/types.h>

/* fn_8002F588 real canonical signature is void(void*) - see
 * game/ReleaseActorPoolNode.c's own doc comment. Tested widening to
 * void* (returning its own local `record`) to match a phantom-read
 * outlier call site in game/DispatchChampionBallMarker.c: costs a real
 * 10-word regression on this Matching file for a return value only 1
 * of 6 real callers ever reads, so kept void here; that one outlier
 * call site is a documented, not-yet-fully-resolved local exception
 * (same class as SetActorExtraDataShortField0x28). */
void fn_8002F588(void *arg0);
void ReleaseActorPoolNode(void **nodeRef);

#endif

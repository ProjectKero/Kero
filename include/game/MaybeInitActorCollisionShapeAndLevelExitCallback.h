#ifndef _GAME_MAYBEINITACTORCOLLISIONSHAPEANDLEVELEXITCALLBACK
#define _GAME_MAYBEINITACTORCOLLISIONSHAPEANDLEVELEXITCALLBACK

#include <dolphin/types.h>

/* Real signature confirmed via ground-truth disasm; landed TRUE 100%
 * (see game/MaybeInitActorCollisionShapeAndLevelExitCallback.c's own top
 * comment for the full writeup). r3 is an actor pointer treated as a
 * CollisionNode* for its own flags/shapeIndex/extentMin/extentMax
 * fields, f1/f2 are the 2 float args. See game/
 * SetActorField0x17AndExtraDataShortField0x56.c for a verified-matching
 * caller that legitimately declares this 0-arg instead - its own single
 * `actor` parameter is already sitting in r3 and no float op precedes
 * the call, so the 3 real args arrive "for free" via register reuse
 * without any explicit C-level argument (same dead-argument-setup
 * pattern as game/ReleasePoolNode.c's callers); not reconciled onto
 * this header there since doing so would add real register setup
 * instructions retail's own call site never has. */
void MaybeInitActorCollisionShapeAndLevelExitCallback(void *actor, f32 b, f32 c);

#endif

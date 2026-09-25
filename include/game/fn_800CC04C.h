#ifndef _GAME_FN_800CC04C
#define _GAME_FN_800CC04C

#include <dolphin/types.h>

/* Still fully unclaimed - real signature inferred strictly from real
 * call sites. Widest real evidence (game/ActorEventHandlerCluster_8002AE94.c's
 * own OpForwardSoundParams1) is 7-arg with a genuine 3rd void* pointer
 * param; the file's own other, narrower 6-arg call site
 * (OpForwardSoundParams4) simply never needs that pointer. */
s32 fn_800CC04C(s32 a, s32 b, void *c, f32 d, f32 e, f32 f, f32 g);

#endif

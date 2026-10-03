#ifndef _GAME_INVOKEMARKERCALLBACKA
#define _GAME_INVOKEMARKERCALLBACKA

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* PlaySfxAtPosition at full volume. A's third argument is unused; callers
 * still pass a real value. */
void PlaySfxAtPositionA(s32 fxId, Vec *pos, s32 unused, f32 maxDistance);
void PlaySfxAtPositionB(s32 fxId, Vec *pos, f32 maxDistance);

#endif

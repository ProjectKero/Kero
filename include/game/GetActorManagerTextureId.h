#ifndef _GAME_GETACTORMANAGERTEXTUREID
#define _GAME_GETACTORMANAGERTEXTUREID

#include <dolphin/types.h>

/* Real signature (confirmed via disasm: retail's own index-shift has no
 * masking beyond a plain `slwi`, and its return has no `extsh` narrowing)
 * - both real callers (game/InitTargetLockState.c, game/fn_800511C8.c)
 * keep their own local `s16(u16)`-typed extern instead of this header,
 * since matching those types is what keeps THEIR OWN already-100%
 * codegen intact (same "declared type affects an unrelated caller's own
 * codegen" class this project documents elsewhere, e.g.
 * game/LevelStateUpdate.c's own AccumulateOptionalFloat note) - only
 * this function's own definition (game/GetActorManagerTextureId.c) uses this header. */
s32 GetActorManagerTextureId(s32 a);

#endif

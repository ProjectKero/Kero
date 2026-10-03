#include <dolphin/types.h>

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * RENAMED 2026-09-10 from InvokeMarkerCallbackC: a transparent
 * forwarding wrapper, same shape as PlaySfxAtPositionA/B (both
 * parameters pass straight through untouched) but NOT the same target -
 * despite living right next to fn_800CD31C (PlaySfxAtPosition's real
 * address), this instead calls ForwardToSndFXStartEx
 * (game/LevelExitSoundCategoryThunks.h; its own real body forwards to
 * sndFXStartEx, game/sndFXStartEx.c), a much simpler function that
 * just masks its 3 arguments to u16/u8/u8 and forwards them plus a
 * fixed 0 to sndFXStartEx - no position/float handling at all, unlike
 * the PlaySfxAtPosition family. This is genuinely NOT part of that
 * family despite the retail-contiguous address and the old "CallbackC"
 * name it used to carry - it's the same level-exit sound-category thunk
 * cluster as game/LevelExitSoundCategoryThunks.c/
 * game/InvokeMarkerCallbackD.c/game/InvokeMarkerCallbackE.c (all target
 * ForwardToSndFXStartEx), just physically separated in retail's own
 * layout. `b` is a plain byte value here, not a pointer. 2 direct `bl`
 * callers found (0x8002B58C, 0x80045B48).
 */
#include "game/LevelExitSoundCategoryThunks.h"
#include "game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.h"

void ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(s32 a, s32 b) {
    ForwardToSndFXStartEx(a, b, 0x40);
}

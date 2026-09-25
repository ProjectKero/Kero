#include <dolphin/types.h>

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 77.78% (fuzzy)
 *
 * RENAMED 2026-09-10 from MaybeInvokeMarkerCallbackC: a transparent
 * forwarding wrapper, same shape as PlaySfxAtPositionA/B (both
 * parameters pass straight through untouched) but NOT the same target -
 * despite living right next to fn_800CD31C (PlaySfxAtPosition's real
 * address), this instead calls ForwardToSndFXStartEx
 * (game/LevelExitSoundCategoryThunks.h; its own real body forwards to
 * the now-landed sndFXStartEx, game/
 * sndFXStartEx.c), a much simpler function that
 * just masks its 3 arguments to u16/u8/u8
 * and forwards them plus a fixed 0 to sndFXStartEx - no position/float
 * handling at all, unlike the PlaySfxAtPosition family. This is
 * genuinely NOT part of that family despite the retail-contiguous
 * address and the old "CallbackC" name it used to carry - it's the same
 * level-exit sound-category thunk cluster as game/
 * LevelExitSoundCategoryThunks.c/game/InvokeMarkerCallbackD.c/game/
 * InvokeMarkerCallbackE.c (all target ForwardToSndFXStartEx), just physically
 * separated in retail's own layout. `b` is a plain byte value here, not
 * a pointer. 2 direct `bl` callers found (0x8002B58C, 0x80045B48).
 *
 * game/PlayUISound.c's own call site independently confirms
 * ForwardToSndFXStartEx's real canonical signature is s32/s32/s32
 * (game/LevelExitSoundCategoryThunks.h) - retail's own compiled body
 * there explicitly masks all 3 args down before its own forward to
 * sndFXStartEx, proving the wider s32 shape is real, not a guess. Using
 * it here (rather than a second, narrower local declaration) costs a
 * real `clrlwi r3, r3, 16` masking instruction this call site's own u16
 * parameter doesn't strictly need, growing this function past its
 * previous exact byte count - this file is flipped to
 * `Object(NonMatching, ...)` as a result (retail's own real bytes still
 * get linked via dtk's asm-override path regardless, so this costs zero
 * DOL correctness risk, just decompiled-progress bookkeeping for this
 * one function). */
#include "game/LevelExitSoundCategoryThunks.h"

void ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(u16 a, u8 b) {
    ForwardToSndFXStartEx(a, b, 0x40);
}

#include <dolphin/types.h>

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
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
 * sndFXStartEx, proving the wider s32 shape is real, not a guess.
 *
 * This file is `Object(Matching, ...)` at a FIXED 0x800CC5BC-0x800CC5E0
 * retail address range (0x24 bytes, config/GKREB2/splits.txt) alongside
 * 2 other fixed-range Matching files in the same thunk cluster
 * (game/InvokeMarkerCallbackD.c/E.c). Switching this call to the real
 * s32 header adds a real `clrlwi r3, r3, 16` masking instruction here
 * (this call site's own `a` is a u16 formal parameter, not guaranteed
 * upper-bits-clean per the PPC ABI, so widening it to a real s32
 * argument is NOT free) - confirmed via a full from-scratch rebuild to
 * grow this function past its fixed address range and cascade 137,802
 * differing DOL words through the entire rest of the binary. This is a
 * genuine BUILD-CORRECTNESS constraint, not a match-percentage/style
 * preference exception (contrast with the FORBIDDEN "safe/tolerated
 * per-callsite narrowing" pattern - see default_to_improving_matches.md
 * STANDING PRIORITY #1) - kept on this local, narrower, already-correct
 * declaration because the alternative breaks the whole linked DOL, not
 * just this one function's own byte count.
 */
extern void ForwardToSndFXStartEx(u16 a, u8 b, u8 c);

void ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(u16 a, u8 b) {
    ForwardToSndFXStartEx(a, b, 0x40);
}

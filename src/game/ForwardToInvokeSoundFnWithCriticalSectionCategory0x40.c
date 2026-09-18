#include <dolphin/types.h>

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * RENAMED 2026-09-10 from MaybeInvokeMarkerCallbackC: a transparent
 * forwarding wrapper, same shape as MaybeInvokeMarkerCallbackA/B (both
 * parameters pass straight through untouched) but NOT the same target -
 * despite living right next to fn_800CD31C (MaybeInvokeMarker's real
 * address), this instead calls ForwardToInvokeSoundFnWithCriticalSection
 * (game/LevelExitSoundCategoryThunks.h; its own real body forwards to
 * the now-landed InvokeSoundFnWithCriticalSection, game/
 * InvokeSoundFnWithCriticalSection.c), a much simpler function that
 * just masks its 3 arguments to u16/u8/u8
 * and forwards them plus a fixed 0 to InvokeSoundFnWithCriticalSection - no position/float
 * handling at all, unlike the MaybeInvokeMarker family. This is
 * genuinely NOT part of that family despite the retail-contiguous
 * address and the old "CallbackC" name it used to carry - it's the same
 * level-exit sound-category thunk cluster as game/
 * LevelExitSoundCategoryThunks.c/game/InvokeMarkerCallbackD.c/game/
 * InvokeMarkerCallbackE.c (all target ForwardToInvokeSoundFnWithCriticalSection), just physically
 * separated in retail's own layout. `b` is a plain byte value here, not
 * a pointer. 2 direct `bl` callers found (0x8002B58C, 0x80045B48).
 *
 * game/PlayUISound.c's own call site confirms ForwardToInvokeSoundFnWithCriticalSection's 1st param
 * is s32-wide there, but THIS call site's own `a` (a u16 function
 * parameter, not guaranteed zero-extended into a full clean register)
 * genuinely needs the narrower u16 declaration - switching to the
 * shared s32 header adds a real `clrlwi r3, r3, 16` masking instruction
 * here that retail's own compile doesn't have (verified raw_bytes_match
 * regression). Kept local; both types are equally valid from the
 * callee's own unimplemented body, only the register-width contract at
 * each call site differs.
 */
extern void ForwardToInvokeSoundFnWithCriticalSection(u16 a, u8 b, u8 c);

void ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(u16 a, u8 b) {
    ForwardToInvokeSoundFnWithCriticalSection(a, b, 0x40);
}

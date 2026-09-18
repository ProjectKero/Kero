#include <dolphin/types.h>

/* ForwardToInvokeSoundFnWithCriticalSection's real 1st-param type is confirmed s32 at game/
 * PlayUISound.c's own call site (2026-09-10: real name, was fn_800CD3C8
 * - see game/LevelExitSoundCategoryThunks.h), but THIS call site's own
 * `a` (itself a u16 function parameter, not guaranteed zero-extended
 * into a full clean register) genuinely needs the narrower u16
 * declaration - switching to the shared s32 header adds a real
 * `clrlwi r3, r3, 16` masking instruction here that retail's own
 * compile doesn't have (verified raw_bytes_match regression). Kept
 * local since both types are equally valid from the callee's own
 * unimplemented body - only the register-width contract at each call
 * site differs. */
extern void ForwardToInvokeSoundFnWithCriticalSection(u16 a, u8 b, u8 c);

/**
 * @note Address: 0x800CC56C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm. Sibling of ForwardToInvokeSoundFnWithCriticalSectionCategory0x40
 * (game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c): same ForwardToInvokeSoundFnWithCriticalSection(u16, u8, u8) target,
 * but with the fixed/forwarded argument roles swapped - here the middle
 * argument is the fixed 0x7F flags value (matching MaybeInvokeMarkerCallbackA/B's
 * flags8) and the caller's own 2nd argument is forwarded straight through
 * as the 3rd slot instead of being replaced by a constant.
 */
void fn_800CC56C(u16 a, u8 c) {
    ForwardToInvokeSoundFnWithCriticalSection(a, 0x7f, c);
}

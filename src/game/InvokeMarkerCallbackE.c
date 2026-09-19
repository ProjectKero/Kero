#include <dolphin/types.h>

/* Same genuine per-call-site type divergence as game/
 * InvokeMarkerCallbackD.c - see its comment. */
extern void ForwardToSndFXStartEx(u16 a, u8 b, u8 c);

/**
 * @note Address: 0x800CC594
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Same ForwardToSndFXStartEx(u16, u8, u8) target as
 * ForwardToInvokeSoundFnWithCriticalSectionCategory0x40/PlaySfxPanned,
 * but BOTH the 2nd (0x7F) and 3rd (0x40) arguments are fixed constants
 * here - only the 1st argument is forwarded from the caller.
 */
void PlaySfx(u16 a) {
    ForwardToSndFXStartEx(a, 0x7f, 0x40);
}

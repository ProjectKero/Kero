#include <dolphin/types.h>

/* Same genuine per-call-site type divergence as game/
 * InvokeMarkerCallbackD.c - see its comment. (2026-09-10: real name is
 * ForwardToInvokeSoundFnWithCriticalSection, was fn_800CD3C8 - see game/LevelExitSoundCategoryThunks.h) */
extern void ForwardToInvokeSoundFnWithCriticalSection(u16 a, u8 b, u8 c);

/**
 * @note Address: 0x800CC594
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm. Same ForwardToInvokeSoundFnWithCriticalSection(u16, u8, u8) target
 * as ForwardToInvokeSoundFnWithCriticalSectionCategory0x40/fn_800CC56C, but BOTH the 2nd (0x7F) and
 * 3rd (0x40) arguments are fixed constants here - only the 1st argument
 * is forwarded from the caller.
 */
void fn_800CC594(u16 a) {
    ForwardToInvokeSoundFnWithCriticalSection(a, 0x7f, 0x40);
}

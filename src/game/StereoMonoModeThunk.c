#include <dolphin/types.h>

/* 2026-09-10: real target is SetSoundModeByte (was fn_800CDE34, then
 * MaybeSetDebugStateFlagByte - "Debug" was a guess; this thunk's own
 * caller, game/OptionsMenu.c's real Options-menu Stereo/Mono row, plus
 * the callee's own OSSetSoundMode call, confirm it's a real sound-mode
 * mirror byte, game/SoundModeByte.c - real signature `void(s32 arg0)`),
 * but THIS call site genuinely passes zero C-visible arguments - a dead
 * r3 from the caller is what actually reaches the real function's own
 * arg0, matching retail's own bytes. Kept as a local 0-arg extern
 * rather than the real header, which would force a real argument this
 * call site doesn't have. */
extern void SetSoundModeByte(void);

/**
 * @note Address: 0x800CC608
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to SetSoundModeByte (a stereo/mono
 * mode setter) - takes no real argument; every confirmed caller
 * (game/OptionsMenu.c) sets up a dead r3 before calling, matching
 * retail's own bytes.
 */
void ForwardZeroArgToSetSoundModeByte(void) {
    SetSoundModeByte();
}

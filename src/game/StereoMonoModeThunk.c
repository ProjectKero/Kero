#include <dolphin/types.h>

/* 2026-09-10: real target is MaybeSetDebugStateFlagByte (was fn_800CDE34,
 * game/SetDebugStateFlagByte.c - real signature `void(s32 arg0)`), but
 * THIS call site genuinely passes zero C-visible arguments - a dead r3
 * from the caller (game/OptionsMenu.c) is what actually reaches the
 * real function's own arg0, matching retail's own bytes. Kept as a
 * local 0-arg extern rather than the real header, which would force a
 * real argument this call site doesn't have. */
extern void MaybeSetDebugStateFlagByte(void);

/**
 * @note Address: 0x800CC608
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to MaybeSetDebugStateFlagByte (a
 * stereo/mono mode setter) - takes no real argument; every confirmed
 * caller (game/OptionsMenu.c) sets up a dead r3 before calling, matching
 * retail's own bytes. True 100%. Graduated out of the sweep pile.
 */
void Thunk_800CC608(void) {
    MaybeSetDebugStateFlagByte();
}

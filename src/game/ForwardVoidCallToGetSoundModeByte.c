#include <dolphin/types.h>
#include "game/SoundModeByte.h"
#include "game/ForwardVoidCallToGetSoundModeByte.h"
#include "game/ForwardVoidCallToGetDebugStateFlagByte.h"

/**
 * @note Address: 0x800CD004
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Real u8 passthrough forwarder to the confirmed GetSoundModeByte
 * (game/SoundModeByte.c) - this function's own disasm can't distinguish
 * "returns the real value" from "genuinely void, MWCC just didn't bother
 * clobbering r3" (both compile identically), but real retail code wouldn't
 * spend a `bl` plus its own stack frame calling a pure getter only to discard
 * the result - a caller that actually reads it just hasn't been decompiled
 * yet.
 */
s32 ForwardToGetSoundModeByte(void) {
    return GetSoundModeByte();
}

/**
 * @note Address: 0x800CD024
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of ForwardToGetSoundModeByte above: a real
 * no-op stub (a bare `blr`). Its own body can't prove whether it takes
 * an argument - a function that ignores its argument compiles
 * identically either way - but its confirmed caller
 * (game/LevelStateUpdate.c) really does set up r3=0 before this exact
 * `bl` (matching retail's own bytes at the CALLER's call site), so the
 * real signature does take an argument; matched here to agree with
 * that caller's own local `s32`-arg extern.
 */
void OnLevelMessageClosed(s32 arg0) {
}

#include <dolphin/types.h>
#include "game/SoundModeByte.h"

/**
 * @note Address: 0x800CD004
 * @note Size: 0x20
 *
 * Transparent forwarder to the confirmed GetSoundModeByte
 * (game/SoundModeByte.c). Whether the real source is void-returning
 * (discarding GetSoundModeByte's result) or a real u8 passthrough is
 * NOT decidable from this function's own disasm alone - its epilogue
 * never explicitly clobbers r3 after the `bl` either way, since MWCC
 * has no reason to touch r3 for a genuinely void function either. No
 * confirmed caller exists to settle it (a caller that reads r3 after
 * calling this would prove the passthrough; none found yet). Kept
 * void, the weaker/more conservative claim, until one is found. True
 * 100%. Graduated out of the sweep pile.
 */
void Thunk_800CD004(void) {
    GetSoundModeByte();
}

/**
 * @note Address: 0x800CD024
 * @note Size: 0x4
 *
 * Retail-contiguous sibling of Thunk_800CD004 above: a real no-op
 * stub (a bare `blr`). Its own body can't prove whether it takes an
 * argument - a function that ignores its argument compiles identically
 * either way - but its confirmed caller (game/LevelStateUpdate.c)
 * really does set up r3=0 before this exact `bl` (matching retail's
 * own bytes at the CALLER's call site), so the real signature does
 * take an argument; matched here to agree with that caller's own local
 * `s32`-arg extern. True 100%.
 */
void Nop_800CD024(s32 arg0) {
}

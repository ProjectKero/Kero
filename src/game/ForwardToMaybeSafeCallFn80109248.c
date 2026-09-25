#include <dolphin/types.h>
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CD3A8
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Transparent forwarder to the real musyx sndFXKeyOff(SND_VOICEID)
 * (src/musyx/runtime/snd_synthapi.c) - a previous investigation pass
 * wrongly attributed this to a nonexistent game/
 * SoundCriticalSectionWrapperTriple.c file with a fabricated
 * s32(s32) signature; ground-truth disasm confirms the real `bl`
 * target is musyx's own sndFXKeyOff at 0x8010A114 (same
 * misattribution class already fixed for sndCheckEmitter/
 * game/ForwardVoidCallToGetMarkerStateBit.c). r3 is simply forwarded
 * through untouched from this function's own entry. Confirmed caller
 * is game/LevelExitDebugFlagAndSoundThunks.c's
 * AlsoForwardToMaybeSafeCallFn80109248.
 */
BOOL ForwardToMaybeSafeCallFn80109248(SND_VOICEID vid) { // FIXME: name is out of date with known dest
    return sndFXKeyOff(vid);
}

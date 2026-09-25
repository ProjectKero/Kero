#include <dolphin/types.h>
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CD3A8
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MusyX sndFXKeyOff.
 */
BOOL ForwardToSndFXKeyOff(SND_VOICEID vid) {
    return sndFXKeyOff(vid);
}

#include <dolphin/types.h>
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CD52C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent forwarder to the real musyx sndCheckEmitter(SND_EMITTER*)
 * (src/musyx/runtime/snd3d.c) - a previous investigation pass wrongly
 * attributed this to a nonexistent game/GetMarkerStateBit.c file with a
 * fabricated (void*)->s32 signature; ground-truth disasm confirms the
 * real `bl` target is musyx's own sndCheckEmitter at 0x801196F8. r3 is
 * simply forwarded through untouched from this function's own entry
 * (this thunk's own real caller/em pointer not independently confirmed). */
#include "game/ForwardToGetMarkerStateBit.h"
BOOL ForwardToGetMarkerStateBit(SND_EMITTER *em) {
    return sndCheckEmitter(em);
}

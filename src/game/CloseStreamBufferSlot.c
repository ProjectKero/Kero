#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"


/**
 * @note Address: 0x8012EAE0
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Closes a DVD audio stream slot: calls the real SDK
 * `DVDClose((DVDFileInfo *)slot)`, then clears the slot's own busy bit
 * in `g_streamBufferMask` - the slot index is recovered from the pointer
 * difference against `g_streamBuffers`.
 */
void CloseStreamBufferSlot(StreamBuffer *slot) {

    DVDClose((DVDFileInfo *) slot);
    g_streamBufferMask &= ~(1 << (slot - g_streamBuffers));
}

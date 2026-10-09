#include <dolphin/types.h>
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"


/**
 * @note Address: 0x8012ECC4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Clears g_streamBufferMask to 0 (real meaning unconfirmed - a startup/boot
 * flag byte). Always returns 0; the unnamed int parameter is unused.
 */
int ClearStartupFlag(int)
{
    g_streamBufferMask = 0;
    return 0;
}

extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

/**
 * @note Address: 0x8012ECD4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Installs `newCallback` as g_dvdStreamStatusCallback (invoked by
 * game/StreamBuffer.c's own ServiceStreamBuffer during an async DVD-read
 * poll, see that file's own comment) and returns the previously-installed
 * callback.
 */
DvdStreamStatusCallback SetDvdStreamStatusCallback(DvdStreamStatusCallback newCallback)
{
    DvdStreamStatusCallback old = g_dvdStreamStatusCallback;
    g_dvdStreamStatusCallback = newCallback;
    return old;
}

/**
 * @note Address: 0x8012ECE4
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Clears the repeatEnabled/repeatFlags fields on every PadSlotTable entry
 * whose bit is set in `mask`.
 */
void ClearPadSlotFlags(u32 mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            PadSlotTable[i].repeatEnabled = 0;
            PadSlotTable[i].repeatFlags = 0;
        }
    }
}

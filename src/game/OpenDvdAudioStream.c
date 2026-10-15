#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/FrontEnd.h"
#include "game/FormatLangSuffixedFilename.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"


/**
 * @note Address: 0x8012EBD4
 * @note Size: 0xF0
 *
 * Opens the file `*path` (with the language suffix filled in) on the first
 * free stream buffer and resets its read state, for reading as it plays
 * (THP movies). Returns the buffer, or NULL if none is free or the open
 * fails. OpenAndReadDvdAudioStream is the read-it-all counterpart.
 * @note Match: 100%
 */
StreamBuffer *OpenDvdAudioStream(char **path, char *mode) {

    char filename[0x110];
    StreamBuffer *slot;
    s32 slotIndex;

    FormatLangSuffixedFilename(filename, *path);

    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        if (!((1 << slotIndex) & g_streamBufferMask)) {
            break;
        }
    }

    if (slotIndex >= 4) {
        return NULL;
    }

    slot = &g_streamBuffers[slotIndex];
    if (DVDOpen(filename, (DVDFileInfo *) slot)) {
        slot->writePos = 0;
        slot->cachedAvail = 0;
        slot->flag = 0;
        slot->cachedReadPtr = NULL;
        g_streamBufferMask |= 1 << slotIndex;
        return slot;
    }

    return NULL;
}

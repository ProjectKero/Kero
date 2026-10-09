#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/FrontEnd.h"
#include "doom/z_zone.h"
#include "game/FormatLangSuffixedFilename.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"
#include "game/OpenAndReadDvdAudioStream.h"


/* Opens `filename` in the first free stream slot, or returns NULL if every
 * slot is busy or the open fails. */
static inline StreamBuffer *OpenStreamBufferSlot(char *filename) {
    StreamBuffer *slot;
    s32 slotIndex;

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

/**
 * @note Address: 0x8012E70C
 * @note Size: 0x180
 * @note Match: 100% (fuzzy)
 *
 * Reads the whole language-suffixed file named by `*path` into a new heap
 * buffer through a free stream slot, storing its size in `*out`. Returns
 * the buffer, or NULL if no slot was free, the file wouldn't open, or the
 * allocation failed.
 */
void *OpenAndReadDvdAudioStream(char **path, s32 *out) {

    char filename[0x100];
    StreamBuffer *slot;
    void *buf = NULL;

    *out = 0;

    FormatLangSuffixedFilename(filename, *path);

    slot = OpenStreamBufferSlot(filename);
    if (slot != NULL) {
        u32 limit = slot->limit;

        buf = Z_Malloc(limit);
        if (buf != NULL) {
            *out = ServiceLargeStreamBuffer(buf, 1, limit, slot);
        }
        DVDClose((DVDFileInfo *) slot);
        g_streamBufferMask &= ~(1 << (slot - g_streamBuffers));
    }

    return buf;
}

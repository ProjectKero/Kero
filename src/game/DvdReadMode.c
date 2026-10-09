#include <dolphin/types.h>
#include "game/DvdReadMode.h"
#include "game/GameStates.h"

/**
 * @note Address: 0x8012E548
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Forces g_useAsyncDvdRead to 0 (the plain-synchronous DVD read mode).
 */
void SetSyncDvdRead(void) {
    g_useAsyncDvdRead = 0;
}

/**
 * @note Address: 0x8012E554
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Sets g_useAsyncDvdRead to `useAsync` (a raw passthrough store).
 */
void SetDvdReadMode(s32 useAsync) {
    g_useAsyncDvdRead = useAsync;
}

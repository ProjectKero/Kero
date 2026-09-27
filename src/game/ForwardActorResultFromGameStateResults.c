#include <dolphin/types.h>
#include "game/ResultsScreenContext.h"
#include "game/TypewriterText.h"

/**
 * @note Address: 0x8006F76C
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_RESULTS. Tail-forwards IsTypewriterTextFinished's return value,
 * passing the field at `g_resultsScreenContext+0x13CC` - genuinely a pointer
 * (IsTypewriterTextFinished dereferences it once more), cast at this one use
 * site rather than given a real struct field, since `g_resultsScreenContext`
 * itself is still an opaque untyped blob accessed via raw offset casts
 * project-wide (10+ files) - a real struct for it is a separate,
 * larger undertaking out of scope here.
 */
s32 IsResultsMessageFinished(void) {
    return IsTypewriterTextFinished(g_resultsScreenContext->messageText);
}

#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GetLanguage.h"

/**
 * @note Address: 0x8002C2A8
 * @note Size: 0x30
 *
 * Event-forwarder: same "dest+0x10" result-buffer convention as the
 * MaybeForwardValueToDestField0x10_N cluster, but calls the already-named
 * MaybeGetLanguage(dest) directly instead of going through list[-1].
 * Reached only through g_actorInitValueHandlers. True 100%. Graduated
 * out of the sweep pile.
 */
void MaybeForwardLanguageToDestField0x10(ActorEventRecord *dest) {
    dest->result = MaybeGetLanguage((s32) dest);
}

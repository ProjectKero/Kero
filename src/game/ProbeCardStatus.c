#include <dolphin/types.h>
#include <dolphin/card.h>
#include "game/ProbeCardStatus.h"

/**
 * @note Address: 0x8009D334
 * @note Size: 0xB0
 * @note Match: 100.00% (fuzzy)
 *
 * The out-of-line copy of ClassifyCardProbe. Written out rather than as a
 * call to the inline, which puts memSize and sectorSize in the opposite
 * stack slots.
 */
s32 ProbeCardStatus(SaveSlotSelectState *state, s32 channel) {
    s32 memSize;
    s32 sectorSize;

    switch (CARDProbeEx(channel, &memSize, &sectorSize)) {
    case CARD_RESULT_BUSY:
        return 0;
    case CARD_RESULT_FATAL_ERROR:
    case CARD_RESULT_NOCARD:
        return 3;
    case CARD_RESULT_WRONGDEVICE:
        return 2;
    case CARD_RESULT_READY:
        state->cardMemSize[channel] = memSize;
        state->cardSectorSize[channel] = sectorSize;
        return 1;
    default:
        return 0;
    }
}

#ifndef GAME_PROBECARDSTATUS_H
#define GAME_PROBECARDSTATUS_H

#include <dolphin/types.h>
#include <dolphin/card.h>
#include "game/SaveSlotSelectState.h"

s32 ProbeCardStatus(SaveSlotSelectState *state, s32 channel);

/* Probes `channel`'s Memory Card and classifies the result for the save
 * screens' `cardStatus`: 1 ready (caching its memSize/sectorSize in
 * `state`), 2 wrong device, 3 no card or a fatal error, 0 busy or anything
 * else. ProbeCardStatus is the same code out of line. */
static inline s32 ClassifyCardProbe(SaveSlotSelectState *state, s32 channel) {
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

#endif

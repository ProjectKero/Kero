#include <dolphin/types.h>
#include "doom/z_zone.h"
#include "game/DestroyTextWindow.h"

/**
 * @note Address: 0x800CEC28
 * @note Size: 0x20
 * @note Match: 100%
 *
 * The body has exactly one bl to Z_Free. It passes its own
 * incoming argument straight through with no r3 setup at all (unlike
 * Z_Free's other 8 real call sites, all "Z_Free(ptr); ptr=0;") -
 * genuinely takes a dead pass-through parameter, same class as
 * game/AmbientSoundChannel.c's SetAmbientSoundChannelVolume and
 * GameBoot's FlushTextRingSegment1/2 elsewhere. Real
 * caller not yet found (likely referenced by address via a function-pointer
 * table, no direct `bl` site in the whole DOL).
 */
void DestroyTextWindow(void *ptr) {
    Z_Free(ptr);
}

#include <dolphin/types.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x800CEC28
 * @note Size: 0x20
 * @note Match: 100%
 *
 * True 100%. Real body has exactly ONE bl to GameHeapFree (a raw m2c
 * `M2C_UNK GameHeapFree();` K&R-declaration artifact in the original
 * sweep-file output looked like a second call but wasn't). That one
 * real call passes its own incoming argument straight through with no
 * r3 setup at all (unlike GameHeapFree's other 8 real call sites, all
 * "GameHeapFree(ptr); ptr=0;") - genuinely takes a dead pass-through
 * parameter, same class as game/AmbientSoundChannel.c's
 * MaybeSetAmbientSoundChannelVolume and game/GameBoot.c's
 * FlushTextRingSegment1/2 elsewhere in this project. Real caller not
 * yet found (likely referenced by address via a function-pointer table,
 * no direct `bl` site in the whole DOL). Graduated out of
 * game/sweep/sweep_800CEBF4.c once named.
 */
void HeapFreeThunk(void *ptr) {
    GameHeapFree(ptr);
}

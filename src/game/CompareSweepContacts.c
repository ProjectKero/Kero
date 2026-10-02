#include <dolphin/types.h>
#include "game/SweepContact.h"

/**
 * @note Address: 0x8003F12C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * qsort comparator for the contacts of a motion sweep (CollectSweepHits): orders
 * them by their first field.
 */
int CompareSweepContacts(const void *a, const void *b) {
    return ((const SweepContact *) a)->key - ((const SweepContact *) b)->key;
}

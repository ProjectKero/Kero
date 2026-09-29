#ifndef GAME_SWEEPCONTACT_H
#define GAME_SWEEPCONTACT_H

#include <dolphin/types.h>

/* One contact a motion sweep found; the list is kept sorted by `key`
 * (CompareSweepContacts). Only the sort key is confirmed. */
typedef struct SweepContact {
    s32 key;
    u8 unk04[0x10];
} SweepContact;

int CompareSweepContacts(const void *a, const void *b);

#endif

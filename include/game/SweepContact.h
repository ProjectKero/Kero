#ifndef GAME_SWEEPCONTACT_H
#define GAME_SWEEPCONTACT_H

#include <dolphin/types.h>

#include <dolphin/mtx.h>

struct Actor;

/* One contact a motion sweep found; the list is kept sorted by `key`
 * (CompareSweepContacts), which is also a 1-based index into the sweep's path. */
typedef struct SweepContact {
    s32 key;
    Vec position;       /* the point hit, in the world */
    struct Actor *node; /* the node that was hit */
} SweepContact;

int CompareSweepContacts(const void *a, const void *b);

#endif

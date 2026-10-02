#ifndef GAME_COLLECTNODESWEEPCONTACTS_H
#define GAME_COLLECTNODESWEEPCONTACTS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/SweepContact.h"
#include "game/SweepQuery.h"

/* Tests the sweep along the `count` points at `path` against `node` in the
 * query's frame and writes the contacts to `out`; returns how many. */
s32 CollectNodeSweepContacts(SweepQuery *query, Actor *node, Vec *path, u16 count, s16 apexStep, SweepContact *out);

#endif

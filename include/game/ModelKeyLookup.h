#ifndef GAME_MODELKEYLOOKUP_H
#define GAME_MODELKEYLOOKUP_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/ModelKeyTable.h"

AnimSkeleton *LookupModelKeyRecordSlow(ModelKeyTable *table, const char *key, void **outData);

struct ParsedBlobHeader *LookupModelKeyRecordFast(ModelKeyTable *table, const char *key, Vec *outVecA, Vec *outVecB);

#endif

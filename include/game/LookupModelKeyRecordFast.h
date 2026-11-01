#ifndef GAME_LOOKUPMODELKEYRECORDFAST_H
#define GAME_LOOKUPMODELKEYRECORDFAST_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/ModelKeyTable.h"
#include "game/InsertModelKeyRecordSlow.h"
#include "game/LookupModelKeyRecordSlow.h"
#include "game/ResetModelKeyTable.h"

struct ParsedBlobHeader *LookupModelKeyRecordFast(ModelKeyTable *table, const char *key, Vec *outVecA, Vec *outVecB);

#endif

#ifndef GAME_INSERTMODELKEYRECORDFAST_H
#define GAME_INSERTMODELKEYRECORDFAST_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/ModelKeyTable.h"
#include "game/InsertModelKeyRecordSlow.h"
#include "game/LookupModelKeyRecordFast.h"
#include "game/LookupModelKeyRecordSlow.h"
#include "game/ResetModelKeyTable.h"

struct ParsedBlobHeader *InsertModelKeyRecordFast(ModelKeyTable *table, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB);

#endif

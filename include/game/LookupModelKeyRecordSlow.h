#ifndef GAME_LOOKUPMODELKEYRECORDSLOW_H
#define GAME_LOOKUPMODELKEYRECORDSLOW_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/ModelKeyTable.h"
#include "game/InsertModelKeyRecordSlow.h"
#include "game/ResetModelKeyTable.h"

AnimSkeleton *LookupModelKeyRecordSlow(ModelKeyTable *table, const char *key, void **outData);

#endif

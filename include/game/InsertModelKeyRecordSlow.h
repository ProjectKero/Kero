#ifndef GAME_INSERTMODELKEYRECORDSLOW_H
#define GAME_INSERTMODELKEYRECORDSLOW_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/ModelKeyTable.h"

AnimSkeleton *InsertModelKeyRecordSlow(ModelKeyTable *table, const char *key, void *data, s32 dataSize, void **outData);

#endif

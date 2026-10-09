#ifndef GAME_INSERTRENDERSLOTKEYRECORDFAST_H
#define GAME_INSERTRENDERSLOTKEYRECORDFAST_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"

struct ParsedBlobHeader *InsertRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB);

#endif

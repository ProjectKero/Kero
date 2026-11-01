#ifndef GAME_LOOKUPRENDERSLOTKEYRECORDFAST_H
#define GAME_LOOKUPRENDERSLOTKEYRECORDFAST_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"

struct ParsedBlobHeader *LookupRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, RawWords3 *outVecA, void *outVecB);

#endif

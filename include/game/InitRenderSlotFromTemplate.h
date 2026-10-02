#ifndef _GAME_INITRENDERSLOTFROMTEMPLATE
#define _GAME_INITRENDERSLOTFROMTEMPLATE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ParseResourceBlobAndComputeBounds.h"

/* Makes `actor` a render slot (type 4) showing the model `link`. */
void InitRenderSlotFromTemplate(Actor *actor, ParsedBlobHeader *link);

#endif

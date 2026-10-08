#ifndef _GAME_INITACTORFROMTEMPLATE
#define _GAME_INITACTORFROMTEMPLATE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ParseResourceBlobAndComputeBounds.h"

/* Makes `actor` a render slot (type 4) showing the model `link`. */
void InitActorFromTemplate(Actor *actor, ParsedBlobHeader *link);

#endif

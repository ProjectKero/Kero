#ifndef GAME_DOLPHINRUNTIMESTATE_H
#define GAME_DOLPHINRUNTIMESTATE_H

#include "game/Actor.h"
#include "game/WidgetRecord.h"

/* The actor of each render slot, indexed by slot - 1 (LoadPoolNodeTree and the level loaders fill it in). */
extern Actor *g_actorTable[640];

/* The arguments OpShowFormattedEventMessage copies off the script stack for
 * its message's format codes (SetWidgetRecordFormattedText). */
extern WidgetFormatArg g_eventMessageArgs[16];

#endif

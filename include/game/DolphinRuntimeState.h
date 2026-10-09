#ifndef _GAME_DOLPHINRUNTIMESTATE
#define _GAME_DOLPHINRUNTIMESTATE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ConfigState.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"

/* The actor of each render slot, indexed by slot - 1 (LoadPoolNodeTree and the level loaders fill it in). */
extern Actor *g_actorTable[640];
extern Vec g_polygonScratch[64]; /* the vertices of the face a collision test is working on */
extern ConfigState g_configState;

/* The arguments OpShowFormattedEventMessage copies off the script stack for
 * its message's format codes (SetWidgetRecordFormattedText). */
extern WidgetFormatArg g_eventMessageArgs[16];

/* 1-indexed value table read by SetMysterySpacePrize. */
extern Actor *g_gimmickModelActors[18];

#endif

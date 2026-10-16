#ifndef GAME_DOLPHINRUNTIMESTATE_H
#define GAME_DOLPHINRUNTIMESTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/StickWiggle.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include <dolphin/os.h>
#include "game/CardFileRecordScan.h"
#include <dolphin/mtx.h>
#include "game/OctreeNode.h"
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/IndexedElementArray.h"

/* The actor of each render slot, indexed by slot - 1 (LoadPoolNodeTree and the level loaders fill it in). */
extern Actor *g_actorTable[640];

/* The arguments OpShowFormattedEventMessage copies off the script stack for
 * its message's format codes (SetWidgetRecordFormattedText). */
extern WidgetFormatArg g_eventMessageArgs[16];

#endif

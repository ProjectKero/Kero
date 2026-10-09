#ifndef GAME_GAMESTATES_H
#define GAME_GAMESTATES_H

#include <dolphin/types.h>
#include "game/LanguageMenu.h"
#include "game/FrontEnd.h"
#include "game/SetLanguageStringTables.h"
#include "game/CardFileRecordScan.h"
#include "game/GameBoot.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/game.h"

void RunBootSequence(void);
void MainLoop(void);

#endif

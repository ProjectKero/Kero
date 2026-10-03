/* The .data span 0x8016A868-0x8016B3E0, split out of sweep_data_8016A5F8.c
   when the Blizzard Monster's four jump tables (0x8016A7E8-0x8016A864) moved
   into BlizzardMonster.c. Same mechanical claim as that file: bytes verbatim
   from the retail DOL, pointers confirmed by relocation. */

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/PicwickMenuGrid.h"
#include "game/TickActorCode20.h"

#pragma force_active on

s16 kGadgetPointTable[2][4] = {
    { 150, 100, 70, 50 },
    { 200, 150, 100, 70 },
};

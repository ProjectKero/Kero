/* The part of the 0x8016A5F8-0x8016F3C0 .data span that follows
   game/DrawBillboardNumber.c's tables; see sweep_data_8016A5F8.c for how
   these objects were recovered. The results screen's tables that used to
   follow g_fontBindingDesc here belong to game/Results.c. */

#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"

#pragma force_active on

DrawItemListDesc g_fontBindingDesc = {
    {0xFFFFFFFF},
    {0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00},
    {0x00000000},
    {0x00, 0x00, 0x00, 0x00},
    0.0f,
    0xFFFFFFFF,
    0x0070,
    1,
    0,
    {4, 2, 3, 1, 4, 2, 3, 1, -1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

#include <dolphin/types.h>
#include "game/game.h"
#include "game/GameSystem.h"

extern u8 lbl_8029C870;

int ClearStartupFlag(int)
{
    lbl_8029C870 = 0;
    return 0;
}

extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

DvdStreamStatusCallback SetDvdStreamStatusCallback(DvdStreamStatusCallback newCallback)
{
    DvdStreamStatusCallback old = g_dvdStreamStatusCallback;
    g_dvdStreamStatusCallback = newCallback;
    return old;
}

void ClearPadSlotFlags(u32 mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            PadSlotTable[i].repeatEnabled = 0;
            PadSlotTable[i].repeatFlags = 0;
        }
    }
}

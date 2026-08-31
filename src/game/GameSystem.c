#include <dolphin/types.h>
#include "game/game.h"

extern u8 lbl_8029C870;

int ClearStartupFlag(int)
{
    lbl_8029C870 = 0;
    return 0;
}

extern GameTickFunc g_gameTickFunc;

GameTickFunc SetGameTickCallback(GameTickFunc newCallback)
{
    GameTickFunc old = g_gameTickFunc;
    g_gameTickFunc = newCallback;
    return old;
}

typedef struct PadSlot {
    u8 unk_00[0x24];
    u8 flag;
    u8 unk_25[5];
    u16 flag2;
    u8 unk_2C[8];
} PadSlot;

extern PadSlot PadSlotTable[4];

void ClearPadSlotFlags(u32 mask)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            PadSlotTable[i].flag = 0;
            PadSlotTable[i].flag2 = 0;
        }
    }
}

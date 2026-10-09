#ifndef GAME_DVDDRIVESTATUSTHREAD_H
#define GAME_DVDDRIVESTATUSTHREAD_H

#include <dolphin/types.h>
#include <dolphin/os.h>

typedef struct DvdDriveStatusThreadState {
    s32 command;
    u32 lastStatus;
    s32 busy;
    u8 pad0xC[4];
    OSThread osThread;
    u8 stack[0x4000];
} DvdDriveStatusThreadState;

#endif

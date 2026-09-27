#ifndef _GAME_ALLOCTASKMANAGER
#define _GAME_ALLOCTASKMANAGER

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"

/* The scene's task manager: 8 fixed texture slots (SetTaskManagerSlot)
 * and a pool of AllocTask bodies. */
typedef struct TaskManager {
    u8 unk00[0x20];
    TextureCacheEntry *textures[8]; /* 0x20 */
    s32 taskCount;                  /* 0x40 */
    void *tasks[];                  /* 0x44: taskCount entries, NULL when free */
} TaskManager;

extern TaskManager *g_taskManager;

TaskManager *AllocTaskManager(s32 count);

#endif

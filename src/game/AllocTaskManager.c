#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocTaskManager.h"

TaskManager *g_taskManager;

/**
 * @note Address: 0x801364B8
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Allocates a zeroed task manager with room for `count` tasks, clears its
 * texture slots and installs it as g_taskManager (NULL on allocation
 * failure). Called once from InitScene.
 */
TaskManager *AllocTaskManager(s32 count) {
    s32 size = count * sizeof(void *) + sizeof(TaskManager);
    TaskManager *mgr = GameHeapAlloc(size);

    if (mgr != NULL) {
        memset(mgr, 0, size);
        mgr->taskCount = count;
        mgr->textures[0] = NULL;
        mgr->textures[1] = NULL;
        mgr->textures[2] = NULL;
        mgr->textures[3] = NULL;
        mgr->textures[4] = NULL;
        mgr->textures[5] = NULL;
        mgr->textures[6] = NULL;
        mgr->textures[7] = NULL;
    }
    g_taskManager = mgr;
    return mgr;
}

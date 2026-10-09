#include <dolphin/types.h>
#include "doom/z_zone.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/SetTaskManagerSlot.h"
#include "game/AllocTaskManager.h"
#include "game/ParticleTasks.h"

/**
 * @note Address: 0x80136160
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Stores `texture` in the task manager's texture slot `slot`. A no-op if
 * the manager hasn't been allocated yet. Every game state's init passes
 * slot 0 and resource slot 1.
 */
void SetTaskManagerSlot(s32 slot, TextureCacheEntry *texture) {
    TaskManager *manager = g_taskManager;

    if (manager != NULL) {
        manager->textures[slot] = texture;
    }
}

/**
 * @note Address: 0x8013617C
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * Returns the texture-cache handle of the task manager's texture slot
 * `slot`, loading the texture (unbound) first if needed. Returns -1 if the
 * manager isn't allocated yet or the slot is empty. Retail re-reads the
 * slot after the load instead of reusing `texture`.
 */
s32 GetTaskManagerSlotId(s32 slot) {
    TaskManager *manager = g_taskManager;
    TextureCacheEntry *texture;
    s32 result;

    if (manager != NULL && (texture = manager->textures[slot]) != NULL) {
        if (texture->handle == -1) {
            LoadTextureCacheEntry(texture, 0, 0);
        }
        result = manager->textures[slot]->handle;
    } else {
        result = -1;
    }
    return result;
}

/**
 * @note Address: 0x801361E8
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * The release counterpart to AllocTask: finds `task` in the task
 * manager's pool, frees it and clears its entry, returning TRUE. Returns
 * FALSE if the manager isn't allocated yet or `task` isn't in the pool.
 */
BOOL FreeTaskFromPool(void *task) {
    TaskManager *manager = g_taskManager;
    s32 count;
    s32 i;

    if (manager != NULL) {
        count = manager->taskCount;
        for (i = 0; i < count; i++) {
            if (task == manager->tasks[i]) {
                Z_Free(task);
                manager->tasks[i] = NULL;
                return TRUE;
            }
        }
    }
    return FALSE;
}

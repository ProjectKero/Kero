#include <dolphin/types.h>
#include "game/ResolveTaskManagerTexture.h"
#include "game/TextureCacheEntry.h"
#include "game/AllocTaskManager.h"

/**
 * @note Address: 0x8013689C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Writes the texture-cache handle of the task manager's texture slot
 * `slot` into `ctx`+4, loading the texture (unbound) first if needed; -1
 * if the manager isn't allocated or the slot is empty. Called by
 * SetActorTexturedBlendState and SetMessageBlendState before binding.
 */
void ResolveTaskManagerTexture(void *ctx, s32 slot) {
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

    *(s32 *) ((u8 *) ctx + 4) = result;
}

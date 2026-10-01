#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/Mtx44Identity.h"
#include "game/ResetResourceSlotToUnloaded.h"
#include "game/AllocTask.h"
#include "game/AllocTaskManager.h"
#include "game/ParticleTask.h"

extern const f32 kParticleFreeAge;

/**
 * @note Address: 0x80136270
 * @note Size: 0x198
 * @note Match: 97.70% (fuzzy)
 *
 * Allocates a task with room for `count` elements of `stride` bytes after
 * its 0x110-byte header and registers it in the first free entry of
 * g_taskManager's pool. Returns NULL if there is no manager or no free
 * entry (without allocating), or if the allocation fails (leaving the entry
 * free).
 *
 * The zeroed task gets `tick` at +0x10, `userData` at +0x14 and -1 at +0x4;
 * `initVec`, if given, is copied to both +0x88 and +0x7C. `count` and
 * `stride` are stored at +0xE/+0x1A, 0x70-byte elements have their first
 * float set to kParticleFreeAge, and +0xA0 is set to the identity matrix.
 *
 * NonMatching: count, the allocation size and the task pointer get a
 * rotation of r27-r29.
 */
void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, u32 stride) {
    TaskManager *manager = g_taskManager;
    s32 maxSlots;
    s32 index;

    if (manager != NULL) {
        maxSlots = manager->taskCount;

        for (index = 0; index < maxSlots; index++) {
            if (manager->tasks[index] == NULL) {
                void *body = Z_Malloc(count * stride + 0x110);

                if (body != NULL) {
                    memset(body, 0, count * stride + 0x110);
                    *(s32 (**)(void *, f32)) ((u8 *) body + 0x10) = tick;
                    *(s32 *) ((u8 *) body + 0x14) = userData;
                    *(s32 *) ((u8 *) body + 0x4) = -1;

                    if (initVec != NULL) {
                        *(Vec *) ((u8 *) body + 0x88) = *(Vec *) initVec;
                        *(Vec *) ((u8 *) body + 0x7C) = *(Vec *) ((u8 *) body + 0x88);
                    }

                    *(u16 *) ((u8 *) body + 0xE) = (u16) count;
                    *(u16 *) ((u8 *) body + 0x1A) = (u16) stride;

                    if (stride == 0x70) {
                        s32 i;
                        for (i = 0; i < count; i++) {
                            *(f32 *) ((u8 *) body + 0x110 + i * 0x70) = kParticleFreeAge;
                        }
                    }

                    Mtx44Identity((f32 (*)[4]) ((u8 *) body + 0xA0));
                }
                manager->tasks[index] = body;

                return manager->tasks[index];
            }
        }
    }

    return NULL;
}

/**
 * @note Address: 0x80136408
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Empties g_taskManager for the next scene: frees every pooled task and
 * unloads and clears every texture slot. Called from ResetScene.
 */
void ResetTaskManager(void) {
    TaskManager *manager;

    if ((manager = g_taskManager) != NULL) {
        s32 i;

        for (i = 0; i < manager->taskCount; i++) {
            if (manager->tasks[i] != NULL) {
                Z_Free(manager->tasks[i]);
                manager->tasks[i] = NULL;
            }
        }

        for (i = 0; i < 8; i++) {
            if (manager->textures[i] != NULL) {
                ResetResourceSlotToUnloaded(manager->textures[i]);
                manager->textures[i] = NULL;
            }
        }
    }
}

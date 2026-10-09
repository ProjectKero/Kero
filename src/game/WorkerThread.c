#include <dolphin/types.h>
#include <dolphin/os.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/LoadLevelThread.h"
#include "game/WorkerThread.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"

/**
 * @note Address: 0x800A0B44
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Waits for the level's loader thread to finish, then frees its block and
 * clears LevelData.workerThread. Does nothing if there is none.
 */
void DestroyWorkerThread(LevelData *level) {
    BOOL notTerminated;
    WorkerThreadBlock *block;

    if (level->workerThread != NULL) {
        do {
            block = level->workerThread;
            if (block != NULL) {
                notTerminated = OSIsThreadTerminated(&block->thread) == 0;
            } else {
                notTerminated = 0;
            }
        } while (notTerminated != 0);
        Z_Free(level->workerThread);
        level->workerThread = NULL;
    }
}

/**
 * @note Address: 0x800A0BB4
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Whether the loader thread in `block` is still running (FALSE for no
 * block). UpdateChampionCourseIntro and UpdateChampionLoadingScreen poll it before finishing the level load.
 */
BOOL IsWorkerThreadRunning(WorkerThreadBlock *block) {
    if (block != NULL) {
        return OSIsThreadTerminated(&block->thread) == 0;
    }
    return FALSE;
}

/**
 * @note Address: 0x800A0BF0
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Starts the level's loader thread, if it has one; InitLevelState calls it
 * right after CreateWorkerThread. Returns whether there was one.
 */
s32 ResumeWorkerThread(LevelData *level) {
    WorkerThreadBlock *block;

    block = level->workerThread;
    if (block != NULL) {
        OSResumeThread(&block->thread);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800A0C2C
 * @note Size: 0x144
 * @note Match: 100% (fuzzy)
 *
 * Allocates a single WorkerThreadBlock (see game/WorkerThread.h) used as both
 * the new OSThread's 0x4000-byte stack (growing down from &block->thread) and
 * the OSThread struct itself; zeroes the whole block, then creates a thread
 * running LoadLevelThread(level) at priority 0x11, suspended. Frees it and
 * returns NULL if OSCreateThread fails. InitLevelState keeps the block in
 * LevelData.workerThread.
 */
WorkerThreadBlock *CreateWorkerThread(LevelData *level) {
    WorkerThreadBlock *block;

    block = (WorkerThreadBlock *) Z_Malloc(sizeof(WorkerThreadBlock));
    if (block != NULL) {
        memset(block, 0, sizeof(WorkerThreadBlock));
        if (OSCreateThread(&block->thread, LoadLevelThread, level, &block->thread, sizeof(block->stack), 0x11, 1) != 0) {
            return block;
        }
        Z_Free(block);
        block = NULL;
    }
    return block;
}

#ifndef GAME_LOADLEVELTHREAD_H
#define GAME_LOADLEVELTHREAD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include "game/GameState.h"

/* The combined block CreateWorkerThread allocates: a 0x4000-byte
 * stack followed by an inline OSThread (0x318 bytes). The thread's
 * stackBase/stackSize
 * (`OSCreateThread(&block->thread, ..., &block->thread, 0x4000, ...)`)
 * make the stack exactly `block->stack`, growing down from
 * `&block->thread`. The block is 0x4340 bytes: 0x28 bytes of trailing
 * margin follow the thread. */
typedef struct WorkerThreadBlock {
    u8 stack[0x4000];
    OSThread thread;
    u8 pad[0x28];
} WorkerThreadBlock;

/* The level loader thread (LoadLevelThread, kept in LevelData.workerThread):
 * create it, resume it, poll whether it's still running, and tear it down. */
struct LevelData;
WorkerThreadBlock *CreateWorkerThread(struct LevelData *level);
s32 ResumeWorkerThread(struct LevelData *level);
BOOL IsWorkerThreadRunning(WorkerThreadBlock *block);
void DestroyWorkerThread(struct LevelData *level);

/* Loads one DVD asset-table entry, LZ-decompresses it if compressed, and
 * returns the decompressed buffer. See game/LoadDvdAssetEntry.c.
 * `path` is the ADDRESS of a `char*` format-string slot inside one
 * of the game's DVD asset-descriptor tables (e.g. g_stateAssetTable /
 * g_titleCatPath) - forwarded verbatim to OpenAndReadDvdAudioStream, never dereferenced
 * by this function itself. `sizeOut` is both an input (OpenAndReadDvdAudioStream writes
 * the raw loaded byte count there before this function reads it back to
 * compute the compressed payload length) and an output (the final
 * decompressed size, written back on success). Returns NULL if the DVD
 * load failed, if the loaded blob isn't "LZ"-magic-tagged, or if the
 * allocation/decompression failed.
 */
void *LoadDvdAssetEntry(char **path, s32 *sizeOut);

/* Decompresses an "LZ"-tagged buffer into a new heap buffer; NULL if it
 * isn't compressed or decompression fails. */
void *DecompressLzBuffer(void *src, s32 srcSize, s32 *sizeOut);

void *LoadLevelThread(void *arg);

extern char kLoadLevelThreadRodata[];

#endif

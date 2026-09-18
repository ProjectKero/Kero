#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/os.h>
#include <string.h>

/* Real card-info array (size 0x110 per CARDControl, see include/dolphin/card.h)
 * - see dolphin/card/CARDBios.c's own comment for the other real-SDK users of
 * this same still-unclaimed .bss global; kept as a local byte-array extern
 * here rather than __CARDBlock[2] to avoid a cross-file data-claim rename
 * outside this claim's own scope. */
extern CARDControl __CARDBlock[2];

static void WriteCallback(s32 chan, s32 result);
static void EraseCallback(s32 chan, s32 result);

/**
 * @note Address: 0x800E5410
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDGetDirBlock` (Dolphin CARD library) - was
 * already auto-integrated generically as game/sweep/sweep_800E5410.c's
 * own __CARDGetDirBlock (size-only match, reads CARDControl's real +0x84
 * `currentDir` field, by far the widest-used of this whole cluster - see
 * that file's own comment for the 14-caller writeup); real identity
 * confirmed by this whole cluster's own file-order/size match against
 * ac-decomp's identically-laid-out src/static/dolphin/card/CARDDir.c.
 * Ported directly, replacing the sweep-integrated generic array-index
 * version.
 */
CARDDirectoryBlock *__CARDGetDirBlock(CARDControl *card) {
    return card->currentDir;
}

/**
 * @note Address: 0x800E5418
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `WriteCallback` (Dolphin CARD library, file-static)
 * - __CARDWrite's own callback for EraseCallback below, flipping between
 * the directory block's primary/backup copy. Ported directly from
 * ac-decomp's src/static/dolphin/card/CARDDir.c, adapted to this
 * project's own real __CARDBlock CARDControl array.
 */
static void WriteCallback(s32 chan, s32 result) {
    CARDControl *card = &__CARDBlock[chan];
    CARDCallback callback;

    if (result >= 0) {
        CARDDirectoryBlock *dir0 = &card->workArea->dirBlock;
        CARDDirectoryBlock *dir1 = &card->workArea->dirBlockBackup;

        if (card->currentDir == dir0) {
            card->currentDir = dir1;
            memcpy(dir1, dir0, 0x2000);
        } else {
            card->currentDir = dir0;
            memcpy(dir0, dir1, 0x2000);
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = NULL;
        callback(chan, result);
    }
}

/**
 * @note Address: 0x800E54E8
 * @note Size: 0xC8
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `EraseCallback` (Dolphin CARD library, file-static)
 * - __CARDUpdateDir's own callback below, writing the just-erased
 * directory block back out via __CARDWrite/WriteCallback above. Ported
 * directly from ac-decomp's src/static/dolphin/card/CARDDir.c.
 *
 * TRUE 100% - same "phantom 5th local" stack-frame technique as this
 * file's own __CARDUpdateDir and CARDUnlock.c's DummyLen (retail
 * reserves 8 more stack-frame bytes than the 4 named locals alone
 * account for).
 */
static void EraseCallback(s32 chan, s32 result) {
    CARDControl *card = &__CARDBlock[chan];
    CARDCallback callback;
    CARDDirectoryBlock *dir;
    u32 addr;
    u32 pad;

    if (result >= 0) {
        dir = __CARDGetDirBlock(card);
        addr = ((u32) dir - (u32) card->workArea) / 0x2000 * card->sectorSize;
        result = __CARDWrite(chan, addr, 0x2000, dir, WriteCallback);
        if (result >= 0) {
            return;
        }
    }

    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = NULL;
        callback(chan, result);
    }
}

/**
 * @note Address: 0x800E55B0
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDUpdateDir` (Dolphin CARD library). Ported
 * directly from ac-decomp's src/static/dolphin/card/CARDDir.c, adapted
 * to this project's own real CARDDirectoryBlock/CARDDirCheck struct
 * fields (`&dir->check` in place of the real SDK's own raw
 * `__CARDGetDirCheck(dir)` end-of-array macro - both reach the same
 * CARDDirCheck footer, since CARDDirectoryBlock models it as a real
 * struct field rather than a fabricated array/cast).
 *
 * TRUE 100% - retail reserves 8 more stack-frame bytes than the 4 named
 * locals alone account for (0x28 vs 0x20). Same class of residual as
 * dolphin/card/CARDUnlock.c's own DummyLen (see that function's own
 * comment): reproduced exactly by adding a genuinely unused 5th `u32
 * pad` local, likely a real dead-code-eliminated local in retail's own
 * source.
 */
s32 __CARDUpdateDir(s32 chan, CARDCallback callback) {
    CARDControl *card;
    CARDDirCheck *check;
    u32 addr;
    CARDDirectoryBlock *dir;
    u32 pad;

    card = &__CARDBlock[chan];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    dir = __CARDGetDirBlock(card);
    check = &dir->check;
    ++check->checkCode;
    __CARDCheckSum(dir, 0x2000 - sizeof(u32), &check->checkSum, &check->checkSumInv);
    DCStoreRange(dir, 0x2000);

    card->eraseCallback = callback;
    addr = ((u32) dir - (u32) card->workArea) / 0x2000 * card->sectorSize;
    return __CARDEraseSector(chan, addr, EraseCallback);
}

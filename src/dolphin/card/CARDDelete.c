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

static void DeleteCallback(s32 chan, s32 result);

/**
 * @note Address: 0x800E89B4
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `DeleteCallback` (Dolphin CARD library, file-static)
 * - CARDFastDeleteAsync's own callback below, freeing the deleted file's
 * block chain once its directory entry has been cleared. Ported directly
 * from ac-decomp's src/static/dolphin/card/CARDDelete.c (pikmin2 doesn't
 * link CARDFastDelete/CARDFastDeleteAsync at all, so ac-decomp is the
 * only usable reference for this whole file).
 */
static void DeleteCallback(s32 chan, s32 result) {
    CARDControl *card;
    CARDCallback callback;

    card = &__CARDBlock[chan];
    callback = card->apiCallback;
    card->apiCallback = NULL;

    if (result < 0) {
        goto error;
    }

    result = __CARDFreeBlock(chan, card->startBlock, callback);
    if (result < 0) {
        goto error;
    }
    return;

error:
    __CARDPutControlBlock(card, result);
    if (callback) {
        callback(chan, result);
    }
}

/**
 * @note Address: 0x800E8A58
 * @note Size: 0x12C
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDFastDeleteAsync` (Dolphin CARD library). Ported
 * directly from ac-decomp's src/static/dolphin/card/CARDDelete.c.
 */
s32 CARDFastDeleteAsync(s32 chan, s32 fileNo, CARDCallback callback) {
    CARDControl *card;
    CARDDirectoryBlock *dir;
    CARDDir *ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir->entries[fileNo];
    result = __CARDIsWritable(card, ent);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    if (__CARDIsOpened(card, fileNo)) {
        return __CARDPutControlBlock(card, CARD_RESULT_BUSY);
    }
    card->startBlock = ent->startBlock;
    memset(ent, 0xff, sizeof(CARDDir));

    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    result = __CARDUpdateDir(chan, DeleteCallback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

/**
 * @note Address: 0x800E8B84
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDFastDelete` (Dolphin CARD library). Ported
 * directly from ac-decomp's src/static/dolphin/card/CARDDelete.c.
 */
s32 CARDFastDelete(s32 chan, s32 fileNo) {
    s32 result = CARDFastDeleteAsync(chan, fileNo, __CARDSyncCallback);

    if (result < 0) {
        return result;
    }
    return __CARDSync(chan);
}

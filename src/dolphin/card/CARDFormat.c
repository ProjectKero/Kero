#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include <string.h>

/* Real card-info array (size 0x110 per CARDControl, see include/dolphin/card.h)
 * - see dolphin/card/CARDBios.c's own comment for the other real-SDK users of
 * this same still-unclaimed .bss global; kept as a local byte-array extern
 * here rather than __CARDBlock[2] to avoid a cross-file data-claim rename
 * outside this claim's own scope. */
extern CARDControl __CARDBlock[2];

static void FormatCallback(s32 channel, s32 result);

/**
 * @note Address: 0x800E709C
 * @note Size: 0x144
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `FormatCallback` (Dolphin CARD library, file-static)
 * - __CARDFormatRegionAsync's own callback, chained through erasing then
 * writing every system block. Ported directly from pikmin2's
 * identically-built src/Dolphin/card/CARDFormat.c.
 */
static void FormatCallback(s32 channel, s32 result) {
    CARDControl *card;
    CARDCallback callback;

    card = &__CARDBlock[channel];
    if (result < 0) {
        goto error;
    }

    ++card->formatStep;
    if (card->formatStep < CARD_NUM_SYSTEM_BLOCK) {
        result = __CARDEraseSector(channel, (u32) card->sectorSize * card->formatStep, FormatCallback);
        if (0 <= result) {
            return;
        }
    } else if (card->formatStep < 2 * CARD_NUM_SYSTEM_BLOCK) {
        int step = card->formatStep - CARD_NUM_SYSTEM_BLOCK;
        result = __CARDWrite(channel, (u32) card->sectorSize * step, CARD_SYSTEM_BLOCK_SIZE,
                              (u8 *) card->workArea + (CARD_SYSTEM_BLOCK_SIZE * step), FormatCallback);
        if (result >= 0) {
            return;
        }
    } else {
        card->currentDir = &card->workArea->dirBlock;
        memcpy(card->currentDir, &card->workArea->dirBlockBackup, CARD_SYSTEM_BLOCK_SIZE);

        card->currentFat = &card->workArea->blockAllocMap;
        memcpy(card->currentFat, &card->workArea->blockAllocMapBackup, CARD_SYSTEM_BLOCK_SIZE);
    }

error:
    callback = card->apiCallback;
    card->apiCallback = NULL;
    __CARDPutControlBlock(card, result);
    callback(channel, result);
}

/**
 * @note Address: 0x800E71E0
 * @note Size: 0x658
 * @note Match: 95.57%
 *
 * Real SDK function `__CARDFormatRegionAsync` (Dolphin CARD library).
 * Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDFormat.c.
 *
 * NonMatching: every `rand = (rand * 1103515245 + 12345) >> 16;` shift
 * site (18 occurrences, the loop is fully unrolled) calls the unsigned
 * 64-bit shift helper `__shr2i` where retail calls the signed
 * `__ashr2i` - same systemic residual as this cluster's own
 * dolphin/card/CARDCheck.c VerifyID (identical source idiom, `rand` is
 * genuinely OSTime/s64 on both sides, byte-identical to pikmin2's own
 * source) and dolphin/pad/Pad.c's PADInit (3 more sites) - confirmed
 * unfixable from C source under this exact compiler: every MWCC version
 * 1.0-1.2.5n emits `__shr2i` here with zero exceptions, every version
 * 1.3+ stops calling either helper (inlines the compile-time-constant
 * shift directly instead). See VerifyID's own comment for the full list
 * of source-shape variants tried (all failed to change the outcome).
 * Every other instruction in this 0x658-byte function is byte-exact.
 */
s32 __CARDFormatRegionAsync(s32 channel, u16 encode, CARDCallback callback) {
    CARDControl *card;
    CARDID *id;
    CARDDirectoryBlock *dir;
    CARDFatBlock *fat;
    s16 i;
    s32 result;
    OSSram *sram;
    OSSramEx *sramEx;
    u16 viDTVStatus;
    OSTime time;
    OSTime rand;

    result = __CARDGetControlBlock(channel, &card);
    if (result < 0) {
        return result;
    }

    id = &card->workArea->header.id;
    memset(id, 0xff, CARD_SYSTEM_BLOCK_SIZE);
    viDTVStatus = __VIRegs[55];

    id->encode = encode;

    sram = __OSLockSram();
    *(u32 *) &id->serial[20] = sram->counterBias;
    *(u32 *) &id->serial[24] = sram->language;
    __OSUnlockSram(FALSE);

    rand = time = OSGetTime();

    sramEx = __OSLockSramEx();
    for (i = 0; i < 12; i++) {
        rand = (rand * 1103515245 + 12345) >> 16;
        id->serial[i] = (u8) (sramEx->flashID[channel][i] + rand);
        rand = ((rand * 1103515245 + 12345) >> 16) & 0x7FFF;
    }
    __OSUnlockSramEx(FALSE);

    *(u32 *) &id->serial[28] = viDTVStatus;
    *(OSTime *) &id->serial[12] = time;

    id->deviceID = 0;
    id->size = card->size;
    __CARDCheckSum(id, sizeof(CARDID) - sizeof(u32), &id->checkSum, &id->checkSumInv);

    for (i = 0; i < 2; i++) {
        CARDDirCheck *check;

        dir = CARDGetDirectoryBlock(card, i);
        memset(dir, 0xff, CARD_SYSTEM_BLOCK_SIZE);
        check = &dir->check;
        check->checkCode = i;
        __CARDCheckSum(dir, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &check->checkSum, &check->checkSumInv);
    }
    for (i = 0; i < 2; i++) {
        fat = CARDGetFatBlock(card, i);
        memset(fat, 0x00, CARD_SYSTEM_BLOCK_SIZE);
        fat->checkCode = (u16) i;
        fat->freeBlocks = (u16) (card->cBlock - CARD_NUM_SYSTEM_BLOCK);
        fat->lastAllocBlock = CARD_NUM_SYSTEM_BLOCK - 1;
        __CARDCheckSum(&fat->checkCode, CARD_SYSTEM_BLOCK_SIZE - sizeof(u32), &fat->checkSum, &fat->checkSumInv);
    }

    card->apiCallback = callback ? callback : __CARDDefaultApiCallback;
    DCStoreRange(card->workArea, CARD_WORKAREA_SIZE);

    card->formatStep = 0;
    result = __CARDEraseSector(channel, (u32) card->sectorSize * card->formatStep, FormatCallback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

/**
 * @note Address: 0x800E7838
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDFormat` (Dolphin CARD library) - the flat,
 * single-function version (no separate CARDFormatAsync layer - that
 * doesn't appear as its own real address in this project's gap, matching
 * pikmin2's own equally-flat src/Dolphin/card/CARDFormat.c). Ported
 * directly from pikmin2's identically-built source.
 */
s32 CARDFormat(s32 channel) {
    s32 result = __CARDFormatRegionAsync(channel, __CARDGetFontEncode(), __CARDSyncCallback);
    if (result < 0) {
        return result;
    }
    return __CARDSync(channel);
}

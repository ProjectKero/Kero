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
 * @note Address: 0x800E500C
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDGetFatBlock` (Dolphin CARD library) - was
 * already auto-integrated generically as game/sweep/sweep_800E500C.c's
 * own __CARDGetFatBlock (size-only match, reads CARDControl's real +0x88
 * `currentFat` field); real identity confirmed by this whole cluster's
 * own file-order/size match against ac-decomp's identically-laid-out
 * src/static/dolphin/card/CARDBlock.c (which - unlike pikmin2's own
 * trimmed CARDBlock.c - keeps __CARDFreeBlock below, matching this
 * project's own real function boundaries exactly). Ported directly,
 * replacing the sweep-integrated generic array-index version.
 */
CARDFatBlock *__CARDGetFatBlock(CARDControl *card) {
    return card->currentFat;
}

/**
 * @note Address: 0x800E5014
 * @note Size: 0xD4
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `WriteCallback` (Dolphin CARD library, file-static)
 * - __CARDWrite's own callback for EraseCallback below, flipping between
 * the FAT block's primary/backup copy. Ported directly from ac-decomp's
 * src/static/dolphin/card/CARDBlock.c, adapted to this project's own
 * project's own real __CARDBlock array and real CARDFatBlock
 * struct fields.
 */
static void WriteCallback(s32 chan, s32 result) {
    CARDControl *card;
    CARDCallback callback;
    CARDFatBlock *fat0;
    CARDFatBlock *fat1;

    card = &__CARDBlock[chan];

    if (result >= 0) {
        fat0 = &card->workArea->blockAllocMap;
        fat1 = &card->workArea->blockAllocMapBackup;

        if (card->currentFat == fat0) {
            card->currentFat = fat1;
            memcpy(fat1, fat0, 0x2000);
        } else {
            card->currentFat = fat0;
            memcpy(fat0, fat1, 0x2000);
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
 * @note Address: 0x800E50E8
 * @note Size: 0xC8
 * @note Match: 99.40% (fuzzy)
 *
 * Real SDK function `EraseCallback` (Dolphin CARD library, file-static)
 * - __CARDUpdateFatBlock's own callback below, writing the just-erased
 * FAT block back out via __CARDWrite/WriteCallback above. Ported
 * directly from ac-decomp's src/static/dolphin/card/CARDBlock.c.
 *
 * NonMatching, 99.82% fuzzy (4/50 instructions). ac-decomp's source ports
 * the addr computation as one expression (`(fat - workArea) /
 * CARD_SYSTEM_BLOCK_SIZE * sectorSize`), which compiled with an 8-byte-
 * short stack frame here (every saved-register/outgoing-arg offset off by
 * 0x8, 9/50 raw word diffs). Splitting out a real `blockIndex` local for
 * the intermediate division result closed the frame-size gap outright
 * (9 -> 4 diffs) - real evidence retail's own source used a named
 * intermediate here, not just a byte-match trick. Remaining 4-word
 * residual is a pure register-role swap (retail keeps the division result
 * in r0/sectorSize in r3 for the final `mullw`; this compile picks the
 * opposite) in the 2 loads + subf + srwi feeding that multiply - tried
 * computation-order swap (sectorSize read before blockIndex), a named
 * `workArea` temp, and `s32` vs `u32` typing on `blockIndex`; all no-ops.
 * Not chased further; the final `mullw r4,r3,r0` itself already matches
 * byte-for-byte either way since multiplication is commutative at the
 * instruction level.
 */
static void EraseCallback(s32 chan, s32 result) {
    CARDControl *card = &__CARDBlock[chan];
    CARDCallback callback;
    CARDFatBlock *fat;
    u32 blockIndex;
    u32 addr;

    if (result < 0) {
        goto error;
    }

    fat = __CARDGetFatBlock(card);
    blockIndex = ((u32) fat - (u32) card->workArea) / CARD_SYSTEM_BLOCK_SIZE;
    addr = blockIndex * card->sectorSize;
    result = __CARDWrite(chan, addr, CARD_SYSTEM_BLOCK_SIZE, fat, WriteCallback);
    if (result < 0) {
        goto error;
    }

    return;

error:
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
 * @note Address: 0x800E51B0
 * @note Size: 0x118
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDAllocBlock` (Dolphin CARD library). Ported
 * directly from ac-decomp's src/static/dolphin/card/CARDBlock.c.
 */
s32 __CARDAllocBlock(s32 chan, u32 cBlock, CARDCallback callback) {
    CARDControl *card;
    CARDFatBlock *fat;
    u16 iBlock;
    u16 startBlock;
    u16 prevBlock;
    u16 count;

    card = &__CARDBlock[chan];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    fat = __CARDGetFatBlock(card);
    if (fat->freeBlocks < cBlock) {
        return CARD_RESULT_INSSPACE;
    }

    fat->freeBlocks -= cBlock;
    startBlock = 0xFFFF;
    iBlock = fat->lastAllocBlock;
    count = 0;
    while (0 < cBlock) {
        if (card->cBlock - 5 < ++count) {
            return CARD_RESULT_BROKEN;
        }

        iBlock++;
        if (!CARDIsValidBlockNo(card, iBlock)) {
            iBlock = 5;
        }

        if (((u16 *) fat)[iBlock] == 0x0000u) {
            if (startBlock == 0xFFFF) {
                startBlock = iBlock;
            } else {
                ((u16 *) fat)[prevBlock] = iBlock;
            }
            prevBlock = iBlock;
            ((u16 *) fat)[iBlock] = 0xFFFF;
            --cBlock;
        }
    }
    fat->lastAllocBlock = iBlock;
    card->startBlock = startBlock;

    return __CARDUpdateFatBlock(chan, fat, callback);
}

/**
 * @note Address: 0x800E52C8
 * @note Size: 0x9C
 * @note Match: 98.85% (fuzzy)
 *
 * Real SDK function `__CARDFreeBlock` (Dolphin CARD library) - frees the
 * block chain starting at `nBlock` back into `fat`'s free list. Not
 * present in pikmin2's own trimmed src/Dolphin/card/CARDBlock.c (dead-
 * stripped there as unused), but confirmed present in this project by
 * its own real disasm (build/GKREB2/asm/auto_01_800E5014_text.s: a
 * `while (nBlock != 0xFFFF)` chain-walk tail-calling __CARDUpdateFatBlock,
 * matching ac-decomp's src/static/dolphin/card/CARDBlock.c exactly, real
 * address/size cross-checked the same way). Ported directly from
 * ac-decomp's source, adapted to this project's own CARDFatBlock struct
 * fields.
 *
 * NonMatching: 8/39 instructions (39/39 semantically identical, confirmed
 * via objdiff-cli side-by-side) - a pure `card`/`fat` register-tiebreak,
 * retail picks r9=card/r8=fat where every source shape tried here picks
 * r8=card/r9=fat instead. Tried: swapping local declaration order,
 * reading `card->currentFat` directly vs through __CARDGetFatBlock(),
 * hoisting the fat load unconditionally above the `attached` check
 * (fixes the register choice but then misplaces the load itself outside
 * its real conditional block - trades this residual for a worse one),
 * and a raw `u16*` fat pointer instead of CARDFatBlock* - none changed
 * the outcome. Same class as this project's own
 * kero_register_tiebreak_playbook memory; not yet closed.
 */
s32 __CARDFreeBlock(s32 chan, u16 nBlock, CARDCallback callback) {
    CARDControl *card;
    CARDFatBlock *fat;
    u16 nextBlock;

    card = &__CARDBlock[chan];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }
    fat = __CARDGetFatBlock(card);

    while (nBlock != 0xFFFF) {
        if (!CARDIsValidBlockNo(card, nBlock)) {
            return CARD_RESULT_BROKEN;
        }

        nextBlock = ((u16 *) fat)[nBlock];
        ((u16 *) fat)[nBlock] = 0;
        nBlock = nextBlock;
        ++fat->freeBlocks;
    }

    return __CARDUpdateFatBlock(chan, fat, callback);
}

/**
 * @note Address: 0x800E5364
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDUpdateFatBlock` (Dolphin CARD library).
 * Ported directly from ac-decomp's src/static/dolphin/card/CARDBlock.c,
 * adapted to this project's own real CARDFatBlock struct fields.
 */
s32 __CARDUpdateFatBlock(s32 chan, CARDFatBlock *fat, CARDCallback callback) {
    CARDControl *card;
    u32 addr;

    card = &__CARDBlock[chan];
    ++fat->checkCode;
    __CARDCheckSum(&fat->checkCode, 0x1FFC, &fat->checkSum, &fat->checkSumInv);
    DCStoreRange(fat, 0x2000);
    card->eraseCallback = callback;
    addr = (((u32) fat - (u32) card->workArea) / CARD_SYSTEM_BLOCK_SIZE) * card->sectorSize;
    return __CARDEraseSector(chan, addr, EraseCallback);
}

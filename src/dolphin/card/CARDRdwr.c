#include <dolphin/types.h>
#include <dolphin/card.h>

/* Real card-info array (size 0x110 per CARDControl, see include/dolphin/card.h)
 * - see dolphin/card/CARDBios.c's own comment for the other real-SDK users of
 * this same still-unclaimed .bss global; kept as a local byte-array extern
 * here rather than __CARDBlock[2] to avoid a cross-file data-claim rename
 * outside this claim's own scope. */
extern CARDControl __CARDBlock[2];

static void BlockReadCallback(s32 channel, s32 result);
static void BlockWriteCallback(s32 channel, s32 result);

/**
 * @note Address: 0x800E4D74
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `BlockReadCallback` (Dolphin CARD library, file-static
 * in the real source) - __CARDReadSegment's own callback, chained until
 * the full multi-segment transfer __CARDRead below kicks off completes.
 * Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDRdwr.c.
 */
static void BlockReadCallback(s32 channel, s32 result) {
    CARDControl *card;
    CARDCallback callback;

    card = &__CARDBlock[channel];
    if (result < 0) {
        goto error;
    }

    card->xferred += CARD_SEG_SIZE;

    card->addr += CARD_SEG_SIZE;
    (u8 *) card->buffer += CARD_SEG_SIZE;
    if (--card->repeat <= 0) {
        goto error;
    }

    result = __CARDReadSegment(channel, BlockReadCallback);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == NULL) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = NULL;
        callback(channel, result);
    }
}

/**
 * @note Address: 0x800E4E50
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDRead` (Dolphin CARD library). Ported directly
 * from pikmin2's identically-built src/Dolphin/card/CARDRdwr.c.
 */
s32 __CARDRead(s32 channel, u32 addr, s32 length, void *dst, CARDCallback callback) {
    CARDControl *card;
    card = &__CARDBlock[channel];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    card->xferCallback = callback;
    card->repeat = (int) (length / CARD_SEG_SIZE);
    card->addr = addr;
    card->buffer = dst;

    return __CARDReadSegment(channel, BlockReadCallback);
}

/**
 * @note Address: 0x800E4EB4
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `BlockWriteCallback` (Dolphin CARD library,
 * file-static in the real source) - __CARDWritePage's own callback,
 * chained until the full multi-page transfer __CARDWrite below
 * completes. Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDRdwr.c.
 */
static void BlockWriteCallback(s32 channel, s32 result) {
    CARDControl *card;
    CARDCallback callback;

    card = &__CARDBlock[channel];
    if (result < 0) {
        goto error;
    }

    card->xferred += CARD_PAGE_SIZE;

    card->addr += CARD_PAGE_SIZE;
    (u8 *) card->buffer += CARD_PAGE_SIZE;
    if (--card->repeat <= 0) {
        goto error;
    }

    result = __CARDWritePage(channel, BlockWriteCallback);
    if (result < 0) {
        goto error;
    }
    return;

error:
    if (card->apiCallback == NULL) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->xferCallback;
    if (callback) {
        card->xferCallback = NULL;
        callback(channel, result);
    }
}

/**
 * @note Address: 0x800E4F90
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDWrite` (Dolphin CARD library). Ported directly
 * from pikmin2's identically-built src/Dolphin/card/CARDRdwr.c.
 */
s32 __CARDWrite(s32 channel, u32 addr, s32 length, void *dst, CARDCallback callback) {
    CARDControl *card;
    card = &__CARDBlock[channel];
    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    card->xferCallback = callback;
    card->repeat = (int) (length / CARD_PAGE_SIZE);
    card->addr = addr;
    card->buffer = dst;

    return __CARDWritePage(channel, BlockWriteCallback);
}

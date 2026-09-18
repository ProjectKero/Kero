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

static void UpdateIconOffsets(CARDDir *entry, CARDStat *state);

/**
 * @note Address: 0x800E8BCC
 * @note Size: 0x1F8
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `UpdateIconOffsets` (Dolphin CARD library,
 * file-static). Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDStat.c (exact 0x1F8-byte size match confirms
 * pikmin2, not ac-decomp, is the real reference for this whole file).
 */
static void UpdateIconOffsets(CARDDir *entry, CARDStat *state) {
    u32 offset;
    BOOL iconTlut;
    int i;

    offset = entry->iconAddr;
    if (offset == 0xffffffff) {
        state->bannerFormat = 0;
        state->iconFormat = 0;
        state->iconSpeed = 0;
        offset = 0;
    }

    iconTlut = FALSE;
    switch (CARDGetBannerFormat(entry)) {
    case CARD_STAT_BANNER_C8:
        state->offsetBanner = offset;
        offset += CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
        state->offsetBannerTlut = offset;
        offset += 2 * 256;
        break;
    case CARD_STAT_BANNER_RGB5A3:
        state->offsetBanner = offset;
        offset += 2 * CARD_BANNER_WIDTH * CARD_BANNER_HEIGHT;
        state->offsetBannerTlut = 0xffffffff;
        break;
    default:
        state->offsetBanner = 0xffffffff;
        state->offsetBannerTlut = 0xffffffff;
        break;
    }
    for (i = 0; i < CARD_ICON_MAX; ++i) {
        switch (CARDGetIconFormat(entry, i)) {
        case CARD_STAT_ICON_C8:
            state->offsetIcon[i] = offset;
            offset += CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
            iconTlut = TRUE;
            break;
        case CARD_STAT_ICON_RGB5A3:
            state->offsetIcon[i] = offset;
            offset += 2 * CARD_ICON_WIDTH * CARD_ICON_HEIGHT;
            break;
        default:
            state->offsetIcon[i] = 0xffffffff;
            break;
        }
    }
    if (iconTlut) {
        state->offsetIconTlut = offset;
        offset += 2 * 256;
    } else {
        state->offsetIconTlut = 0xffffffff;
    }
    state->offsetData = offset;
}

/**
 * @note Address: 0x800E8DC4
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDGetStatus` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDStat.c.
 * Calls this project's own real `__CARDIsReadable` (a single call) -
 * matches pikmin2's own body, not ac-decomp's own 2-call
 * __CARDAccess+__CARDIsPublic-fallback shape.
 */
s32 CARDGetStatus(s32 channel, s32 fileNo, CARDStat *state) {
    CARDControl *card;
    CARDDirectoryBlock *dir;
    CARDDir *ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir->entries[fileNo];
    result = __CARDIsReadable(card, ent);

    if (result >= 0) {
        memcpy(state->gameName, ent->gameName, sizeof(state->gameName));
        memcpy(state->company, ent->company, sizeof(state->company));
        state->length = (u32) ent->length * card->sectorSize;
        memcpy(state->fileName, ent->fileName, CARD_FILENAME_MAX);
        state->time = ent->time;

        state->bannerFormat = ent->bannerFormat;
        state->iconAddr = ent->iconAddr;
        state->iconFormat = ent->iconFormat;
        state->iconSpeed = ent->iconSpeed;
        state->commentAddr = ent->commentAddr;

        UpdateIconOffsets(ent, state);
    }
    return __CARDPutControlBlock(card, result);
}

/**
 * @note Address: 0x800E8ED8
 * @note Size: 0x174
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDSetStatusAsync` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDStat.c.
 */
s32 CARDSetStatusAsync(s32 channel, s32 fileNo, CARDStat *state, CARDCallback callback) {
    CARDControl *card;
    CARDDirectoryBlock *dir;
    CARDDir *ent;
    s32 result;

    if (fileNo < 0 || CARD_MAX_FILE <= fileNo || (state->iconAddr != 0xffffffff && CARD_READ_SIZE <= state->iconAddr)
        || (state->commentAddr != 0xffffffff && CARD_SYSTEM_BLOCK_SIZE - CARD_COMMENT_SIZE < state->commentAddr % CARD_SYSTEM_BLOCK_SIZE)) {
        return CARD_RESULT_FATAL_ERROR;
    }
    result = __CARDGetControlBlock(channel, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir->entries[fileNo];
    result = __CARDIsWritable(card, ent);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }

    ent->bannerFormat = state->bannerFormat;
    ent->iconAddr = state->iconAddr;
    ent->iconFormat = state->iconFormat;
    ent->iconSpeed = state->iconSpeed;
    ent->commentAddr = state->commentAddr;
    UpdateIconOffsets(ent, state);

    if (ent->iconAddr == 0xffffffff) {
        CARDSetIconSpeed(ent, 0, CARD_STAT_SPEED_FAST);
    }

    ent->time = (u32) OSTicksToSeconds(OSGetTime());
    result = __CARDUpdateDir(channel, callback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

/**
 * @note Address: 0x800E904C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDSetStatus` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDStat.c.
 */
s32 CARDSetStatus(s32 channel, s32 fileNo, CARDStat *state) {
    s32 result = CARDSetStatusAsync(channel, fileNo, state, __CARDSyncCallback);
    if (result < 0) {
        return result;
    }

    return __CARDSync(channel);
}

#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/os.h>
#include <string.h>

/* Real card-info array (size 0x110 per CARDControl, see include/dolphin/card.h)
 * - see dolphin/card/CARDBios.c's own comment for the other real-SDK users of
 * this same still-unclaimed .bss global; kept as a local byte-array extern
 * here rather than __CARDBlock[2] to avoid a cross-file data-claim rename
 * outside this claim's own scope. */
extern u8 lbl_8026B000[0x220];

/* Real memcmp (MSL runtime library) - see dolphin/card/CARDOpen.c's own
 * comment for the pre-existing, unrelated MSL/mem.c gap this works
 * around (out of this claim's own scope to fix there directly). */
extern int fn_800F9B30(const void *lhs, const void *rhs, unsigned long count);
#define memcmp fn_800F9B30

/**
 * @note Address: 0x800E9094
 * @note Size: 0x1FC
 *
 * Real SDK function `CARDRenameAsync` (Dolphin CARD library). pikmin2
 * doesn't have this file at all - ported directly from ac-decomp's
 * src/static/dolphin/card/CARDRename.c instead, the only usable
 * reference for this whole file. Calls this project's own real
 * `__CARDIsWritable` at the file-access-check step (not ac-decomp's own
 * `__CARDAccess` name) - confirmed the same real call address as every
 * other __CARDIsWritable caller already landed in this cluster.
 */
s32 CARDRenameAsync(s32 chan, const char *old, const char *new, CARDCallback callback) {
    CARDControl *card;
    CARDDirectoryBlock *dir;
    CARDDir *ent;
    s32 result;
    int fileNo;
    int newNo;
    int oldNo;

    if (old[0] == 0xFF || new[0] == 0xFF || old[0] == 0 || new[0] == 0) {
        return CARD_RESULT_FATAL_ERROR;
    }
    if (CARD_FILENAME_MAX < (u32) strlen(old) || CARD_FILENAME_MAX < (u32) strlen(new)) {
        return CARD_RESULT_NAMETOOLONG;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    newNo = oldNo = -1;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        ent = &dir->entries[fileNo];
        if (ent->gameName[0] == 0xFF) {
            continue;
        }

        if (memcmp(ent->gameName, card->diskID->game_name, sizeof(ent->gameName)) != 0
            || memcmp(ent->company, card->diskID->company, sizeof(ent->company)) != 0) {
            continue;
        }

        if (__CARDCompareFileName(ent, old)) {
            oldNo = fileNo;
        }
        if (__CARDCompareFileName(ent, new)) {
            newNo = fileNo;
        }
    }

    if (oldNo == -1) {
        return __CARDPutControlBlock(card, CARD_RESULT_NOFILE);
    }
    if (newNo != -1) {
        return __CARDPutControlBlock(card, CARD_RESULT_EXIST);
    }

    ent = &dir->entries[oldNo];
    result = __CARDIsWritable(card, ent);
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }

    strncpy((char *) ent->fileName, new, CARD_FILENAME_MAX);
    ent->time = (u32) OSTicksToSeconds(OSGetTime());

    result = __CARDUpdateDir(chan, callback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }

    return result;
}

/**
 * @note Address: 0x800E9290
 * @note Size: 0x48
 *
 * Real SDK function `CARDRename` (Dolphin CARD library). Ported directly
 * from ac-decomp's src/static/dolphin/card/CARDRename.c.
 */
s32 CARDRename(s32 chan, const char *oldName, const char *newName) {
    s32 result = CARDRenameAsync(chan, oldName, newName, __CARDSyncCallback);

    if (result < 0) {
        return result;
    }
    return __CARDSync(chan);
}

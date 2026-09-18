#include <dolphin/types.h>
#include <dolphin/card.h>

/**
 * @note Address: 0x800E7BB0
 * @note Size: 0x104
 * @note Match: 88.74% (fuzzy)
 *
 * Real SDK function `CARDFastOpen` (Dolphin CARD library) - NOT
 * `__CARDGetFileNo` as an earlier pass here first guessed (that guess
 * was disproven by this function's own real disasm: its 2nd parameter
 * is bounds-checked against `0 <= x < CARD_MAX_FILE` and multiplied by
 * `sizeof(CARDDir)` - a file NUMBER, not a `char *fileName` - and
 * CARDOpen below turns out to fully auto-inline its own real
 * __CARDGetFileNo call at -O4 instead of branching here, confirmed by
 * CARDOpen's own disasm calling __CARDAccess/__CARDCompareFileName
 * directly in a loop). Real shape matches ac-decomp's own
 * src/static/dolphin/card/CARDOpen.c CARDFastOpen(s32 chan, s32 fileNo,
 * CARDFileInfo *fileInfo) - opens a file by its already-known index
 * instead of searching by name - but this build's own body differs from
 * ac-decomp's (which calls __CARDAccess then a separate __CARDIsPublic
 * helper): this one calls __CARDIsWritable directly and inlines the
 * `permission & 0x4` fallback check itself (the same body
 * __CARDIsReadable has, just duplicated here instead of calling it -
 * see kero_branch_duplication_pattern memory for this project's other
 * confirmed instances of retail duplicating shared logic instead of
 * sharing a call). Reconstructed directly from this function's own
 * disasm (build/GKREB2/asm/auto_01_800E65DC_text.s).
 *
 * Split into its own TU (separate from dolphin/card/CARDOpen.c, which
 * holds __CARDIsWritable's own real definition) purely to keep -inline
 * auto from folding __CARDIsWritable's whole body into this call -
 * MWCC inlines it here even though __CARDIsWritable already has another
 * real caller (__CARDIsReadable) in the same TU when both live in one
 * file; a cross-TU call can never get silently inlined, so the
 * temporary `#pragma dont_inline` fix (right technique, wrong precedent
 * - GXTexture.c's own case has just one caller) ended up perturbing
 * __CARDIsWritable/__CARDIsReadable's own already-matching codegen
 * instead of fixing just this call site.
 *
 * NonMatching: 48/67 instructions differ, ours 256 bytes vs retail's
 * real 260 - a real register-allocation + scheduling tie-break around
 * the `card`/`ent` reload before the __CARDIsWritable call (retail
 * reloads `card` from its own stack slot into r4 a second time right
 * after __CARDGetDirBlock, computing `entry`'s final address into r28
 * afterward; every source shape tried here - reordering the 4 locals,
 * `dir->entries + fileNo` instead of `&dir->entries[fileNo]`, an extra
 * cast on the __CARDIsWritable call - keeps producing the same "card"
 * in r3-only/"entry" in r31 shape instead). Not yet closed - logic is
 * 100% correct (see its own byte-identical relocation targets and
 * control flow above), same class as this project's own
 * kero_register_tiebreak_playbook memory.
 */
s32 CARDFastOpen(s32 chan, s32 fileNo, CARDFileInfo *fileInfo) {
    CARDControl *card;
    CARDDirectoryBlock *dir;
    CARDDir *ent;
    s32 result;

    if (fileNo < 0 || fileNo >= CARD_MAX_FILE) {
        return CARD_RESULT_FATAL_ERROR;
    }

    fileInfo->chan = -1;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }

    dir = __CARDGetDirBlock(card);
    ent = &dir->entries[fileNo];
    result = __CARDIsWritable(card, ent);
    if (result == CARD_RESULT_NOPERM && (ent->permission & 0x4)) {
        result = CARD_RESULT_READY;
    }

    if (result >= 0) {
        if (!CARDIsValidBlockNo(card, ent->startBlock)) {
            result = CARD_RESULT_BROKEN;
        } else {
            fileInfo->chan = chan;
            fileInfo->fileNo = fileNo;
            fileInfo->offset = 0;
            fileInfo->iBlock = ent->startBlock;
        }
    }
    return __CARDPutControlBlock(card, result);
}

/* Real SDK function `__CARDGetFileNo` (Dolphin CARD library, file-static
 * - matches pikmin2's own identically-shaped src/Dolphin/card/CARDOpen.c,
 * whose own copy has no independent real address either, "@note
 * Address: N/A" there). -O4 fully auto-inlines this into its one real
 * caller, CARDOpen below - confirmed by CARDOpen's own disasm containing
 * this exact search loop directly, with no separate real address of its
 * own in this project either. */
static s32 __CARDGetFileNo(CARDControl *card, char *fileName, s32 *outFileNo) {
    CARDDirectoryBlock *dir;
    CARDDir *entry;
    s32 fileNo;
    s32 result;

    if (!card->attached) {
        return CARD_RESULT_NOCARD;
    }

    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        entry = &dir->entries[fileNo];
        result = __CARDAccess(card, entry);
        if (result < 0) {
            continue;
        }
        if (__CARDCompareFileName(entry, fileName)) {
            *outFileNo = fileNo;
            return CARD_RESULT_READY;
        }
    }

    return CARD_RESULT_NOFILE;
}

/**
 * @note Address: 0x800E7CB4
 * @note Size: 0x11C
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDOpen` (Dolphin CARD library). Ported directly
 * from pikmin2's identically-built src/Dolphin/card/CARDOpen.c - source
 * calls the separate `__CARDGetFileNo` helper (still declared static
 * inline-only above, no independent real address of its own), but -O4
 * fully auto-inlines that call here (confirmed by this function's own
 * disasm: a genuine __CARDAccess/__CARDCompareFileName search loop
 * appears directly inside CARDOpen's own real instruction range, not a
 * `bl` to a shared helper) - see CARDFastOpen's own comment above for
 * how that was confirmed. TRUE 100%.
 */
s32 CARDOpen(s32 chan, char *fileName, CARDFileInfo *fileInfo) {
    CARDControl *card;
    CARDDirectoryBlock *dir;
    CARDDir *ent;
    s32 result;
    s32 fileNo;

    fileInfo->chan = -1;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    result = __CARDGetFileNo(card, fileName, &fileNo);
    if (0 <= result) {
        dir = __CARDGetDirBlock(card);
        ent = &dir->entries[fileNo];
        if (!CARDIsValidBlockNo(card, ent->startBlock)) {
            result = CARD_RESULT_BROKEN;
        } else {
            fileInfo->chan = chan;
            fileInfo->fileNo = fileNo;
            fileInfo->offset = 0;
            fileInfo->iBlock = ent->startBlock;
        }
    }
    return __CARDPutControlBlock(card, result);
}

/**
 * @note Address: 0x800E7DD0
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDClose` (Dolphin CARD library). Ported directly
 * from pikmin2's identically-built src/Dolphin/card/CARDOpen.c.
 */
s32 CARDClose(CARDFileInfo *fileInfo) {
    CARDControl *card;
    s32 result;

    result = __CARDGetControlBlock(fileInfo->chan, &card);
    if (result < 0) {
        return result;
    }

    fileInfo->chan = -1;
    return __CARDPutControlBlock(card, CARD_RESULT_READY);
}

/**
 * @note Address: 0x800E7E24
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDIsOpened` (Dolphin CARD library) - was
 * already auto-integrated generically as game/sweep/sweep_800E7E24.c's
 * own fn_800E7E24 (`return 0;`, no live args - m2c dropped both unused
 * parameters). Real identity confirmed against ac-decomp's identically-
 * shaped src/static/dolphin/card/CARDOpen.c, whose own __CARDIsOpened is
 * a literal `{ return FALSE; }` stub (both parameters genuinely unused -
 * this SDK build never actually tracks open files per-slot). Ported
 * directly, replacing the sweep-integrated generic version.
 */
BOOL __CARDIsOpened(CARDControl *card, s32 fileNo) {
    return FALSE;
}

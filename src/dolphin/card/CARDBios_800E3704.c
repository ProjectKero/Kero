#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/card.h>

/* Real Dolphin SDK function cluster (dolphin/card/CARDBios.c) - the tail end
 * of that real source file's own function list (__CARDSetDiskID through
 * OnReset), landed as its own file since it isn't byte-contiguous with
 * dolphin/card/CARDBios.c's own claim (dolphin/card/CARDBios_800E36FC.c's
 * lone __CARDGetFontEncode sits in between). Identified the same way as
 * that cluster: cumulative size arithmetic against pikmin2's identically-
 * built src/Dolphin/card/CARDBios.c matches every dtk function boundary in
 * this range exactly - __CARDSetDiskID(0x38) + __CARDGetControlBlock(0xB8)
 * + __CARDPutControlBlock(0x64) + CARDFreeBlocks(0x150) +
 * CARDGetSectorSize(0x84, real body not in pikmin2's own source since that
 * build stripped it as unused - reconstructed from the real Dolphin CARD
 * library's well-known __CARDGetControlBlock/__CARDPutControlBlock
 * get-property idiom, confirmed field-for-field against this project's own
 * disasm) + __CARDSync(0x98) + OnReset(0x50) sums to exactly
 * 0x800E3704-0x800E3B14, landing precisely on every intermediate .fn
 * boundary dtk found (right up to bitrev, dolphin/card/CARDUnlock.c's own
 * next real function). */

/* Real card-info array (size 0x110 per CARDControl) - shared .bss global,
 * still unclaimed; see dolphin/card/CARDUnlock.c's own comment for the
 * other users of this same blob. */
extern u8 lbl_8026B000[0x220];
#define CARD(channel) ((CARDControl *) (lbl_8026B000 + (channel) * 0x110))

/* Real __CARDDiskNone (include/dolphin/card.h already forward-declares it,
 * but its own real backing storage is still unclaimed - confirmed via
 * disasm to sit immediately after lbl_8026B000's own 2*0x110 bytes, not as
 * an independent symbol) - computed as pointer arithmetic on this same
 * still-unclaimed lbl_8026B000 blob directly inside __CARDSetDiskID below
 * (kept relative to that function's own already-live `card` base pointer
 * to match retail's real single-computation codegen), rather than a new
 * `extern DVDDiskID __CARDDiskNone;` definition. */

/* Real Dolphin SDK function `__CARDGetFatBlock` (returns card->currentFat,
 * offset 0x88) - a DIFFERENT real SDK source file (pikmin2's own
 * src/Dolphin/card/CARDBlock.c), confirmed via this file's own
 * CARDFreeBlocks call site (argument/field-offset match, and pikmin2's
 * real CARDFreeBlocks calls __CARDGetFatBlock the same way) - out of this
 * claim's own scope, still landed generically as
 * game/sweep/sweep_800E500C.c. */
extern CARDFatBlock *fn_800E500C(CARDControl *card);

/* Real Dolphin SDK function `__CARDGetDirBlock` (returns card->currentDir,
 * offset 0x84) - another separate real SDK source file (pikmin2's own
 * src/Dolphin/card/CARDDir.c), confirmed the same way as fn_800E500C above
 * - out of this claim's own scope, still landed generically as
 * game/sweep/sweep_800E5410.c. */
extern CARDDirectoryBlock *fn_800E5410(CARDControl *card);

/* Real Dolphin SDK function `CARDUnmount` - out of this claim's own scope,
 * still entirely unclaimed (real address 0x800E6FF0, confirmed only by
 * this file's own 2 call sites - include/dolphin/card.h already
 * prototypes the real function under its real name/signature, but nothing
 * yet backs that address). */
extern s32 fn_800E6FF0(s32 channel);

/**
 * @note Address: 0x800E3704
 * @note Size: 0x38
 */
void __CARDSetDiskID(const DVDDiskID *diskID) {
    CARDControl *card = CARD(0);

    card[0].diskID = diskID ? diskID : (const DVDDiskID *) ((u8 *) card + 0x220);
    card[1].diskID = diskID ? diskID : (const DVDDiskID *) ((u8 *) card + 0x220);
}

/**
 * @note Address: 0x800E373C
 * @note Size: 0xB8
 *
 * Real Dolphin SDK function `__CARDGetControlBlock`, already prototyped in
 * include/dolphin/card.h - previously landed generically as
 * game/AcquireResourceSlot.c's own fn_800E373C before this cluster's real
 * identity was confirmed: every field it touches matches CARDControl
 * exactly (diskID@0x10C, attached@0x00, result@0x04 against
 * CARD_RESULT_BUSY/-1, apiCallback@0xD0), and this file's own
 * CARDFreeBlocks (0x800E3858) calls it first and checks its result the
 * same way pikmin2's real CARDFreeBlocks does.
 *
 * TRUE 100% (mw_version GC/1.2.5n, not this lib block's default GC/2.7 -
 * see this file's own configure.py Object() comment; independently
 * verified byte-identical via tools/elfutil.py rawdiff back when this was
 * still game/AcquireResourceSlot.c).
 */
s32 __CARDGetControlBlock(s32 channel, CARDControl **card) {
    s32 result;
    CARDControl *reqCard;
    BOOL enabled;

    reqCard = CARD(channel);
    if ((channel < 0) || (channel >= 2) || (reqCard->diskID == NULL)) {
        return CARD_RESULT_FATAL_ERROR;
    }
    enabled = OSDisableInterrupts();
    if (!reqCard->attached) {
        result = CARD_RESULT_NOCARD;
    } else if (reqCard->result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_BUSY;
    } else {
        reqCard->result = CARD_RESULT_BUSY;
        result = CARD_RESULT_READY;
        reqCard->apiCallback = NULL;
        *card = reqCard;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

/**
 * @note Address: 0x800E37F4
 * @note Size: 0x64
 */
s32 __CARDPutControlBlock(CARDControl *card, s32 result) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (card->attached) {
        card->result = result;
    } else if (card->result == CARD_RESULT_BUSY) {
        card->result = result;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

/**
 * @note Address: 0x800E3858
 * @note Size: 0x150
 */
s32 CARDFreeBlocks(s32 channel, s32 *byteNotUsed, s32 *filesNotUsed) {
    CARDControl *card;
    s32 result;
    CARDFatBlock *fat;
    CARDDirectoryBlock *dir;
    CARDDir *ent;
    u16 fileNo;

    result = __CARDGetControlBlock(channel, &card);
    if (result < 0) {
        return result;
    }

    fat = fn_800E500C(card);
    dir = fn_800E5410(card);
    if (fat == NULL || dir == NULL) {
        return __CARDPutControlBlock(card, CARD_RESULT_BROKEN);
    }

    if (byteNotUsed) {
        *byteNotUsed = (s32) (card->sectorSize * fat->freeBlocks);
    }

    if (filesNotUsed) {
        *filesNotUsed = 0;
        for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
            ent = &dir->entries[fileNo];
            if (ent->fileName[0] == 0xff) {
                ++*filesNotUsed;
            }
        }
    }

    return __CARDPutControlBlock(card, CARD_RESULT_READY);
}

/**
 * @note Address: 0x800E39A8
 * @note Size: 0x84
 *
 * Real Dolphin SDK function `CARDGetSectorSize` (include/dolphin/card.h's
 * own CARDControl.sectorSize field comment already names this as one of
 * its readers) - pikmin2's own build stripped it as unused (its source
 * comment only records the real address/size as N/A, no body survives
 * there), so this body is reconstructed from the real Dolphin CARD
 * library's standard get-property idiom (__CARDGetControlBlock, read the
 * field, __CARDPutControlBlock) and confirmed field-for-field against this
 * project's own disasm (reads CARDControl.sectorSize@0xC, matches
 * __CARDPutControlBlock's own body fully inlined here rather than called).
 */
s32 CARDGetSectorSize(s32 chan, u32 *size) {
    CARDControl *card;
    s32 result;

    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    *size = card->sectorSize;
    return __CARDPutControlBlock(card, CARD_RESULT_READY);
}

/* Real CARDGetResultCode (pikmin2 "@note Address: N/A" - always inlined
 * into its own 2 real callers, never independently instantiated;
 * confirmed here by __CARDSync's own disasm: the channel bounds check plus
 * a direct CARDControl.result@0x04 read are both inlined into its loop). */
static inline s32 CARDGetResultCode(s32 channel) {
    if (channel < 0 || channel >= 2) {
        return CARD_RESULT_FATAL_ERROR;
    }
    return CARD(channel)->result;
}

/**
 * @note Address: 0x800E3A2C
 * @note Size: 0x98
 */
s32 __CARDSync(s32 channel) {
    CARDControl *card;
    s32 result;
    BOOL enabled;

    card = CARD(channel);
    enabled = OSDisableInterrupts();

    while ((result = CARDGetResultCode(channel)) == CARD_RESULT_BUSY) {
        OSSleepThread(&card->threadQueue);
    }

    OSRestoreInterrupts(enabled);
    return result;
}

/**
 * @note Address: 0x800E3AC4
 * @note Size: 0x50
 *
 * Real Dolphin SDK `OnReset` (registered by CARDInit's own
 * OSRegisterResetFunction call, game/GameInit.c/dolphin/card/CARDBios.c -
 * confirmed via the real OSResetFunctionInfo initializer's own func
 * pointer, read directly from the retail DOL: 0x800E3AC4). Suffixed with
 * its own address (same convention as dolphin/os/OSMemory.c's own
 * OnReset_800D3D6C) since the real SDK reuses this exact static name in
 * multiple subsystems and dolphin/os/OSAlarm.c already claims the bare
 * `OnReset` name for its own, unrelated, reset handler.
 */
BOOL OnReset_800E3AC4(BOOL f) {
    if (!f) {
        if (fn_800E6FF0(0) == CARD_RESULT_BUSY || fn_800E6FF0(1) == CARD_RESULT_BUSY) {
            return FALSE;
        }
    }
    return TRUE;
}

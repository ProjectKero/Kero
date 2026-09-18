#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/os.h>
#include <dolphin/exi/EXIBios.h>

/* Real card-info array (size 0x110 per CARDControl, see include/dolphin/card.h)
 * - see dolphin/card/CARDBios.c's own comment for the other real-SDK users of
 * this same still-unclaimed .bss global; kept as a local byte-array extern
 * here rather than __CARDBlock[2] to avoid a cross-file data-claim rename
 * outside this claim's own scope. */
extern CARDControl __CARDBlock[2];

/* Real SDK file-static tables `SectorSizeTable`/`LatencyTable` (Dolphin
 * CARD library) - identified by their own real disasm (this file's own
 * IsCard, below: `lis r4,SectorSizeTable@ha` / `lwz r3,0x0(r3)` table probe
 * matching pikmin2's own `SectorSizeTable[(id & 0x3800) >> 11]`). Backing
 * bytes now landed byte-for-byte at 0x80259CA0/0x80259CC0 (confirmed via
 * read_dol_bytes against orig/GKREB2/sys/main.dol) - real values are
 * pikmin2-verbatim (both real SDK source's own `dolphin/card/CARDMount.c`
 * static tables, no separate `arq.c`-style missing file involved). */
static u32 SectorSizeTable[8] = {
	8 * 1024, 16 * 1024, 32 * 1024, 64 * 1024, 128 * 1024, 256 * 1024, 0, 0,
};

static u32 LatencyTable[8] = {
	4, 8, 16, 32, 64, 128, 256, 512,
};

/* Real SDK global `__CARDVendorID` (include/dolphin/card.h already
 * declares this one without an AT_ADDRESS pin, exactly like that same
 * header's own __CARDBlock). Real .sdata slot confirmed by this file's own
 * IsCard disasm (`lhz r0, __CARDVendorID@sda21(r0)`). Real definition now
 * landed (0x8029BED8 = 0xFFFF, byte-for-byte match) - retail's own real
 * defining TU is `dolphin/card/CARDNet.c` (pikmin2's own
 * `u16 __CARDVendorID = 0xFFFF;`), which doesn't exist as its own file in
 * this project (same "no separate file, define in the actual consumer"
 * pattern as ai_800E1AF0.c's own __ARQVersion). */
u16 __CARDVendorID = 0xFFFF;

/* Real SDK global `__CARDPermMask` (include/dolphin/card.h, same
 * no-AT_ADDRESS-pin situation as __CARDVendorID above; real consumer is
 * dolphin/card/CARDOpen.c's __CARDIsWritable, not this file - defined here
 * instead because dtk's own split-alignment rule hard-rejects a
 * splits.txt boundary at 0x8029BEDA, not 4-byte aligned since it's a
 * 1-byte field sitting right after this file's own __CARDVendorID; this
 * file's own .sdata claim already extends through this word for that
 * reason). Real definition now landed (0x1C = 28, byte-for-byte match) -
 * same missing-CARDNet.c pattern as __CARDVendorID. */
u8 __CARDPermMask = 28;

/* Real SDK global `GameChoice`, already given its own real fixed address
 * by dolphin/pad/Pad_2.c - same real global, declared the same way here
 * (file-local AT_ADDRESS extern, matching that file's own convention)
 * rather than sharing a single header declaration across files outside
 * this claim's own scope. */
extern u8 GameChoice AT_ADDRESS(0x800030E3);

static void DoUnmount(s32 channel, s32 result);

/**
 * @note Address: 0x800E65DC
 * @note Size: 0xCC
 * @note Match: 100.00% (fuzzy)
 *
 * Real SDK function `IsCard` (Dolphin CARD library, file-static) -
 * validates a raw EXI device ID as a genuine memory card ID. Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDMount.c,
 * using this file's own SectorSizeTable/__CARDVendorID globals (both now
 * real definitions, see their own comments above).
 */
static BOOL IsCard(u32 id) {
    u32 size;
    s32 sectorSize;
    if (id & (0xFFFF0000) && (id != 0x80000004 || __CARDVendorID == 0xFFFF)) {
        return FALSE;
    }

    if ((id & 3) != 0) {
        return FALSE;
    }

    size = id & 0xfc;
    switch (size) {
    case 4:
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
        break;
    default:
        return FALSE;
        break;
    }

    sectorSize = SectorSizeTable[(id & 0x00003800) >> 11];
    if (sectorSize == 0) {
        return FALSE;
    }

    if ((size * 1024 * 1024 / 8) / sectorSize < 8) {
        return FALSE;
    }

    return TRUE;
}

/**
 * @note Address: 0x800E66A8
 * @note Size: 0x17C
 * @note Match: 100.00% (fuzzy)
 *
 * Real SDK function `CARDProbeEx` (Dolphin CARD library) - CARDProbe
 * (pikmin2's own 0x38-byte thin wrapper around EXIProbe) doesn't appear
 * as its own real address in this project's gap (dead-stripped, unused
 * by this game - nothing in the retained call graph reaches it). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDMount.c.
 */
s32 CARDProbeEx(s32 channel, s32 *memSize, s32 *sectorSize) {
    u32 id;
    CARDControl *card;
    BOOL enabled;
    s32 result;
    int probe;

    if (channel < 0 || 2 <= channel) {
        return CARD_RESULT_FATAL_ERROR;
    }

    if (GameChoice & 0x80) {
        return CARD_RESULT_NOCARD;
    }

    card = &__CARDBlock[channel];
    enabled = OSDisableInterrupts();

    probe = EXIProbeEx(channel);
    if (probe == -1) {
        result = CARD_RESULT_NOCARD;
    } else if (probe == 0) {
        result = CARD_RESULT_BUSY;
    } else if (card->attached) {
        if (card->mountStep < 1) {
            result = CARD_RESULT_BUSY;
        } else {
            if (memSize) {
                *memSize = card->size;
            }
            if (sectorSize) {
                *sectorSize = card->sectorSize;
            }
            result = CARD_RESULT_READY;
        }
    } else if ((EXIGetState(channel) & 8)) {
        result = CARD_RESULT_WRONGDEVICE;
    } else if (!EXIGetID(channel, 0, &id)) {
        result = CARD_RESULT_BUSY;
    } else if (IsCard(id)) {
        if (memSize) {
            *memSize = (s32) (id & 0xfc);
        }
        if (sectorSize) {
            *sectorSize = SectorSizeTable[(id & 0x00003800) >> 11];
        }
        result = CARD_RESULT_READY;
    } else {
        result = CARD_RESULT_WRONGDEVICE;
    }

    OSRestoreInterrupts(enabled);
    return result;
}

/**
 * @note Address: 0x800E6824
 * @note Size: 0x410
 * @note Match: 100.00% (fuzzy)
 *
 * Real SDK function `DoMount` (Dolphin CARD library, file-static).
 * Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDMount.c.
 */
static s32 DoMount(s32 channel) {
    CARDControl *card;
    u32 id;
    u8 status;
    s32 result;
    OSSramEx *sram;
    int i;
    u8 checkSum;
    int step;

    card = &__CARDBlock[channel];

    if (card->mountStep == 0) {
        if (EXIGetID(channel, 0, &id) == 0) {
            result = CARD_RESULT_NOCARD;
        } else if (IsCard(id)) {
            result = CARD_RESULT_READY;
        } else {
            result = CARD_RESULT_WRONGDEVICE;
        }
        if (result < 0) {
            goto error;
        }

        card->cid = id;

        card->size = (u16) (id & 0xFC);
        card->sectorSize = SectorSizeTable[(id & 0x00003800) >> 11];
        card->cBlock = (u16) ((card->size * 1024 * 1024 / 8) / card->sectorSize);
        card->latency = LatencyTable[(id & 0x00000700) >> 8];

        result = __CARDClearStatus(channel);
        if (result < 0) {
            goto error;
        }
        result = __CARDReadStatus(channel, &status);
        if (result < 0) {
            goto error;
        }

        if (!EXIProbe(channel)) {
            result = CARD_RESULT_NOCARD;
            goto error;
        }

        if (!(status & 0x40)) {
            result = __CARDUnlock(channel, card->id);
            if (result < 0) {
                goto error;
            }

            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++) {
                sram->flashID[channel][i] = card->id[i];
                checkSum += card->id[i];
            }
            sram->flashIDCheckSum[channel] = (u8) ~checkSum;
            __OSUnlockSramEx(TRUE);

            return result;
        } else {
            card->mountStep = 1;

            checkSum = 0;
            sram = __OSLockSramEx();
            for (i = 0; i < 12; i++) {
                checkSum += sram->flashID[channel][i];
            }
            __OSUnlockSramEx(FALSE);
            if (sram->flashIDCheckSum[channel] != (u8) ~checkSum) {
                result = CARD_RESULT_IOERROR;
                goto error;
            }
        }
    }

    if (card->mountStep == 1) {
        if (card->cid == 0x80000004) {
            u16 vendorID;

            sram = __OSLockSramEx();
            vendorID = *(u16 *) sram->flashID[channel];
            __OSUnlockSramEx(FALSE);

            if (__CARDVendorID == 0xffff || vendorID != __CARDVendorID) {
                result = CARD_RESULT_WRONGDEVICE;
                goto error;
            }
        }

        card->mountStep = 2;

        result = __CARDEnableInterrupt(channel, TRUE);
        if (result < 0) {
            goto error;
        }

        EXISetExiCallback(channel, __CARDExiHandler);
        EXIUnlock(channel);
        DCInvalidateRange(card->workArea, CARD_WORKAREA_SIZE);
    }

    step = card->mountStep - 2;
    result = __CARDRead(channel, (u32) card->sectorSize * step, CARD_SYSTEM_BLOCK_SIZE,
                         (u8 *) card->workArea + (CARD_SYSTEM_BLOCK_SIZE * step), __CARDMountCallback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;

error:
    EXIUnlock(channel);
    DoUnmount(channel, result);
    return result;
}

/**
 * @note Address: 0x800E6C34
 * @note Size: 0x138
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `__CARDMountCallback` (Dolphin CARD library). Real
 * address independently confirmed by dolphin/card/CARDUnlock.c's own
 * DoneCallback, whose own "target=__CARDMountCallback" relocation to
 * this exact address was the very first anchor point for this whole
 * cluster's investigation. Ported directly from pikmin2's
 * identically-built src/Dolphin/card/CARDMount.c.
 */
void __CARDMountCallback(s32 channel, s32 result) {
    CARDControl *card;
    CARDCallback callback;

    card = &__CARDBlock[channel];

    switch (result) {
    case CARD_RESULT_READY:
        if (++card->mountStep < CARD_MAX_MOUNT_STEP) {
            result = DoMount(channel);
            if (0 <= result) {
                return;
            }
        } else {
            result = __CARDVerify(card);
        }
        break;
    case CARD_RESULT_UNLOCKED:
        card->unlockCallback = __CARDMountCallback;
        if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
            return;
        }
        card->unlockCallback = NULL;

        result = DoMount(channel);
        if (0 <= result) {
            return;
        }
        break;
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_NOCARD:
        DoUnmount(channel, result);
        break;
    }

    callback = card->apiCallback;
    card->apiCallback = NULL;
    __CARDPutControlBlock(card, result);
    callback(channel, result);
}

/**
 * @note Address: 0x800E6D6C
 * @note Size: 0x1A0
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDMountAsync` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDMount.c.
 */
s32 CARDMountAsync(s32 channel, CARDMemoryCard *workArea, CARDCallback detachCallback, CARDCallback attachCallback) {
    CARDControl *card;
    BOOL enabled;

    if (channel < 0 || 2 <= channel) {
        return CARD_RESULT_FATAL_ERROR;
    }
    if (GameChoice & 0x80) {
        return CARD_RESULT_NOCARD;
    }
    card = &__CARDBlock[channel];

    enabled = OSDisableInterrupts();
    if (card->result == CARD_RESULT_BUSY) {
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_BUSY;
    }

    if (!card->attached && (EXIGetState(channel) & 0x08)) {
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_WRONGDEVICE;
    }

    card->result = CARD_RESULT_BUSY;
    card->workArea = workArea;
    card->extCallback = detachCallback;
    card->apiCallback = attachCallback ? attachCallback : __CARDDefaultApiCallback;
    card->exiCallback = NULL;

    if (!card->attached && !EXIAttach(channel, __CARDExtHandler)) {
        card->result = CARD_RESULT_NOCARD;
        OSRestoreInterrupts(enabled);
        return CARD_RESULT_NOCARD;
    }

    card->mountStep = 0;
    card->attached = TRUE;
    EXISetExiCallback(channel, 0);
    OSCancelAlarm(&card->alarm);

    card->currentDir = 0;
    card->currentFat = 0;

    OSRestoreInterrupts(enabled);

    card->unlockCallback = __CARDMountCallback;
    if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
        return CARD_RESULT_READY;
    }
    card->unlockCallback = NULL;

    return DoMount(channel);
}

/**
 * @note Address: 0x800E6F0C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDMount` (Dolphin CARD library). Ported directly
 * from pikmin2's identically-built src/Dolphin/card/CARDMount.c.
 */
s32 CARDMount(s32 channel, CARDMemoryCard *workArea, CARDCallback detachCallback) {
    s32 result = CARDMountAsync(channel, workArea, detachCallback, __CARDSyncCallback);
    if (result < 0) {
        return result;
    }

    return __CARDSync(channel);
}

/**
 * @note Address: 0x800E6F54
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `DoUnmount` (Dolphin CARD library, file-static).
 * Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDMount.c.
 */
static void DoUnmount(s32 channel, s32 result) {
    CARDControl *card;
    BOOL enabled;

    card = &__CARDBlock[channel];
    enabled = OSDisableInterrupts();
    if (card->attached) {
        EXISetExiCallback(channel, 0);
        EXIDetach(channel);
        OSCancelAlarm(&card->alarm);
        card->attached = FALSE;
        card->result = result;
        card->mountStep = 0;
    }
    OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800E6FF0
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Real SDK function `CARDUnmount` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDMount.c.
 */
s32 CARDUnmount(s32 channel) {
    CARDControl *card;
    s32 result;

    result = __CARDGetControlBlock(channel, &card);
    if (result < 0) {
        return result;
    }
    DoUnmount(channel, CARD_RESULT_NOCARD);
    return CARD_RESULT_READY;
}

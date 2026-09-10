#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/os.h>
#include <dolphin/exi/EXIBios.h>
#include <dolphin/dsp.h>

/* Real Dolphin SDK file (dolphin/card/CARDBios.c) - a fully contiguous real
 * source-file range confirmed by cumulative size arithmetic matching every
 * single dtk-observed function-boundary address in this gap exactly, against
 * pikmin2's identically-built src/Dolphin/card/CARDBios.c (see
 * kero_pikmin2_sdk_match memory): __CARDDefaultApiCallback(0x4) +
 * __CARDSyncCallback(0x34) + __CARDExtHandler(0xD8) + __CARDExiHandler(0x118)
 * + __CARDTxHandler(0xA8) + __CARDUnlockedHandler(0x84) +
 * __CARDEnableInterrupt(0xC0) + __CARDReadStatus(0xF0) +
 * __CARDClearStatus(0xAC) + TimeoutHandler(0xA4) + Retry(0x22C, includes
 * inlined SetupTimeoutAlarm) + UnlockedCallback(0x110) + __CARDStart(0x1B4)
 * + __CARDReadSegment(0x134) + __CARDWritePage(0x11C) +
 * __CARDEraseSector(0xE0) sums to exactly 0x800E3650-0x800E27DC (0xE74
 * bytes), landing precisely on every intermediate .fn boundary dtk found.
 * __CARDGetFontEncode (0x8, the byte-contiguous next function) is landed
 * separately as dolphin/card/CARDBios_800E36FC.c since CARDInit - the real
 * file's own actual last function, needing a still-unclaimed shared
 * __CARDEncode static plus a forward OnReset() this claim doesn't otherwise
 * need - sits unclaimed in between (0x800E3650-0x800E36FC) and is left for
 * a future pass. */

/* Real card-info array (size 0x110 per CARDControl) - shared .bss global,
 * still unclaimed; see dolphin/card/CARDUnlock.c's own comment for the
 * other users of this same blob. */
extern u8 lbl_8026B000[0x220];
#define CARD(channel) ((CARDControl *) (lbl_8026B000 + (channel) * 0x110))

static s32 Retry(s32 channel);

/**
 * @note Address: 0x800E27DC
 * @note Size: 0x4
 *
 * TRUE 100% real no-op stub (previously landed generically as
 * game/Nop_800E27DC.c before this cluster's real identity was confirmed -
 * folded in here to keep the whole real SDK TU as one file).
 */
void __CARDDefaultApiCallback(s32 channel, s32 result) {
}

/**
 * @note Address: 0x800E27E0
 * @note Size: 0x34
 */
void __CARDSyncCallback(s32 channel, s32 result) {
    OSWakeupThread(&CARD(channel)->threadQueue);
}

/**
 * @note Address: 0x800E2814
 * @note Size: 0xD8
 */
void __CARDExtHandler(s32 channel, OSContext *context) {
    CARDControl *card;
    CARDCallback callback;

    card = CARD(channel);
    if (card->attached) {
        card->attached = FALSE;
        EXISetExiCallback(channel, NULL);
        OSCancelAlarm(&card->alarm);
        callback = card->exiCallback;

        if (callback) {
            card->exiCallback = NULL;
            callback(channel, CARD_RESULT_NOCARD);
        }

        if (card->result != CARD_RESULT_BUSY) {
            card->result = CARD_RESULT_NOCARD;
        }

        callback = card->extCallback;
        if (callback && CARD_MAX_MOUNT_STEP <= card->mountStep) {
            card->extCallback = NULL;
            callback(channel, CARD_RESULT_NOCARD);
        }
    }
}

/**
 * @note Address: 0x800E28EC
 * @note Size: 0x118
 */
void __CARDExiHandler(s32 channel, OSContext *context) {
    CARDControl *card;
    CARDCallback callback;
    u8 status;
    s32 result;

    card = CARD(channel);

    OSCancelAlarm(&card->alarm);

    if (!card->attached) {
        return;
    }

    if (!EXILock(channel, 0, 0)) {
        result = CARD_RESULT_FATAL_ERROR;
        goto fatal;
    }

    if ((result = __CARDReadStatus(channel, &status)) < 0 || (result = __CARDClearStatus(channel)) < 0) {
        goto error;
    }

    if ((result = (status & 0x18) ? CARD_RESULT_IOERROR : CARD_RESULT_READY) == CARD_RESULT_IOERROR && --card->retry > 0) {
        result = Retry(channel);
        if (result >= 0) {
            return;
        }
        goto fatal;
    }

error:
    EXIUnlock(channel);

fatal:
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = NULL;
        callback(channel, result);
    }
}

/**
 * @note Address: 0x800E2A04
 * @note Size: 0xA8
 */
void __CARDTxHandler(s32 channel, OSContext *context) {
    CARDControl *card;
    CARDCallback callback;
    BOOL err;

    card = CARD(channel);
    err = !EXIDeselect(channel);
    EXIUnlock(channel);
    callback = card->txCallback;
    if (callback) {
        card->txCallback = NULL;
        callback(channel, (!err && EXIProbe(channel)) ? CARD_RESULT_READY : CARD_RESULT_NOCARD);
    }
}

/**
 * @note Address: 0x800E2AAC
 * @note Size: 0x84
 *
 * TRUE 100% - landed and independently verified via tools/elfutil.py
 * rawdiff before this file grew to cover the rest of its real source TU.
 */
void __CARDUnlockedHandler(s32 channel, OSContext *context) {
    CARDControl *card;
    CARDCallback callback;

    card = CARD(channel);
    callback = card->unlockCallback;
    if (callback) {
        card->unlockCallback = NULL;
        callback(channel, EXIProbe(channel) ? CARD_RESULT_UNLOCKED : CARD_RESULT_NOCARD);
    }
}

/**
 * @note Address: 0x800E2B30
 * @note Size: 0xC0
 */
s32 __CARDEnableInterrupt(s32 channel, BOOL enable) {
    BOOL err;
    u32 cmd;

    if (!EXISelect(channel, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = enable ? 0x81010000 : 0x81000000;
    err = FALSE;
    err |= !EXIImm(channel, &cmd, 2, 1, NULL);
    err |= !EXISync(channel);
    err |= !EXIDeselect(channel);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/**
 * @note Address: 0x800E2BF0
 * @note Size: 0xF0
 */
s32 __CARDReadStatus(s32 channel, u8 *status) {
    BOOL err;
    u32 cmd;

    if (!EXISelect(channel, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = 0x83000000;
    err = FALSE;
    err |= !EXIImm(channel, &cmd, 2, 1, NULL);
    err |= !EXISync(channel);
    err |= !EXIImm(channel, status, 1, 0, NULL);
    err |= !EXISync(channel);
    err |= !EXIDeselect(channel);
    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/**
 * @note Address: 0x800E2CE0
 * @note Size: 0xAC
 */
s32 __CARDClearStatus(s32 channel) {
    BOOL err;
    u32 cmd;

    if (!EXISelect(channel, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    cmd = 0x89000000;
    err = FALSE;
    err |= !EXIImm(channel, &cmd, 1, 1, NULL);
    err |= !EXISync(channel);
    err |= !EXIDeselect(channel);

    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
}

/**
 * @note Address: 0x800E2D8C
 * @note Size: 0xA4
 */
void TimeoutHandler(OSAlarm *alarm, OSContext *context) {
    s32 channel;
    CARDControl *card;
    CARDCallback callback;
    for (channel = 0; channel < 2; channel++) {
        card = CARD(channel);
        if (alarm == &card->alarm) {
            break;
        }
    }

    if (!card->attached) {
        return;
    }

    EXISetExiCallback(channel, NULL);
    callback = card->exiCallback;
    if (callback) {
        card->exiCallback = NULL;
        callback(channel, CARD_RESULT_IOERROR);
    }
}

/**
 * @note Address: N/A (inlined into Retry/__CARDStart)
 * @note Size: 0xF8
 */
static void SetupTimeoutAlarm(CARDControl *card) {
    OSCancelAlarm(&card->alarm);
    switch (card->cmd[0]) {
    case 0xF2:
        OSSetAlarm(&card->alarm, OSMillisecondsToTicks(100), TimeoutHandler);
        break;
    case 0xF3:
        break;
    case 0xF4:
    case 0xF1:
        OSSetAlarm(&card->alarm, OSSecondsToTicks((OSTime) 2) * (card->sectorSize / 0x2000), TimeoutHandler);
        break;
    }
}

/**
 * @note Address: 0x800E2E30
 * @note Size: 0x22C
 */
static s32 Retry(s32 channel) {
    CARDControl *card;
    card = CARD(channel);

    if (!EXISelect(channel, 0, 4)) {
        EXIUnlock(channel);
        return CARD_RESULT_NOCARD;
    }

    SetupTimeoutAlarm(card);

    if (!EXIImmEx(channel, card->cmd, card->cmdlen, 1)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_RESULT_NOCARD;
    }

    if (card->cmd[0] == 0x52 && !EXIImmEx(channel, card->workArea->header.buffer, card->latency, 1)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_RESULT_NOCARD;
    }

    if (card->mode == 0xffffffff) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_RESULT_READY;
    }

    if (!EXIDma(channel, card->buffer, (s32) ((card->cmd[0] == 0x52) ? 512 : 128), card->mode, __CARDTxHandler)) {
        EXIDeselect(channel);
        EXIUnlock(channel);
        return CARD_RESULT_NOCARD;
    }

    return CARD_RESULT_READY;
}

/**
 * @note Address: 0x800E305C
 * @note Size: 0x110
 */
void UnlockedCallback(s32 channel, s32 result) {
    CARDCallback callback;
    CARDControl *card;

    card = CARD(channel);
    if (result >= 0) {
        card->unlockCallback = UnlockedCallback;
        if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
            result = CARD_RESULT_READY;
        } else {
            card->unlockCallback = NULL;
            result = Retry(channel);
        }
    }

    if (result < 0) {
        switch (card->cmd[0]) {
        case 0x52:
            callback = card->txCallback;
            if (callback) {
                card->txCallback = NULL;
                callback(channel, result);
            }

            break;
        case 0xF2:
        case 0xF4:
        case 0xF1:
            callback = card->exiCallback;
            if (callback) {
                card->exiCallback = NULL;
                callback(channel, result);
            }
            break;
        }
    }
}

/**
 * @note Address: 0x800E316C
 * @note Size: 0x1B4
 */
s32 __CARDStart(s32 channel, CARDCallback txCallback, CARDCallback exiCallback) {
    BOOL enabled;
    CARDControl *card;
    s32 result;

    enabled = OSDisableInterrupts();

    card = CARD(channel);
    if (!card->attached) {
        result = CARD_RESULT_NOCARD;
    } else {

        if (txCallback) {
            card->txCallback = txCallback;
        }
        if (exiCallback) {
            card->exiCallback = exiCallback;
        }
        card->unlockCallback = UnlockedCallback;
        if (!EXILock(channel, 0, __CARDUnlockedHandler)) {
            result = CARD_RESULT_BUSY;
        } else {
            card->unlockCallback = NULL;

            if (!EXISelect(channel, 0, 4)) {
                EXIUnlock(channel);
                result = CARD_RESULT_NOCARD;
            } else {
                SetupTimeoutAlarm(card);
                result = CARD_RESULT_READY;
            }
        }
    }

    OSRestoreInterrupts(enabled);
    return result;
}

/**
 * @note Address: 0x800E3320
 * @note Size: 0x134
 */
s32 __CARDReadSegment(s32 channel, CARDCallback callback) {
    CARDControl *card;
    s32 result;

    card = CARD(channel);
    card->cmd[0] = 0x52;
    card->cmd[1] = (u8) ((card->addr >> 17) & 0x7f);
    card->cmd[2] = (u8) ((card->addr >> 9) & 0xff);
    card->cmd[3] = (u8) ((card->addr >> 7) & 0x03);
    card->cmd[4] = (u8) (card->addr & 0x7f);
    card->cmdlen = 5;
    card->mode = 0;
    card->retry = 0;

    result = __CARDStart(channel, callback, 0);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        if (!EXIImmEx(channel, card->cmd, card->cmdlen, 1)
            || !EXIImmEx(channel, card->workArea->header.buffer, card->latency, 1)
            || !EXIDma(channel, card->buffer, 512, card->mode, __CARDTxHandler)) {
            card->txCallback = 0;
            EXIDeselect(channel);
            EXIUnlock(channel);
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
    }
    return result;
}

/**
 * @note Address: 0x800E3454
 * @note Size: 0x11C
 */
s32 __CARDWritePage(s32 channel, CARDCallback callback) {
    CARDControl *card;
    s32 result;

    card = CARD(channel);
    card->cmd[0] = 0xF2;
    card->cmd[1] = (u8) ((card->addr >> 17) & 0x7f);
    card->cmd[2] = (u8) ((card->addr >> 9) & 0xff);
    card->cmd[3] = (u8) ((card->addr >> 7) & 0x03);
    card->cmd[4] = (u8) (card->addr & 0x7f);
    card->cmdlen = 5;
    card->mode = 1;
    card->retry = 3;

    result = __CARDStart(channel, NULL, callback);
    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        if (!EXIImmEx(channel, card->cmd, card->cmdlen, 1) || !EXIDma(channel, card->buffer, 128, card->mode, __CARDTxHandler)) {
            card->exiCallback = NULL;
            EXIDeselect(channel);
            EXIUnlock(channel);
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }
    }

    return result;
}

/**
 * @note Address: 0x800E3570
 * @note Size: 0xE0
 */
s32 __CARDEraseSector(s32 channel, u32 addr, CARDCallback callback) {
    CARDControl *card;
    s32 result;

    card = CARD(channel);
    card->cmd[0] = 0xF1;
    card->cmd[1] = (u8) ((addr >> 17) & 0x7f);
    card->cmd[2] = (u8) ((addr >> 9) & 0xff);
    card->cmdlen = 3;
    card->mode = -1;
    card->retry = 3;

    result = __CARDStart(channel, NULL, callback);

    if (result == CARD_RESULT_BUSY) {
        result = CARD_RESULT_READY;
    } else if (result >= 0) {
        if (!EXIImmEx(channel, card->cmd, card->cmdlen, 1)) {
            card->exiCallback = NULL;
            result = CARD_RESULT_NOCARD;
        } else {
            result = CARD_RESULT_READY;
        }

        EXIDeselect(channel);
        EXIUnlock(channel);
    }
    return result;
}

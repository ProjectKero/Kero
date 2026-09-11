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
 * __CARDEraseSector(0xE0) + CARDInit(0xAC) sums to exactly
 * 0x800E27DC-0x800E36FC (0xF20 bytes), landing precisely on every
 * intermediate .fn boundary dtk found. __CARDGetFontEncode (0x8, the
 * byte-contiguous next function) is landed separately as
 * dolphin/card/CARDBios_800E36FC.c since it wasn't contiguous with this
 * claim's own range before CARDInit filled the gap; the rest of the real
 * file (__CARDSetDiskID through OnReset) continues in
 * dolphin/card/CARDBios_800E3704.c - see that file's own top comment. */

/* Real card-info array (size 0x110 per CARDControl) - shared .bss global,
 * still unclaimed; see dolphin/card/CARDUnlock.c's own comment for the
 * other users of this same blob. */
extern u8 lbl_8026B000[0x220];
#define CARD(channel) ((CARDControl *) (lbl_8026B000 + (channel) * 0x110))

/* Real __CARDEncode (real SDK: `static u16 __CARDEncode;`) - shared .sbss
 * word, backing storage now claimed/retyped in game/OSInternalStateGap4b.c
 * (was the first 2 bytes of that file's own catch-all lbl_8029C4A8[0x8]). */
extern u16 __CARDEncode;

/* Real __CARDVersion (`const char* __CARDVersion = "<< Dolphin SDK - CARD..
 * >>";`) - still-unclaimed .sdata word holding the version string pointer;
 * confirmed via raw DOL bytes at 0x8029BEC8 (points to the exact same
 * version string pikmin2's own __CARDVersion holds, byte-for-byte, at
 * 0x80259AD0 in this project's own .data). Kept as an extern reference to
 * the existing still-unclaimed word (not a freshly-initialized local, same
 * convention as every other not-yet-claimed .sdata/.data global in this
 * project) rather than claiming either byte range outright. */
extern const char *lbl_8029BEC8;

/* Real DSPInit (dolphin/dsp/dsp.c's own claim ends exactly at this
 * address, 0x800E1DD4 - out of this claim's own scope, still entirely
 * unclaimed; declared via the already-included <dolphin/dsp.h> - was
 * fn_800E1DD4). */

/* Real OSResetFunctionInfo struct CARDInit registers with
 * OSRegisterResetFunction (real SDK: `static OSResetFunctionInfo
 * ResetFunctionInfo = { OnReset, 127 };`) - still-unclaimed 0x10-byte
 * .data struct; confirmed via raw DOL bytes at 0x80259B18 (func=
 * 0x800E3AC4, priority=0x7F, next/prev=0), which independently confirms
 * dolphin/card/CARDBios_800E3704.c's own OnReset_800E3AC4 identity. Kept
 * as an extern reference to the existing still-unclaimed word, same
 * convention as lbl_8029BEC8 above. */
extern OSResetFunctionInfo lbl_80259B18;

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

/**
 * @note Address: 0x800E3650
 * @note Size: 0xAC
 *
 * Real SDK function, confirmed via disasm cross-check against pikmin2's
 * real CARDInit (structurally identical call sequence) - see
 * game/GameInit.c's own comment for the original identification. Renamed
 * from fn_800E3650 (real name was already in config/GKREB2/symbols.txt).
 *
 * NonMatching, 1 real instruction (4 bytes: 172 retail vs 176 ours) - a
 * genuine -O4 register-allocation tie-break, not a logic difference: every
 * field offset/branch/call argument is byte-identical. Retail computes
 * `&__CARDBlock[0]` directly into r30 (the register live across BOTH the
 * early diskID guard AND the whole channel loop that follows) via a single
 * `lis/addi` targeting r30; every source shape tried here instead computes
 * the same address into a scratch register first (r3) and then copies it
 * into r30 with an extra `addi r30,r3,0`, regardless of whether the guard
 * uses a persistent `card` local (assignment-before-if, assignment-in-if,
 * combined declaration+initializer) or literal `__CARDBlock[0]`/`[1]`
 * array-subscript syntax matching pikmin2's own real source verbatim (the
 * array form actually regresses further, to 180 bytes: the loop then also
 * fails to reuse r30 from the guard and recomputes it from scratch). Not
 * chased further this pass - a good decomp-permuter candidate.
 *
 * 2026-09-10: re-tried against a fresh side-by-side comparison with
 * pikmin2/ac-decomp's own CARDInit sources per the user's suggestion.
 * ac-decomp's CARDBios.c has a real CARDInit too, but it's from a
 * materially different SDK revision (wraps the whole body in
 * `if (!diskID0 || !diskID1)` instead of an early return, and calls
 * DSPInit() where this build calls __CARDEncode/OSRegisterVersion/
 * fn_800E1DD4 first) - not usable as a byte-shape reference here, only
 * pikmin2 is (matches this project's own established convention that
 * pikmin2, not ac-decomp/tww, is the reference for non-TRK/MSL Dolphin
 * SDK internals). Tried 2 more variants: (1) pikmin2's exact combined
 * form (drop the persistent `card` local entirely, index `CARD(0)`/
 * `CARD(1)` directly in the guard, declare a fresh `CARDControl *card`
 * inside the loop body each iteration instead of incrementing one) -
 * regressed to the same 180-byte class as the previous array-form
 * attempt (confirmed via the semantic-aligned `diff --full`, not just
 * raw fixed-offset byte counts, which cascade into dozens of apparent
 * mismatches once a single extra instruction shifts everything after
 * it - the real diff is still exactly the one instruction described
 * above). (2) `register CARDControl *card = CARD(0);` hint on the
 * original form - zero effect, byte-identical output. Reconfirmed
 * genuinely not source-fixable under this compiler; still a real
 * decomp-permuter candidate, not yet run.
 *
 * 2026-09-10: ran decomp-permuter (single-function isolated base.c,
 * `-j 20 --best-only --stop-on-zero --genetic`, real GC/1.2.5n
 * compile.sh cross-checked against build.ninja) - 147,017 iterations
 * over ~8 minutes wall clock, auto-stopped by the stall-timeout guard
 * (487s with no new best-scoring candidate past the first one). Base
 * score 115; best found was score 100 (`output-100-1`), but reading
 * its diff shows it's a BROKEN candidate, not a real improvement: it
 * hoists `new_var = card` ONCE before the loop and rewrites the loop
 * body to use `new_var` instead of `card`, while the loop header still
 * does `card++` - so `new_var` never advances and the candidate would
 * write CARD(0)'s result/threadQueue/alarm fields twice instead of
 * CARD(0) then CARD(1), silently corrupting CARD(1)'s init. Rejected,
 * not landed (same false-positive class the scorer is known to produce
 * - see kero_permuter_playbook memory). No valid candidate beat base
 * in this run; still flagged as a good candidate for a future,
 * longer/differently-seeded permuter pass, not confirmed unfixable.
 */
void CARDInit(void) {
    CARDControl *card = CARD(0);
    s32 channel;

    if (card->diskID && CARD(1)->diskID) {
        return;
    }

    __CARDEncode = OSGetFontEncode();

    OSRegisterVersion(lbl_8029BEC8);

    DSPInit();
    OSInitAlarm();

    for (channel = 0; channel < 2; channel++, card++) {
        card->result = CARD_RESULT_NOCARD;
        OSInitThreadQueue(&card->threadQueue);
        OSCreateAlarm(&card->alarm);
    }

    __CARDSetDiskID((const DVDDiskID *) OSPhysicalToCached(0));

    OSRegisterResetFunction(&lbl_80259B18);
}

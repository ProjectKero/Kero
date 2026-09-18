#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/os.h>
#include <dolphin/exi/EXIBios.h>
#include <dolphin/dsp.h>

/* Real Dolphin SDK file (dolphin/card/CARDBios.c) - a fully contiguous real
 * source-file range confirmed by cumulative size arithmetic matching every
 * single dtk-observed function-boundary address in this gap exactly, against
 * pikmin2's identically-built src/Dolphin/card/CARDBios.c (see
 * kero_pikmin2_sdk_match memory). Fused 2026-09-12 from 3 address-contiguous
 * split files (this file's own former 0x800E27DC-0x800E36FC content,
 * CARDBios_800E36FC.c, CARDBios_800E3704.c) spanning 0x800E27DC-0x800E3B14 -
 * each piece's own "not byte-contiguous with the other" comment was stale
 * once CARDInit/the rest of this range filled the gaps between them. */

/* Real card-info array, real name/type confirmed against pikmin2's own
 * src/Dolphin/card/CARDBios.c (`CARDControl __CARDBlock[2];`) - shared
 * .bss global; see dolphin/card/CARDUnlock.c's own comment for the
 * other users of this same array. */
extern CARDControl __CARDBlock[2];
#define CARD(channel) (&__CARDBlock[channel])

/* Real __CARDEncode (real SDK: `static u16 __CARDEncode;`) - shared .sbss
 * word, backing storage now claimed/retyped in game/OSInternalStateGap4b.c
 * (was the first 2 bytes of that file's own catch-all lbl_8029C4A8[0x8]). */
extern u16 __CARDEncode;

/* Real __CARDVersion (pikmin2 Dolphin/card/CARDBios.c: `const char*
 * __CARDVersion = "...";`) - confirmed via raw DOL bytes at 0x80259AD0,
 * byte-for-byte identical to pikmin2's own string (dtk auto-detected this
 * exact symbol, lbl_80259AD0, size 0x46, once this real definition
 * existed to reference it). Kept as a direct string-literal pointer
 * initializer (not a named `const char[]` array) - a named const array
 * placed the literal in .rodata instead of retail's real .data, the same
 * MWCC-placement quirk already seen with vi.c's __VIVersion/timing/taps;
 * this direct-literal form (matching pikmin2's own declaration shape
 * exactly, and already proven correct for __AIVersion/__ARVersion in this
 * same blob) lands it in .data as expected. This also produces this
 * word's own real .sdata claim (0x8029BEC8-0x8029BED0). See
 * kero_data_gap_sweep_2026_09_12 memory. */
const char *lbl_8029BEC8 = "<< Dolphin SDK - CARD\trelease build: Apr 17 2003 12:34:19 (0x2301) >>";

/* Real DSPInit (dolphin/dsp/dsp.c's own claim ends exactly at this
 * address, 0x800E1DD4 - out of this claim's own scope, still entirely
 * unclaimed; declared via the already-included <dolphin/dsp.h> - was
 * fn_800E1DD4). */

/* Real OSResetFunctionInfo struct CARDInit registers with
 * OSRegisterResetFunction (real SDK: `static OSResetFunctionInfo
 * ResetFunctionInfo = { OnReset, 127 };`) - still-unclaimed 0x10-byte
 * .data struct; confirmed via raw DOL bytes at 0x80259B18 (func=
 * 0x800E3AC4, priority=0x7F, next/prev=0), which independently confirms
 * OnReset_800E3AC4's own identity below. Kept as an extern reference to
 * the existing still-unclaimed word, same convention as lbl_8029BEC8
 * above. */
extern OSResetFunctionInfo lbl_80259B18;

static s32 Retry(s32 channel);

/**
 * @note Address: 0x800E27DC
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * No-op stub.
 */
void __CARDDefaultApiCallback(s32 channel, s32 result) {
}

/**
 * @note Address: 0x800E27E0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 */
void __CARDSyncCallback(s32 channel, s32 result) {
    OSWakeupThread(&CARD(channel)->threadQueue);
}

/**
 * @note Address: 0x800E2814
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
 *
 * EXI unlock-transfer callback: fires the card's unlockCallback with
 * CARD_RESULT_UNLOCKED or CARD_RESULT_NOCARD depending on
 * EXIProbe(channel).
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 97.33% (fuzzy)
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

/**
 * @note Address: 0x800E36FC
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK function `__CARDGetFontEncode`, already prototyped
 * in include/dolphin/card.h - returns the real __CARDEncode cached by
 * CARDInit above (storage now claimed/retyped in
 * game/OSInternalStateGap4b.c).
 */
u16 __CARDGetFontEncode(void) {
    return __CARDEncode;
}

/* Real __CARDDiskNone (include/dolphin/card.h already forward-declares it,
 * but its own real backing storage is still unclaimed - confirmed via
 * disasm to sit immediately after __CARDBlock's own 2*0x110 bytes, not as
 * an independent symbol) - computed as pointer arithmetic on this same
 * still-unclaimed blob directly inside __CARDSetDiskID below
 * (kept relative to that function's own already-live `card` base pointer
 * to match retail's real single-computation codegen), rather than a new
 * `extern DVDDiskID __CARDDiskNone;` definition. */

/* Real Dolphin SDK function `__CARDGetFatBlock` (returns card->currentFat,
 * offset 0x88) - a DIFFERENT real SDK source file (pikmin2's own
 * src/Dolphin/card/CARDBlock.c), confirmed via CARDFreeBlocks's own call
 * site (argument/field-offset match, and pikmin2's real CARDFreeBlocks
 * calls __CARDGetFatBlock the same way). Landed under its real name in
 * dolphin/card/CARDBlock.c (real header already included above, no local
 * extern needed). */

/* Real Dolphin SDK function `__CARDGetDirBlock` (returns card->currentDir,
 * offset 0x84) - another separate real SDK source file (pikmin2's own
 * src/Dolphin/card/CARDDir.c), confirmed the same way as __CARDGetFatBlock
 * above. Landed under its real name in dolphin/card/CARDDir.c (real header
 * already included above). */

/* Real Dolphin SDK function `CARDUnmount`, confirmed by OnReset_800E3AC4's
 * own 2 call sites below. Landed under its real name in
 * dolphin/card/CARDMount.c (real header already included above). */

/**
 * @note Address: 0x800E3704
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 */
void __CARDSetDiskID(const DVDDiskID *diskID) {
    CARDControl *card = CARD(0);

    card[0].diskID = diskID ? diskID : (const DVDDiskID *) ((u8 *) card + 0x220);
    card[1].diskID = diskID ? diskID : (const DVDDiskID *) ((u8 *) card + 0x220);
}

/**
 * @note Address: 0x800E373C
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK function `__CARDGetControlBlock`, already prototyped in
 * include/dolphin/card.h - previously landed generically as
 * game/AcquireResourceSlot.c's own fn_800E373C before this cluster's real
 * identity was confirmed: every field it touches matches CARDControl
 * exactly (diskID@0x10C, attached@0x00, result@0x04 against
 * CARD_RESULT_BUSY/-1, apiCallback@0xD0), and CARDFreeBlocks (0x800E3858)
 * calls it first and checks its result the same way pikmin2's real
 * CARDFreeBlocks does.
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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

    fat = __CARDGetFatBlock(card);
    dir = __CARDGetDirBlock(card);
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK `OnReset` (registered by CARDInit's own
 * OSRegisterResetFunction call above - confirmed via the real
 * OSResetFunctionInfo initializer's own func pointer, read directly from
 * the retail DOL: 0x800E3AC4). Suffixed with its own address (same
 * convention as dolphin/os/OSMemory.c's own OnReset_800D3D6C) since the
 * real SDK reuses this exact static name in multiple subsystems and
 * dolphin/os/OSAlarm.c already claims the bare `OnReset` name for its own,
 * unrelated, reset handler.
 */
BOOL OnReset_800E3AC4(BOOL f) {
    if (!f) {
        if (CARDUnmount(0) == CARD_RESULT_BUSY || CARDUnmount(1) == CARD_RESULT_BUSY) {
            return FALSE;
        }
    }
    return TRUE;
}

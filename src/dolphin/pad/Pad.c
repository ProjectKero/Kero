#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>
#include <string.h>

extern u32 Type[SI_MAX_CHAN];
extern PADStatus Origin[SI_MAX_CHAN];
extern u32 EnabledBits;
extern u32 WaitingBits;
extern u32 CheckingBits;
extern u32 PendingBits;
extern u32 BarrelBits;
extern u32 ResettingBits;
extern u32 RecalibrateBits;
/* real name/identity/value CONFIRMED via pikmin2/tww's own real source
 * (`static s32 ResettingChan = 32;` / tww's `= 0x20;`) - retail's own
 * static image at 0x8029BE8C is 0x20, exact match. Real backing storage:
 * this file's own .sdata claim now starts at 0x8029BE8C (immediately
 * after the still-unclaimed __PADVersion word below - see that global's
 * own comment, and kero_data_gap_sweep_2026_09_12 memory). */
s32 ResettingChan = 32;
/* real name/identity/value CONFIRMED via pikmin2/tww's own real source
 * (`static u32 Spec = 5;`) - retail's own static image at 0x8029BE98 is
 * 5, exact match. */
u32 Spec = 5;
/* real name/identity/value CONFIRMED via pikmin2/tww's own real source
 * (`static u32 CmdReadOrigin = 0x41 << 24;`) - retail's own static image
 * at 0x8029BEA0 is 0x41000000, exact match. This file's own .sdata claim
 * now extends to cover this word and CmdCalibrate below (0x8029BEA0-
 * 0x8029BEA8), immediately before the still-unclaimed __AIVersion word -
 * see kero_data_gap_sweep_2026_09_12 memory. */
u32 CmdReadOrigin = 0x41 << 24;
/* real name/identity/value CONFIRMED via pikmin2/tww's own real source
 * (`static u32 CmdCalibrate = 0x42 << 24;`) - retail's own static image
 * at 0x8029BEA4 is 0x42000000, exact match. */
u32 CmdCalibrate = 0x42 << 24;
/* real name/identity/value CONFIRMED via pikmin2/tww's own real source
 * (`static u32 AnalogMode = 0x00000300u;` / tww's `= 0x300;`) - retail's
 * own static image at 0x8029BE94 is 0x300, exact match. */
u32 AnalogMode = 0x300;
/* real name/identity/value CONFIRMED via pikmin2/tww's own real source
 * (`static u32 XPatchBits = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT
 * | PAD_CHAN3_BIT;`, i.e. the top 4 channel-enable bits) - retail's own
 * static image at 0x8029BE90 is 0xF0000000, exact match. */
u32 XPatchBits = 0xF0000000;
extern u8 GameChoice AT_ADDRESS(0x800030E3);
extern BOOL Initialized;
/* Real __PADVersion, pikmin2-verbatim (`const char* __PADVersion = "<<
 * Dolphin SDK - PAD\trelease build: Aug  6 2003 04:30:02 (0x2301) >>";`).
 * Backing string now landed byte-for-byte at 0x802597E0 (confirmed via
 * raw DOL bytes and this file's own .sdata pointer at 0x8029BE88) using
 * the same anonymous-pooled-literal technique that landed __DVDVersion/
 * __VIVersion's sibling strings (kero_data_gap_sweep_2026_09_12 memory) -
 * an EARLIER attempt at this same string regressed sibling globals when
 * it used a hardcoded raw-address cast instead; this is a real string
 * literal initializer, not that. */
const char *__PADVersion = "<< Dolphin SDK - PAD\trelease build: Aug  6 2003 04:30:02 (0x2301) >>";
extern u32 __PADSpec;
extern OSResetFunctionInfo ResetFunctionInfo;
extern u16 __OSWirelessPadFixMode AT_ADDRESS(0x800030E0);
void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]);
/* real initial value CONFIRMED via direct DOL byte read at 0x8029BE9C
 * (0x800DF4A4, immediately confirmed as SPEC2_MakeStatus's own real
 * address below) - matches pikmin2/tww's own `static SPECCallback
 * MakeStatus = SPEC2_MakeStatus;` exactly. */
void (*MakeStatus)(s32, PADStatus *, u32[2]) = SPEC2_MakeStatus;

/* real Kero disasm: CmdProbeDevice (a separate static array in pikmin2's
 * literal source) is NOT independently relocated here - it's addressed as
 * Type's base + a compile-time 0x40 offset, confirmed via disasm before
 * writing (not guessed) - matches the real static layout of the
 * Type/Origin/CmdProbeDevice block pikmin2 declares consecutively. Takes
 * the Type-derived base as a parameter (rather than reading the `Type`
 * global at each call site) so the base address is computed once, into a
 * callee-saved register, matching retail's own codegen shape. */
#define CmdProbeDevice(typeBase, i) (*(u32 *) ((u8 *) (typeBase) + 0x40 + (i) *4))
#define TypeBaseOrigin(typeBase, i) ((PADStatus *) ((u8 *) (typeBase) + 0x10 + (i) * sizeof(PADStatus)))

/* PADDisable (pikmin2, Address: N/A) has no real address of its own -
 * fully inlined at both its own real call sites below (PADOriginUpdateCallback,
 * PADReceiveCheckCallback), matching pikmin2's own single shared static
 * copy exactly (confirmed via disasm at both sites before writing). */
static void PADDisable(s32 chan) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();

    chanBit = PAD_CHAN0_BIT >> chan;
    SIDisablePolling(chanBit);
    EnabledBits &= ~chanBit;
    WaitingBits &= ~chanBit;
    CheckingBits &= ~chanBit;
    PendingBits &= ~chanBit;
    BarrelBits &= ~chanBit;
    OSSetWirelessID(chan, 0);

    OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800DDC7C
 * @note Size: 0x1A4
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real Dolphin/pad/Pad.c UpdateOrigin -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x1A4-byte size match) before writing.
 */
static void UpdateOrigin(s32 chan) {
    PADStatus *origin;
    u32 chanBit = PAD_CHAN0_BIT >> chan;

    origin = &Origin[chan];
    switch (AnalogMode & 0x700) {
    case 0x0:
    case 0x500:
    case 0x600:
    case 0x700:
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x100:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x200:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        break;
    case 0x300:
        break;
    case 0x400:
        break;
    }

    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->substickX -= 128;
    origin->substickY -= 128;

    if (XPatchBits & chanBit) {
        if (64 < origin->stickX && (SIGetType(chan) & 0xFFFF0000) == SI_GC_CONTROLLER) {
            origin->stickX = 0;
        }
    }
}

/**
 * @note Address: 0x800DDEE4
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real Dolphin/pad/Pad.c PADOriginUpdateCallback -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0xCC-byte size match) before writing.
 */
void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context) {
    if (!(EnabledBits & (PAD_CHAN0_BIT >> chan))) {
        return;
    }

    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
        UpdateOrigin(chan);
    }

    if (error & SI_ERROR_NO_RESPONSE) {
        PADDisable(chan);
    }
}

/* PADEnable (pikmin2, Address: N/A) has no real address of its own -
 * fully inlined at every real call site below (PADProbeCallback,
 * PADTypeAndStatusCallback), matching pikmin2's own single shared static
 * copy exactly. */
static void PADEnable(s32 chan) {
    u32 cmd;
    u32 chanBit;
    u32 data[2];

    chanBit = PAD_CHAN0_BIT >> chan;
    EnabledBits |= chanBit;
    SIGetResponse(chan, data);
    cmd = (0x40 << 16) | AnalogMode;
    SISetCommand(chan, cmd);
    SIEnablePolling(EnabledBits);
}

/* DoReset (pikmin2, Address: N/A) has no real address of its own here -
 * fully inlined, matching pikmin2's own no-arg static copy. PADReset's own
 * call site below shares this exact same copy too. */
static void DoReset(void) {
    u32 chanBit;

    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan == 32) {
        return;
    }

    chanBit = PAD_CHAN0_BIT >> ResettingChan;
    ResettingBits &= ~chanBit;

    memset(&Origin[ResettingChan], 0, sizeof(PADStatus));
    SIGetTypeAsync(ResettingChan, (SITypeAndStatusCallback) PADTypeAndStatusCallback);
}

/**
 * @note Address: 0x800DDFB0
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK function (pikmin2's own static PADProbeCallback,
 * 0x800F3874).
 */
void PADProbeCallback(s32 chan, u32 error, OSContext *context) {
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
        PADEnable(ResettingChan);
        WaitingBits |= PAD_CHAN0_BIT >> ResettingChan;
    }
    DoReset();
}

/**
 * @note Address: 0x800DDE20
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real Dolphin/pad/Pad.c PADOriginCallback -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0xC4-byte size match) before writing.
 */
static void PADOriginCallback(s32 chan, u32 error, OSContext *context) {
    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION))) {
        UpdateOrigin(ResettingChan);
        PADEnable(ResettingChan);
    }
    DoReset();
}

/* DoResetTypeBase (pikmin2's own DoReset, Address: N/A) has no real
 * address of its own either - fully inlined at all 4 call sites in
 * PADTypeAndStatusCallback below (same real fully-static-local-inlining
 * pikmin2 gave it too). Takes typeBase explicitly (unlike pikmin2's own
 * no-arg DoReset/this file's own plain DoReset above) because every one
 * of its 4 inlined call sites addresses its `&Origin[ResettingChan]`
 * memset target chained off the caller's already-cached Type-base
 * register (see the CmdProbeDevice/TypeBaseOrigin macro comment) -
 * disasm-confirmed before writing. Named differently from the plain
 * DoReset above purely because C has no overloading - both are pikmin2's
 * own single `DoReset`, just specialized per real call-site register
 * pressure the same way retail's own -O4 output is. */
static void DoResetTypeBase(u32 *typeBase) {
    u32 chanBit;

    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan == 32) {
        return;
    }

    chanBit = PAD_CHAN0_BIT >> ResettingChan;
    ResettingBits &= ~chanBit;

    memset(TypeBaseOrigin(typeBase, ResettingChan), 0, sizeof(PADStatus));
    SIGetTypeAsync(ResettingChan, (SITypeAndStatusCallback) PADTypeAndStatusCallback);
}

/**
 * @note Address: 0x800DE088
 * @note Size: 0x32C
 * @note Match: 80.07% (fuzzy)
 *
 * Direct port of pikmin2's real Dolphin/pad/Pad.c PADTypeAndStatusCallback -
 * confirmed via disasm cross-check against pikmin2's own source before
 * writing: every branch condition, mask, callee, and global reference
 * (including the Type/Origin/CmdProbeDevice-base chaining documented
 * above) matches retail instruction-for-instruction.
 *
 * NonMatching: 812 retail bytes vs this compile's 816 (one extra 4-byte
 * instruction - raw_bytes_match, not eyeballed). The genuine structural
 * fixes (typeBase/resettingChan caching into callee-saved registers,
 * chaining Origin/CmdProbeDevice off typeBase instead of their own
 * relocations - all disasm-confirmed real retail behavior, see the
 * comments above) closed this from an initial 836 bytes/totally desynced
 * down to this single extra instruction, which retail's disasm shows
 * appears once very early (every branch target from partway through the
 * function on is retail's own target address + 4, a constant offset, with
 * no further drift - i.e. exactly one instruction, not a repeating
 * per-branch pattern). Tried: swapping resettingChan's declaration/
 * assignment order and position relative to typeBase and chanBit (4
 * variants), computing chanBit from the raw `ResettingChan` global instead
 * of the cached local, dropping the resettingChan local entirely (reverts
 * to reloading ResettingChan from memory after every call - regresses back
 * to 836 bytes, confirming the cache IS needed and IS working), and
 * reassociating the TypeBaseOrigin macro's pointer arithmetic to match
 * retail's own add-then-addi instruction order - none changed the 816-byte
 * result. A real, small, honestly-unresolved register-scheduling
 * residual, not a logic gap (confirmed no DIFF_INSERT/DELETE affecting
 * control flow or any operand value, only this one extra move-type
 * instruction) - left for a future decomp-permuter pass rather than
 * declared a "confirmed plateau" without one.
 */
void PADTypeAndStatusCallback(s32 chan, u32 type) {
    /* real disasm: retail materializes these 2 callee-saved values, in
     * this order, right after the prologue, before anything else -
     * declared first here to match (see each one's own comment below for
     * why the value itself needs caching at all). */
    /* Type's own base address, computed unconditionally - same real
     * caching pattern this file's own PADInit already found and
     * documents for this exact global. A plain `Type[ResettingChan]`/
     * `CmdProbeDevice(Type, ...)` reference below (2 separate accesses)
     * let MWCC recompute the address twice instead of caching it once
     * into a register the way retail does. */
    u32 *typeBase = Type;
    /* the `ResettingChan` global, read exactly once, kept live across
     * every later SITransfer/memset/SIGetTypeAsync/PADEnable call in this
     * function (real reads: 0 after the first) - a plain `ResettingChan`
     * global reference at each of this function's later use sites
     * (matching pikmin2's own literal source, which does exactly that)
     * instead let MWCC reload it from memory after every intervening call,
     * since a value cached in a volatile register can't survive a call.
     * Every later reference below now goes through this local instead
     * (except inside the inlined DoResetTypeBase() calls, which legitimately
     * reassign the real `ResettingChan` global for the NEXT reset cycle
     * and read it back themselves - untouched). */
    s32 resettingChan;
    u32 chanBit;
    u32 recalibrate;
    BOOL rc = TRUE;
    u32 error;

    chanBit     = PAD_CHAN0_BIT >> ResettingChan;
    resettingChan = ResettingChan;
    error       = type & 0xFF;
    recalibrate = RecalibrateBits & chanBit;
    RecalibrateBits &= ~chanBit;

    if (error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)) {
        DoResetTypeBase(typeBase);
        return;
    }

    type &= ~0xFF;

    typeBase[resettingChan] = type;

    if ((type & SI_TYPE_MASK) != SI_TYPE_GC || !(type & SI_GC_STANDARD)) {
        DoResetTypeBase(typeBase);
        return;
    }

    if (Spec < PAD_SPEC_2) {
        PADEnable(resettingChan);
        DoResetTypeBase(typeBase);
        return;
    }

    if (!(type & SI_GC_WIRELESS) || (type & SI_WIRELESS_IR)) {
        if (recalibrate) {
            rc = SITransfer(resettingChan, &CmdCalibrate, 3, TypeBaseOrigin(typeBase, resettingChan), 10, (SICallback) PADOriginCallback, 0);
        } else {
            rc = SITransfer(resettingChan, &CmdReadOrigin, 1, TypeBaseOrigin(typeBase, resettingChan), 10, (SICallback) PADOriginCallback, 0);
        }
    } else if ((type & SI_WIRELESS_FIX_ID) && (type & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT && !(type & SI_WIRELESS_LITE)) {
        if (type & SI_WIRELESS_RECEIVED) {
            rc = SITransfer(resettingChan, &CmdReadOrigin, 1, TypeBaseOrigin(typeBase, resettingChan), 10, (SICallback) PADOriginCallback, 0);
        } else {
            rc = SITransfer(resettingChan, &CmdProbeDevice(typeBase, resettingChan), 3, TypeBaseOrigin(typeBase, resettingChan), 8, (SICallback) PADProbeCallback, 0);
        }
    }
    if (!rc) {
        PendingBits |= chanBit;
        DoResetTypeBase(typeBase);
        return;
    }
}

/**
 * @note Address: 0x800DE3B4
 * @note Size: 0x140
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real Dolphin/pad/Pad.c PADReceiveCheckCallback -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x140-byte size match) before writing.
 */
void PADReceiveCheckCallback(s32 chan, u32 type) {
    u32 error;
    u32 chanBit;

    chanBit = PAD_CHAN0_BIT >> chan;
    if (!(EnabledBits & chanBit)) {
        return;
    }

    error = type & 0xFF;
    type &= ~0xFF;

    WaitingBits &= ~chanBit;
    CheckingBits &= ~chanBit;

    if (!(error & (SI_ERROR_UNDER_RUN | SI_ERROR_OVER_RUN | SI_ERROR_NO_RESPONSE | SI_ERROR_COLLISION)) && (type & SI_GC_WIRELESS)
        && (type & SI_WIRELESS_FIX_ID) && (type & SI_WIRELESS_RECEIVED) && !(type & SI_WIRELESS_IR)
        && (type & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT && !(type & SI_WIRELESS_LITE)) {
        SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10, (SICallback) PADOriginUpdateCallback, 0);
    } else {
        PADDisable(chan);
    }
}

/**
 * @note Address: 0x800DE4F4
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 */
BOOL PADReset(u32 mask) {
    BOOL enabled;
    u32 diableBits;

    enabled = OSDisableInterrupts();

    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    diableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    BarrelBits &= ~mask;

    if (Spec == PAD_SPEC_4) {
        RecalibrateBits |= mask;
    }

    SIDisablePolling(diableBits);

    if (ResettingChan == 32) {
        DoReset();
    }
    OSRestoreInterrupts(enabled);
    return TRUE;
}

/**
 * @note Address: 0x800DE604
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real Dolphin/pad/Pad.c PADRecalibrate -
 * confirmed via disasm cross-check against pikmin2's own source before
 * writing (same shape as PADReset above, but gates RecalibrateBits on
 * `GameChoice & 0x40` instead of `Spec == PAD_SPEC_4` - a real
 * difference already present in pikmin2's own source, not
 * Kero-specific).
 *
 * `#pragma auto_inline off` (below)/`reset` (after the closing brace) wraps
 * this function to stop MWCC's -O4 auto-inliner from pulling its whole body
 * into PADOnReset's own tail-position call to it, now that they share a TU
 * (see PADOnReset's own comment for the full story). Deliberately NOT
 * `#pragma dont_inline` (the fix used for the analogous PADReset case on
 * PADInit/PADRead below): `dont_inline` disables ALL auto-inline decisions
 * touching the wrapped span, including this function's OWN required
 * internal inlining of DoReset just below (confirmed via direct test - the
 * exact same failure mode documented for PADReset) - `auto_inline off` is a
 * separate, more surgical MWCC pragma (found via the compiler binary's own
 * string table alongside `dont_inline`/`always_inline`) that only suppresses
 * this function being inlined INTO other callers, leaving its own internal
 * auto-inlining of DoReset untouched. Confirmed via direct rebuild:
 * PADRecalibrate stays TRUE 276/276 bytes (DoReset still folded in) AND
 * PADOnReset drops from 420 back to its correct 188 bytes.
 */
#pragma auto_inline off
BOOL PADRecalibrate(u32 mask) {
    BOOL enabled;
    u32 disableBits;

    enabled = OSDisableInterrupts();

    mask |= PendingBits;
    PendingBits = 0;
    mask &= ~(WaitingBits | CheckingBits);
    ResettingBits |= mask;
    disableBits = ResettingBits & EnabledBits;
    EnabledBits &= ~mask;
    BarrelBits &= ~mask;

    if (!(GameChoice & 0x40)) {
        RecalibrateBits |= mask;
    }

    SIDisablePolling(disableBits);
    if (ResettingChan == 32) {
        DoReset();
    }
    OSRestoreInterrupts(enabled);
    return TRUE;
}
#pragma auto_inline reset

/**
 * @note Address: 0x800DE718
 * @note Size: 0x150
 * @note Match: 100% (fuzzy)
 *
 * CmdProbeDevice's static layout is covered by the macro comment above
 * (the loop is -O4-unrolled since SI_MAX_CHAN is a compile-time constant).
 *
 * `#pragma dont_inline` wraps this function and PADRead below: once fused
 * into the same TU as PADReset, MWCC's -O4 auto-inliner otherwise inlines
 * PADReset's whole body into both of their calls to it (confirmed via the
 * pre-fusion standalone compile, where PADReset genuinely stays a real
 * out-of-line `bl` target in both) - a real same-TU-fusion inlining
 * regression, not present in pikmin2/tww's own real Pad.c (their PADReset
 * carries real ASSERTMSG calls that apparently keep it just large enough
 * to avoid this heuristic; Kero's NDEBUG-stripped build doesn't have that
 * natural size floor). Wrapping the CALLERS rather than PADReset itself
 * matters: wrapping PADReset directly also suppressed its own required
 * internal inlining of DoReset (confirmed via a direct test - dont_inline
 * disables the auto-inliner for the whole wrapped region, not just
 * "this function is non-inlinable at outside call sites"), regressing
 * PADReset itself from 272 to 192 bytes.
 */
#pragma dont_inline on
BOOL PADInit(void) {
    s32 chan;
    u32 *type = Type;
    if (Initialized) {
        return TRUE;
    }

    OSRegisterVersion(__PADVersion);

    if (__PADSpec) {
        PADSetSpec(__PADSpec);
    }

    Initialized = TRUE;

    if (__PADFixBits != 0) {
        OSTime time = OSGetTime();
        __OSWirelessPadFixMode
            = (u16)((((time) & 0xffff) + ((time >> 16) & 0xffff) + ((time >> 32) & 0xffff) + ((time >> 48) & 0xffff)) & 0x3fffu);
        RecalibrateBits = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
    }

    for (chan = 0; chan < SI_MAX_CHAN; ++chan) {
        CmdProbeDevice(type, chan) = (0x4D << 24) | (chan << 22) | ((__OSWirelessPadFixMode & 0x3fffu) << 8);
    }

    SIRefreshSamplingRate();
    OSRegisterResetFunction(&ResetFunctionInfo);
    return PADReset(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
}

/**
 * Direct port of the real Dolphin SDK PADRead (verbatim structural match to
 * tww's own real src/dolphin/pad/Pad.c PADRead - confirmed via m2c before
 * writing, not hand-disasm). PADDisable is inlined here (matches tww's own
 * -O4 inlining of it into this one caller) rather than landed as its own
 * function; Kero's own build additionally clears BarrelBits inside it,
 * unlike tww's reference PADDisable (confirmed via disasm).
 *
 * RECHECKED 2026-09-10: previously 178/1044 raw_bytes_match words differed
 * (57/193 mismatched instructions) from one genuine extra instruction -
 * retail computes `chanBit = PAD_CHAN0_BIT >> chan` directly into its
 * long-lived register, but this compile computed it into a scratch
 * register first and then copied it, cascading into a whole-function
 * register renumbering downstream. Closed via a dedicated decomp-permuter
 * run (genetic mode, ~269,000 iterations, `-j 16 --stop-on-zero`): down to
 * 5/1044 words (prologue/epilogue only - every real instruction body-wide
 * now matches retail). The fix is 2 stacked, permuter-found artificial
 * perturbations with no confirmed basis in retail's real source (flagged
 * per this project's own "semantically-empty perturbation" precedent):
 * merging `disableEnabled`/`chanBit` into one `BOOL slot[2]` array, and
 * adding a 2nd, redundant `chanBitAlias` copy of `chanBit` used at 3 of
 * the 6 masking sites in the inlined PADDisable block (which specific
 * sites use which name is itself part of the perturbation, not
 * meaningful). Manually re-verified real logic is unchanged (every
 * operation/callee/mask is identical, just renamed/duplicated) before
 * landing.
 *
 * Remaining diffs are a pure stack-frame-size mismatch: this compile's
 * frame is 8 bytes larger (0x48 vs retail's 0x40) from the extra locals'
 * stack-alignment rounding, not a register-numbering issue. Tried
 * collapsing back to just the `slot[2]` array without `chanBitAlias`
 * (regressed to 9 diffs) and dropping the array in favor of 2 loose
 * scalars plus `chanBitAlias` (regressed to 176 diffs, back to the
 * original register-renumbering cascade) - both worse than the landed
 * combination. The permuter's own full search (269k+ iterations) never
 * found a variant closing this last 8-byte gap either.
 *
 * UPDATE 2026-09-12 (post-Pad.c fusion): was 5/1044 words (prologue/
 * epilogue only) in isolation; now 9, with a few scattered into the body -
 * the `#pragma dont_inline` this file needed on PADInit/this function
 * (see PADInit's own comment) to stop PADReset from being wrongly inlined
 * shifts -O4's register allocation slightly for both wrapped functions.
 * Not chased further this pass - a real, small, further residual from a
 * net-positive structural fix, not a new independent bug.
 */
u32 PADRead(PADStatus *status) {
    BOOL enabled;
    /* [0] = disableEnabled (inlined-PADDisable's own OSDisableInterrupts
     * result), [1] = chanBit - a permuter-found artificial 2-slot array
     * merge (see this function's own doc comment for why). */
    BOOL slot[2];
    s32 chan;
    u32 data[2];
    /* A 2nd, redundant copy of chanBit - also permuter-found, no
     * confirmed basis in retail's real source (see doc comment). */
    BOOL chanBitAlias;
    u32 sr;
    u32 motor;

    enabled = OSDisableInterrupts();
    motor = 0;

    for (chan = 0; chan < SI_MAX_CHAN; chan++, status++) {
        slot[1] = PAD_CHAN0_BIT >> chan;

        if (PendingBits & slot[1]) {
            PADReset(0);
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, 0xA);
        } else if ((ResettingBits & slot[1]) || ResettingChan == chan) {
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, 0xA);
        } else if (!(EnabledBits & slot[1])) {
            status->err = PAD_ERR_NO_CONTROLLER;
            memset(status, 0, 0xA);
        } else {
            chanBitAlias = slot[1];
            if (SIIsChanBusy(chan)) {
                status->err = PAD_ERR_TRANSFER;
                memset(status, 0, 0xA);
            } else {
                sr = SIGetStatus(chan);
                if (sr & SI_ERROR_NO_RESPONSE) {
                    SIGetResponse(chan, data);

                    if (WaitingBits & slot[1]) {
                        status->err = PAD_ERR_NONE;
                        memset(status, 0, 0xA);

                        if (!(CheckingBits & chanBitAlias)) {
                            CheckingBits |= chanBitAlias;
                            SIGetTypeAsync(chan, PADReceiveCheckCallback);
                        }
                    } else {
                        /* PADDisable(chan), inlined - Kero's own real build
                         * also clears BarrelBits here, unlike tww's
                         * reference PADDisable (confirmed via disasm, not a
                         * guess). */
                        slot[0] = OSDisableInterrupts();
                        SIDisablePolling(slot[1]);
                        EnabledBits &= ~chanBitAlias;
                        WaitingBits &= ~slot[1];
                        CheckingBits &= ~chanBitAlias;
                        PendingBits &= ~chanBitAlias;
                        BarrelBits &= ~slot[1];
                        OSSetWirelessID(chan, 0);
                        OSRestoreInterrupts(slot[0]);

                        status->err = PAD_ERR_NO_CONTROLLER;
                        memset(status, 0, 0xA);
                    }
                } else {
                    if (!(SIGetType(chan) & SI_GC_NOMOTOR)) {
                        motor |= slot[1];
                    }

                    if (!SIGetResponse(chan, data)) {
                        status->err = PAD_ERR_TRANSFER;
                        memset(status, 0, 0xA);
                    } else if (data[0] & 0x80000000) {
                        status->err = PAD_ERR_TRANSFER;
                        memset(status, 0, 0xA);
                    } else {
                        MakeStatus(chan, status, data);

                        if (status->button & 0x2000) {
                            status->err = PAD_ERR_TRANSFER;
                            memset(status, 0, 0xA);
                            SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10, PADOriginUpdateCallback, 0);
                        } else {
                            status->err = PAD_ERR_NONE;
                            status->button &= ~0x0080;
                        }
                    }
                }
            }
        }
    }

    OSRestoreInterrupts(enabled);
    return motor;
}
#pragma dont_inline reset

/**
 * @note Address: 0x800DEB68
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK function (dolphin/pad/Pad.c), confirmed against
 * pikmin2's own PADControlAllMotors (same SDK build). Kero-specific: adds
 * the same `GameChoice & 0x20` override PADControlMotor's own comment
 * already documents (pikmin2's own real source doesn't have this check in
 * PADControlAllMotors, only in PADControlMotor - Kero's retail SDK build
 * applies it to both).
 */
void PADControlAllMotors(u32 *commandArray) {
    BOOL enabled;
    s32 chan;
    u32 command;
    BOOL commit;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    commit = FALSE;
    for (chan = 0; chan < SI_MAX_CHAN; chan++, commandArray++) {
        chanBit = PAD_CHAN0_BIT >> chan;
        if ((EnabledBits & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
            command = *commandArray;
            if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD) {
                command = PAD_MOTOR_STOP;
            }
            if (GameChoice & 0x20) {
                command = PAD_MOTOR_STOP;
            }
            SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
            commit = TRUE;
        }
    }
    if (commit) {
        SITransferCommands();
    }
    OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800DEC34
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK function (dolphin/pad/Pad.c), verbatim port confirmed
 * against pikmin2's own PADControlMotor (same SDK build). Kero-specific:
 * this exact function is called via the PADStartMotor/PADStopMotorHard/
 * PADStopMotor macros (include/dolphin/pad.h).
 *
 * TRUE 100% via raw_bytes_match (m2c's own first-cut, unmodified, was
 * already correct - only needed real names for 3 previously-anonymous
 * globals: EnabledBits/Spec already existed as externs elsewhere in
 * this project's dolphin/pad cluster; AnalogMode (was lbl_8029BE94, an
 * unclaimed .sdata float this project hadn't named yet - real value
 * 0x300 matches pikmin2's own static initializer exactly) renamed via
 * symbols.txt).
 */
void PADControlMotor(s32 chan, u32 command) {
    BOOL enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = PAD_CHAN0_BIT >> chan;
    if ((EnabledBits & chanBit) && !(SIGetType(chan) & SI_GC_NOMOTOR)) {
        if (Spec < PAD_SPEC_2 && command == PAD_MOTOR_STOP_HARD) {
            command = PAD_MOTOR_STOP;
        }
        if (GameChoice & 0x20) {
            command = PAD_MOTOR_STOP;
        }
        SISetCommand(chan, (0x40 << 16) | AnalogMode | (command & (0x00000001 | 0x00000002)));
        SITransferCommands();
    }
    OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800DECEC
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real Dolphin/pad/Pad.c PADSetSpec.
 */
void PADSetSpec(u32 spec) {
    __PADSpec = 0;
    switch (spec) {
    case PAD_SPEC_0:
        MakeStatus = SPEC0_MakeStatus;
        break;
    case PAD_SPEC_1:
        MakeStatus = SPEC1_MakeStatus;
        break;
    case PAD_SPEC_2:
    case PAD_SPEC_3:
    case PAD_SPEC_4:
    case PAD_SPEC_5:
        MakeStatus = SPEC2_MakeStatus;
        break;
    }
    Spec = spec;
}

/**
 * Direct port of pikmin2's real Dolphin/pad/Pad.c SPEC0_MakeStatus -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x174-byte size match) before writing. Real per-controller-"spec" status
 * decode used when PADSetSpec() selects PAD_SPEC_0.
 */
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0008) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0001) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_START : 0;
    status->stickX       = (s8)(data[1] >> 16);
    status->stickY       = (s8)(data[1] >> 24);
    status->substickX    = (s8)(data[1]);
    status->substickY    = (s8)(data[1] >> 8);
    status->triggerLeft  = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA      = 0;
    status->analogB      = 0;
    if (170 <= status->triggerLeft) {
        status->button |= PAD_TRIGGER_L;
    }
    if (170 <= status->triggerRight) {
        status->button |= PAD_TRIGGER_R;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

/**
 * Direct port of pikmin2's real Dolphin/pad/Pad.c SPEC1_MakeStatus -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x174-byte size match) before writing.
 */
void SPEC1_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 0x0080) ? PAD_BUTTON_A : 0;
    status->button |= ((data[0] >> 16) & 0x0100) ? PAD_BUTTON_B : 0;
    status->button |= ((data[0] >> 16) & 0x0020) ? PAD_BUTTON_X : 0;
    status->button |= ((data[0] >> 16) & 0x0010) ? PAD_BUTTON_Y : 0;
    status->button |= ((data[0] >> 16) & 0x0200) ? PAD_BUTTON_START : 0;

    status->stickX    = (s8)(data[1] >> 16);
    status->stickY    = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);

    status->triggerLeft  = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];

    status->analogA = 0;
    status->analogB = 0;

    if (170 <= status->triggerLeft) {
        status->button |= PAD_TRIGGER_L;
    }
    if (170 <= status->triggerRight) {
        status->button |= PAD_TRIGGER_R;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

/* ClampS8/ClampU8 (pikmin2, both Address: N/A) have no real address of
 * their own in pikmin2's own build either - already fully inlined there at
 * every call site despite being used 4x/2x respectively from the same
 * caller (SPEC2_MakeStatus below); same real inlining confirmed via disasm
 * here before writing (no out-of-line bl to either, the clamp logic is
 * repeated inline 6 times in a row). */
static s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min) {
            var = min;
        }
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var) {
            var = max;
        }
    }
    return var -= org;
}

static u8 ClampU8(u8 var, u8 org) {
    if (var < org) {
        var = org;
    }
    return var -= org;
}

/**
 * Direct port of pikmin2's real Dolphin/pad/Pad.c SPEC2_MakeStatus -
 * confirmed via disasm cross-check against pikmin2's own source (exact
 * 0x470-byte size match, every branch/field/global reference disasm-
 * verified) before writing. Real per-controller-"spec" status decode used
 * when PADSetSpec() selects PAD_SPEC_2/3/4/5 (the default), i.e. the
 * normal GC-controller/WaveBird decode path.
 */
void SPEC2_MakeStatus(s32 chan, PADStatus *status, u32 data[2]) {
    PADStatus *origin;
    u32 type;

    status->button = (u16)((data[0] >> 16) & PAD_ALL);
    status->stickX = (s8)(data[0] >> 8);
    status->stickY = (s8)(data[0]);

    switch (AnalogMode & 0x00000700) {
    case 0x00000000:
    case 0x00000500:
    case 0x00000600:
    case 0x00000700:
        status->substickX    = (s8)(data[1] >> 24);
        status->substickY    = (s8)(data[1] >> 16);
        status->triggerLeft  = (u8)(((data[1] >> 12) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 8) & 0x0f) << 4);
        status->analogA      = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB      = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000100:
        status->substickX    = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY    = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft  = (u8)(data[1] >> 16);
        status->triggerRight = (u8)(data[1] >> 8);
        status->analogA      = (u8)(((data[1] >> 4) & 0x0f) << 4);
        status->analogB      = (u8)(((data[1] >> 0) & 0x0f) << 4);
        break;
    case 0x00000200:
        status->substickX    = (s8)(((data[1] >> 28) & 0x0f) << 4);
        status->substickY    = (s8)(((data[1] >> 24) & 0x0f) << 4);
        status->triggerLeft  = (u8)(((data[1] >> 20) & 0x0f) << 4);
        status->triggerRight = (u8)(((data[1] >> 16) & 0x0f) << 4);
        status->analogA      = (u8)(data[1] >> 8);
        status->analogB      = (u8)(data[1] >> 0);
        break;
    case 0x00000300:
        status->substickX    = (s8)(data[1] >> 24);
        status->substickY    = (s8)(data[1] >> 16);
        status->triggerLeft  = (u8)(data[1] >> 8);
        status->triggerRight = (u8)(data[1] >> 0);
        status->analogA      = 0;
        status->analogB      = 0;
        break;
    case 0x00000400:
        status->substickX    = (s8)(data[1] >> 24);
        status->substickY    = (s8)(data[1] >> 16);
        status->triggerLeft  = 0;
        status->triggerRight = 0;
        status->analogA      = (u8)(data[1] >> 8);
        status->analogB      = (u8)(data[1] >> 0);
        break;
    }

    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;

    type = Type[chan];

    if (((Type[chan] & 0xffff0000) == SI_GC_CONTROLLER) && ((status->button & 0x80) ^ 0x80)) {
        BarrelBits |= (PAD_CHAN0_BIT >> chan);
        status->stickX    = 0;
        status->stickY    = 0;
        status->substickX = 0;
        status->substickY = 0;
        return;
    } else {
        BarrelBits &= ~(PAD_CHAN0_BIT >> chan);
    }

    origin               = &Origin[chan];
    status->stickX       = ClampS8(status->stickX, origin->stickX);
    status->stickY       = ClampS8(status->stickY, origin->stickY);
    status->substickX    = ClampS8(status->substickX, origin->substickX);
    status->substickY    = ClampS8(status->substickY, origin->substickY);
    status->triggerLeft  = ClampU8(status->triggerLeft, origin->triggerLeft);
    status->triggerRight = ClampU8(status->triggerRight, origin->triggerRight);
}

static PADSamplingCallback SamplingCallback;

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x64
 *
 * Real Dolphin SDK function (dolphin/pad/Pad.c), inlined into PADOnReset
 * below (no standalone address in pikmin2 either).
 */
BOOL PADSync(void) {
    return ResettingBits == 0 && ResettingChan == 32 && !SIBusy();
}

static void SamplingHandler(__OSInterrupt interrupt, OSContext *context);

/**
 * @note Address: 0x800DF4A4
 * @note Size: 0xBC
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real static `OnReset` (renamed `PADOnReset`
 * here - `OnReset` collides with a real, unrelated OSAlarm.c function of
 * the same name) - confirmed via disasm cross-check against pikmin2's own
 * source (exact 0xBC-byte size match, same `PADSync` inlining and
 * `PAD_CHAN0_BIT|PAD_CHAN1_BIT|PAD_CHAN2_BIT|PAD_CHAN3_BIT` ==
 * 0xF0000000 literal). Kept as a real global function (not `static`
 * like pikmin2's own source) since Kero's own retail ResetFunctionInfo
 * table (a data blob in a different translation unit) takes its
 * address directly by name.
 *
 * REGRESSED then RE-FIXED by the 2026-09-12 Pad.c fusion: briefly 420 bytes
 * (46 real diffs) - MWCC's -O4 auto-inliner wrongly inlined PADRecalibrate's
 * whole body into this function's own tail-position call to it, once they
 * shared a TU (matching the PADReset-into-PADInit/PADRead issue documented
 * on PADInit, but NOT fixable the same way here): wrapping PADRecalibrate
 * itself with `#pragma dont_inline` fixed this call site but broke
 * PADRecalibrate's OWN required internal inlining of DoReset (confirmed via
 * direct test, same mechanism as PADReset); wrapping PADOnReset itself
 * analogously broke ITS OWN required internal inlining of PADSync above. A
 * mid-statement `#pragma dont_inline on/reset` pair around just the
 * `PADRecalibrate(...)` call site had no effect either - `dont_inline`
 * applies per function definition, not per statement.
 *
 * Real fix: `#pragma auto_inline off`/`reset` (a separate, more surgical
 * MWCC pragma than `dont_inline` - see PADRecalibrate's own comment) wraps
 * PADRecalibrate's definition instead. Back to TRUE 188/188 bytes, same
 * size and same instructions as retail, with neither side effect: this
 * function's own PADSync inlining is untouched (auto_inline's scope is the
 * wrapped function only), and PADRecalibrate's own DoReset stays inlined
 * (auto_inline only suppresses OTHER callers from pulling this function's
 * body in, unlike dont_inline's blanket "no auto-inline touching this
 * region" behavior). The only remaining `raw_bytes_match` hits (4, all
 * `relocation differs`) are the same pre-existing cosmetic class already on
 * PADSetSamplingCallback/SamplingHandler in this exact file: retail's own
 * `SamplingCallback`/this function's own static `recalibrated` local
 * currently only have anonymous `lbl_8029C3F0`/`lbl_8029C3F4` names in
 * symbols.txt (real address confirmed identical both sides, resolved by
 * hand: same .sbss offset, same size) - not a new gap and not something
 * this fix could introduce or close, since those 2 bytes are currently
 * claimed by the unrelated `src/game/OSInternalStateGap4b.c` gap-filler TU
 * (a real name-recovery/file-split task of its own, out of scope here).
 */
BOOL PADOnReset(BOOL f) {
    static BOOL recalibrated = FALSE;
    BOOL sync;

    if (SamplingCallback) {
        PADSetSamplingCallback(NULL);
    }

    if (!f) {
        sync = PADSync();
        if (!recalibrated && sync) {
            recalibrated = PADRecalibrate(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
            return FALSE;
        }
        return sync;
    } else {
        recalibrated = FALSE;
    }

    return TRUE;
}

/**
 * @note Address: 0x800DF560
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real static SamplingHandler - confirmed via
 * disasm cross-check against pikmin2's own source (exact 0x60-byte
 * size match).
 */
static void SamplingHandler(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;

    if (SamplingCallback) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        SamplingCallback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

/**
 * @note Address: 0x800DF5C0
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real PADSetSamplingCallback - confirmed via
 * disasm cross-check against pikmin2's own source (exact 0x54-byte
 * size match).
 */
PADSamplingCallback PADSetSamplingCallback(PADSamplingCallback callback) {
    PADSamplingCallback prev;

    prev = SamplingCallback;
    SamplingCallback = callback;
    if (callback) {
        SIRegisterPollingHandler(SamplingHandler);
    } else {
        SIUnregisterPollingHandler(SamplingHandler);
    }

    return prev;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/pad/Pad.c) */
BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = (GameChoice & 0x40) ? TRUE : FALSE;
    GameChoice &= ~0x40;
    if (disable) {
        GameChoice |= 0x40;
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

typedef struct PADClampRegion {
    u8 minTrigger;
    u8 maxTrigger;
    s8 minStick;
    s8 maxStick;
    s8 xyStick;
    s8 minSubstick;
    s8 maxSubstick;
    s8 xySubstick;
    s8 radStick;
    s8 radSubstick;
} PADClampRegion;

/* real SDK constant table, byte-verified against pikmin2's real
 * Padclamp.c ClampRegion (exact SDK build match, see
 * kero_pikmin2_sdk_match memory) - raw bytes at this address are
 * 1E B4 0F 48 28 0F 3B 1F 38 2C, matching {30,180,15,72,40,15,59,31,56,44}
 * field-for-field. */
static const PADClampRegion ClampRegion = {
    30, 180,
    15, 72, 40,
    15, 59, 31,
    56, 44,
};

/**
 * TRUE 100% (raw_bytes_match, 0/50 diffs) - direct port of pikmin2's real
 * Padclamp.c ClampStick, the classic elliptical dead-zone stick clamp
 * (sign-extract, per-axis dead-zone subtract, then cross-multiply scale
 * toward the xy/max ellipse). Was 96.4%/56 raw diffs despite being a
 * verbatim logic port - the previous "Matching" status on this file was
 * WRONG (raw_bytes_match had never actually been checked; see
 * kero_agent_false_matching_claims_incident memory). Root cause: pikmin2's
 * real source declares every local `int`, not `s32` - this project's
 * `s32`-everywhere convention flipped MWCC's -O4 register allocation
 * throughout the whole function (kero_mwcc_typedef_register_alloc memory
 * class); switching x/y/signX/signY/d back to `int` to match pikmin2's
 * literal source closed every diff.
 */
static void ClampStick(s8 *px, s8 *py, s8 max, s8 xy, s8 min) {
    int x = *px;
    int y = *py;
    int signX;
    int signY;
    int d;

    if (0 <= x) {
        signX = 1;
    } else {
        signX = -1;
        x = -x;
    }

    if (0 <= y) {
        signY = 1;
    } else {
        signY = -1;
        y = -y;
    }

    if (x <= min) {
        x = 0;
    } else {
        x -= min;
    }
    if (y <= min) {
        y = 0;
    } else {
        y -= min;
    }

    if (x == 0 && y == 0) {
        *px = *py = 0;
        return;
    }

    if (xy * y <= xy * x) {
        d = xy * x + (max - xy) * y;
        if (xy * max < d) {
            x = (s8) (xy * max * x / d);
            y = (s8) (xy * max * y / d);
        }
    } else {
        d = xy * y + (max - xy) * x;
        if (xy * max < d) {
            x = (s8) (xy * max * x / d);
            y = (s8) (xy * max * y / d);
        }
    }

    *px = (s8) (signX * x);
    *py = (s8) (signY * y);
}

/**
 * Direct port of pikmin2's real Padclamp.c ClampTrigger - matches its own
 * `inline` declaration.
 */
static inline void ClampTrigger(u8 *trigger, u8 min, u8 max) {
    if (*trigger <= min) {
        *trigger = 0;
    } else {
        if (max < *trigger) {
            *trigger = max;
        }
        *trigger -= min;
    }
}

/**
 * True 100% - direct port of pikmin2's real Padclamp.c PADClamp (verbatim
 * structural match, confirmed via m2c before writing).
 */
void PADClamp(PADStatus *status) {
    s32 i;

    for (i = 0; i < PAD_CHANMAX; i++, status++) {
        if (status->err != PAD_ERR_NONE) {
            continue;
        }

        ClampStick(&status->stickX, &status->stickY, ClampRegion.maxStick, ClampRegion.xyStick, ClampRegion.minStick);
        ClampStick(&status->substickX, &status->substickY, ClampRegion.maxSubstick, ClampRegion.xySubstick, ClampRegion.minSubstick);
        ClampTrigger(&status->triggerLeft, ClampRegion.minTrigger, ClampRegion.maxTrigger);
        ClampTrigger(&status->triggerRight, ClampRegion.minTrigger, ClampRegion.maxTrigger);
    }
}

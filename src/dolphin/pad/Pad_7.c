/* Real Dolphin SDK functions (dolphin/pad/Pad.c), all TRUE 100% (except
 * PADTypeAndStatusCallback's own documented residual) and byte-contiguous
 * with each other (0x800DDC7C-0x800DE718) - fused from 4 one-or-more-
 * function-per-file splits (this file, PADProbeCallback.c, Pad_8.c,
 * Pad_3.c) into one file, matching pikmin2's own real single-file layout
 * (see kero_pikmin2_sdk_match memory) - per this project's standing
 * "aggressively fuse SDK/OS code back into its real peer-decomp file
 * shape once its gaps are filled" policy (fusing has historically also
 * fixed hidden register-allocation/scheduling ties - see
 * kero_sdk_gap_lifting_technique memory). Collapsed the 3
 * independently-duplicated PADDisable/PADEnable static copies (one per
 * split file) back into pikmin2's own real single shared copy of each,
 * matching pikmin2's real source exactly. Also landed 3 more previously
 * fully-unclaimed real SDK functions: UpdateOrigin/PADOriginCallback
 * sitting immediately before this range (both already flagged as
 * disasm-confirmed structural matches via extern placeholders
 * fn_800DDC7C/fn_800DDE20 but never landed as real C source), and
 * PADRecalibrate sitting immediately after PADReset, sharing this
 * file's own DoReset/PADEnable/PADDisable helpers. */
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
extern s32 ResettingChan;
extern u32 Spec;
extern u32 CmdReadOrigin;
extern u32 CmdCalibrate;
extern u32 AnalogMode;
extern u32 XPatchBits;
extern u8 GameChoice AT_ADDRESS(0x800030E3);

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
 * call site below shares this exact same copy too (dolphin/pad/Pad_3.c's
 * own duplicate, now collapsed). */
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

/* real Kero disasm: CmdProbeDevice AND Origin (both separate static arrays
 * in pikmin2's literal source) are NOT independently relocated inside
 * PADTypeAndStatusCallback - every access chains off the SAME cached
 * Type-base register instead, at compile-time offsets +0x10 (Origin) /
 * +0x40 (CmdProbeDevice), the same real static layout this project's own
 * dolphin/pad/Pad_4.c PADInit already confirmed and documents (Type[4]/
 * Origin[4]/CmdProbeDevice[4] declared consecutively in one real retail
 * static block). Direct disasm cross-check of PADTypeAndStatusCallback
 * (every Origin[]/CmdProbeDevice[] site, including all 4 inlined-
 * DoResetTypeBase memset calls) confirmed this chaining before writing -
 * a plain `Origin[i]`/`CmdProbeDevice[i]` reference against their own
 * independent extern globals compiles correctly but costs a 2nd, separate
 * address computation MWCC's real build never pays here. Only applies
 * within PADTypeAndStatusCallback - PADReset/PADProbeCallback's own
 * inlined DoReset (never touches Type[]) and PADReceiveCheckCallback
 * (same - no Type[] use) both address Origin[] directly via its own real
 * extern relocation instead, already confirmed byte-identical that way. */
#define CmdProbeDevice(typeBase, i) (*(u32 *) ((u8 *) (typeBase) + 0x40 + (i) *4))
#define TypeBaseOrigin(typeBase, i) ((PADStatus *) ((u8 *) (typeBase) + 0x10 + (i) * sizeof(PADStatus)))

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
 * @note Address: 0x800DDE20
 * @note Size: 0xC4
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

/**
 * @note Address: 0x800DE088
 * @note Size: 0x32C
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
 * result. Re-checked again after fusing this file's own PADEnable/
 * DoReset callers back into the same translation unit as pikmin2's real
 * layout - no change, so this residual is unrelated to the earlier
 * per-file split. A real, small, honestly-unresolved register-scheduling
 * residual, not a logic gap (confirmed no DIFF_INSERT/DELETE affecting
 * control flow or any operand value, only this one extra move-type
 * instruction) - left for a future decomp-permuter pass rather than
 * declared a "confirmed plateau" without one (see kero_permuter_playbook
 * memory).
 */
void PADTypeAndStatusCallback(s32 chan, u32 type) {
    /* real disasm: retail materializes these 2 callee-saved values, in
     * this order, right after the prologue, before anything else -
     * declared first here to match (see each one's own comment below for
     * why the value itself needs caching at all). */
    /* Type's own base address, computed unconditionally - same real
     * caching pattern dolphin/pad/Pad_4.c's own PADInit already found and
     * documents for this exact global (see that file's own macro comment).
     * A plain `Type[ResettingChan]`/`CmdProbeDevice(Type, ...)` reference
     * below (2 separate accesses) let MWCC recompute the address twice
     * instead of caching it once into a register the way retail does. */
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
 *
 * First-time decompile of a previously fully-unclaimed gap, byte-
 * contiguous immediately after this file's own PADReset. Direct port
 * of pikmin2's real Dolphin/pad/Pad.c PADRecalibrate - confirmed via
 * disasm cross-check against pikmin2's own source before writing
 * (same shape as PADReset above, but gates RecalibrateBits on
 * `GameChoice & 0x40` instead of `Spec == PAD_SPEC_4` - a real
 * difference already present in pikmin2's own source, not
 * Kero-specific).
 */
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

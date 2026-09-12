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

/* real Kero disasm: CmdProbeDevice AND Origin (both separate static arrays
 * in pikmin2's literal source) are NOT independently relocated inside this
 * function - every access chains off the SAME cached Type-base register
 * instead, at compile-time offsets +0x10 (Origin) / +0x40 (CmdProbeDevice),
 * the same real static layout this project's own dolphin/pad/Pad_4.c
 * PADInit already confirmed and documents (Type[4]/Origin[4]/
 * CmdProbeDevice[4] declared consecutively in one real retail static
 * block). Direct disasm cross-check of this file's own
 * PADTypeAndStatusCallback (every Origin[]/CmdProbeDevice[] site, including
 * all 4 inlined-DoReset memset calls) confirmed this chaining before
 * writing - a plain `Origin[i]`/`CmdProbeDevice[i]` reference against their
 * own independent extern globals compiles correctly but costs a 2nd,
 * separate address computation MWCC's real build never pays here. Only
 * applies within THIS file's Type-using function - dolphin/pad/Pad_3.c's
 * own inlined DoReset (PADReset never touches Type[]) and this file's own
 * PADReceiveCheckCallback (same - no Type[] use) both address Origin[]
 * directly via its own real extern relocation instead, already confirmed
 * byte-identical that way. */
#define CmdProbeDevice(typeBase, i) (*(u32 *)((u8 *)(typeBase) + 0x40 + (i) * 4))
#define TypeBaseOrigin(typeBase, i) ((PADStatus *)((u8 *)(typeBase) + 0x10 + (i) * sizeof(PADStatus)))

/* PADEnable (pikmin2, Address: N/A) has no real address of its own here -
 * fully inlined into PADTypeAndStatusCallback, confirmed via disasm before
 * writing (bl SIGetResponse/SISetCommand/SIEnablePolling sequence, no
 * out-of-line PADEnable call). */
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

/* DoReset (pikmin2, Address: N/A) has no real address of its own here
 * either - fully inlined at all 4 call sites below (same real
 * fully-static-local-inlining pikmin2 gave it too, confirmed structurally
 * identical to this project's own dolphin/pad/Pad_3.c PADReset, which
 * inlines this exact same helper). Takes typeBase explicitly (unlike
 * pikmin2's own no-arg DoReset/Pad_3.c's own copy) because every one of
 * its 4 inlined call sites here addresses its `&Origin[ResettingChan]`
 * memset target chained off the caller's already-cached Type-base register
 * (see this file's own TypeBaseOrigin macro comment) - disasm-confirmed
 * before writing. */
static void DoReset(u32 *typeBase) {
    u32 chanBit;

    ResettingChan = __cntlzw(ResettingBits);
    if (ResettingChan == 32) {
        return;
    }

    chanBit = PAD_CHAN0_BIT >> ResettingChan;
    ResettingBits &= ~chanBit;

    memset(TypeBaseOrigin(typeBase, ResettingChan), 0, sizeof(PADStatus));
    SIGetTypeAsync(ResettingChan, (SITypeAndStatusCallback)PADTypeAndStatusCallback);
}

/* PADOriginCallback (real address 0x800DDE20, size 0xC4) is still
 * unclaimed (symbols.txt: fn_800DDE20) - disasm-confirmed structural/
 * size match to pikmin2's own Pad.c PADOriginCallback, not landed as
 * C source in this pass. PADProbeCallback (was fn_800DDFB0) is now
 * landed at src/dolphin/pad/PADProbeCallback.c. */
extern void fn_800DDE20(s32 chan, u32 error, OSContext *context);
void PADProbeCallback(s32 chan, u32 error, OSContext *context);

/**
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
 * result. A real, small, honestly-unresolved register-scheduling residual,
 * not a logic gap (confirmed no DIFF_INSERT/DELETE affecting control flow
 * or any operand value, only this one extra move-type instruction) - left
 * for a future decomp-permuter pass rather than declared a "confirmed
 * plateau" without one (see kero_permuter_playbook memory).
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
     * (except inside the inlined DoReset() calls, which legitimately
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
        DoReset(typeBase);
        return;
    }

    type &= ~0xFF;

    typeBase[resettingChan] = type;

    if ((type & SI_TYPE_MASK) != SI_TYPE_GC || !(type & SI_GC_STANDARD)) {
        DoReset(typeBase);
        return;
    }

    if (Spec < PAD_SPEC_2) {
        PADEnable(resettingChan);
        DoReset(typeBase);
        return;
    }

    if (!(type & SI_GC_WIRELESS) || (type & SI_WIRELESS_IR)) {
        if (recalibrate) {
            rc = SITransfer(resettingChan, &CmdCalibrate, 3, TypeBaseOrigin(typeBase, resettingChan), 10, (SICallback)fn_800DDE20, 0);
        } else {
            rc = SITransfer(resettingChan, &CmdReadOrigin, 1, TypeBaseOrigin(typeBase, resettingChan), 10, (SICallback)fn_800DDE20, 0);
        }
    } else if ((type & SI_WIRELESS_FIX_ID) && (type & SI_WIRELESS_CONT_MASK) == SI_WIRELESS_CONT && !(type & SI_WIRELESS_LITE)) {
        if (type & SI_WIRELESS_RECEIVED) {
            rc = SITransfer(resettingChan, &CmdReadOrigin, 1, TypeBaseOrigin(typeBase, resettingChan), 10, (SICallback)fn_800DDE20, 0);
        } else {
            rc = SITransfer(resettingChan, &CmdProbeDevice(typeBase, resettingChan), 3, TypeBaseOrigin(typeBase, resettingChan), 8, (SICallback)PADProbeCallback, 0);
        }
    }
    if (!rc) {
        PendingBits |= chanBit;
        DoReset(typeBase);
        return;
    }
}

/* PADDisable (pikmin2, Address: N/A) has no real address of its own here -
 * fully inlined into PADReceiveCheckCallback, same class as this file's own
 * DoReset/PADEnable above and dolphin/pad/Pad_4.c's PADRead (see that
 * file's own comment; includes the same real BarrelBits clear). */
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
        SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10, (SICallback)PADOriginUpdateCallback, 0);
    } else {
        PADDisable(chan);
    }
}

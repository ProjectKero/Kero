#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/SlotRecord.h"
#include "game/ForceEnterSoundCriticalSection.h"
#include "game/SoundCriticalSection.h"
#include "game/Nop_8010B090.h"
#include "game/AIStartDmaWrapper.h"
#include "game/DebugMarkerInterruptWrappers.h"
#include "dsp/fn_80105FEC.h"
#include "game/fn_801089F0.h"
#include "game/fn_8010A7E4.h"
#include "game/fn_8011446C.h"
#include "game/fn_801151D4.h"
#include "game/fn_801183B0.h"
#include "game/fn_8011A770.h"
#include "game/fn_8011EF10.h"
#include "game/fn_8011EF40.h"
#include "dsp/DspCommand.h"
#include "game/fn_8011EE28.h"

/* Debug-marker subsystem: a debug-only audio/sound-timeline recorder gated
 * by g_debugMarkerEnabled. MaybeStartDebugMarker (fn_8011D480) registers
 * MaybeRunDebugMarkerCallback (fn_8011D32C) as a periodic callback via
 * fn_8011EE28, then kicks off an AI (Audio Interface) DMA via
 * ForwardToAIStartDMA/AIStartDMA. Neither function's own subsystem (the
 * fn_8011EE28/fn_801151D4/fn_8011EF40 callback-registration/critical-
 * section trio, or the fn_80105FEC/fn_801089F0/fn_8011A770/fn_8010A7E4/
 * fn_8011446C per-slot debug-draw helpers) is independently landed -
 * each is a large (0x210-0x9F4 byte) standalone subsystem left as an
 * extern placeholder; only their call-site argument counts/types here
 * are verified via disasm. */

/* OSDisableInterrupts wrapper, game/DebugMarkerInterruptWrappers.c */
/* OSEnableInterrupts wrapper, game/DebugMarkerInterruptWrappers.c */
extern void SetDebugMarkerActiveSlotIndex(u8 index); /* game/DebugMarkerActiveSlotIndex.c (declares its own param s8, but the real call sites here pass an already-unsigned byte with no sign-extension, so u8 matches this TU's call-site codegen) */
/* game/ForceEnterSoundCriticalSection.c */
/* AIStartDMA() wrapper, game/AIStartDmaWrapper.c */

/* Own-body not landed (out of scope this session, sizes 0x30-0x9F4) -
 * only the call-site argument shape is confirmed via disasm. */
/* 0x30 bytes; its own return value flows straight into MaybeSendDspCommand's arg0 with no intervening register setup at this call site, so it must return s32 */
/* 0x158 bytes claimed, but disasm shows a much smaller real body at this exact address (2-instruction "*(ctx+0xef) = value" leaf) with no register setup visible at this call site either way - real argument contract not confirmed, called here with none per the call site's own evidence */
/* 0x9F4 bytes */
/* 0x510 bytes */
/* 0x82C bytes */
/* 0x8AC bytes */
/* 0x210 bytes (own real body is smaller, ~0x130, but not landed) */
/* 0x3B4 bytes - confirmed via disasm: real call site masks arg1/arg2 to a byte (clrlwi ...,24) before the call, so this callee's own params really are u8, but its CALLER passes wider (s32) values that need narrowing at the call. Real return type is unsigned. */
/* 0xBC bytes claimed, but disasm shows a smaller real leaf (~0x18 bytes) at this address matching an "exit critical section"-style shape - real boundaries not confirmed. Real return type is unsigned. */

extern u8 g_debugMarkerEnabled;
extern u8 g_debugMarkerSlotResetCount; /* debug-marker slot-reset count */
extern u8 g_debugMarkerPhase; /* debug-marker phase counter, cycles 0-2 */
extern u8 g_debugMarkerToggle; /* debug-marker toggle flag */
extern s32 lbl_8029C6B8; /* zeroed by MaybeStartDebugMarker alongside g_debugMarkerPhase/EF - own meaning not independently confirmed */

/**
 * @note Address: 0x8011D32C
 * @note Size: 0x154
 * @note Match: 99.29% (fuzzy)
 *
 * NonMatching - real control flow/logic confirmed via m2c + disasm
 * (build/GKREB2/asm/auto_01_8011D32C_text.s). Runs entirely under
 * g_debugMarkerEnabled. Registered as the periodic callback by
 * MaybeStartDebugMarker (fn_8011D480, below) via fn_8011EE28. Advances
 * g_debugMarkerPhase through a 0-2 cycle and flips g_debugMarkerToggle's toggle bit
 * each call, zeroes 5 words (SlotRecord.field0x24-field0x34) across the
 * first g_debugMarkerSlotResetCount slot records, then for each of 5 slot indices calls
 * SetDebugMarkerActiveSlotIndex(index)/fn_80105FEC(0x100)/fn_801089F0(0x100), and finally
 * runs one more SetDebugMarkerActiveSlotIndex(0)/fn_8011A770()/fn_8010A7E4()/fn_8011446C()
 * pass. Every stage is bracketed by ForwardToOSDisableInterrupts/ForwardToOSEnableInterrupts
 * (OSDisableInterrupts/OSEnableInterrupts). fn_8011EF10's return value
 * is passed straight through as MaybeSendDspCommand's arg0 (no visible
 * register setup between the two calls in the real disasm - the only
 * way MaybeSendDspCommand's confirmed `s32 arg0` parameter could be
 * getting a value here).
 *
 * 11 raw byte diffs remain (raw_bytes_match), down from an original 15:
 * a permuter run (PERM_RANDOMIZE, scoped single-function base) found
 * that scoping `i`'s declaration to the `if (g_debugMarkerEnabled)`
 * block instead of the top of the function (matching its real live
 * range) fixes the loop-counter register tie-break entirely. The
 * remaining 11 diffs are a plain r7/r8 swap between recordOffset and
 * the loop's cached zero-store-value in the zeroing loop (retail: r7 =
 * recordOffset, r8 = zero; this compile: r8 = recordOffset, r7 = zero)
 * - every instruction, operand shape, and byte outside those 2
 * registers is identical, and the function is the same length as
 * retail. Tried and rejected: swapping fieldOffset/recordOffset
 * declaration order (no change); a further ~1400-iteration permuter
 * randomization pass from this improved base (found nothing below the
 * current score); and a much longer follow-up permuter run (2026-09-05,
 * ~22,450 more iterations on top of the earlier ~1400, `-j 8
 * --better-only --stop-on-zero`, real GC/2.7 compiler config verified
 * against `ninja -t commands` first) - one candidate DID score better
 * (50 vs base 60) by changing the loop's real `= 0` zero-stores at
 * `record+0x24`/`record+0x34` to `= recordOffset`, but manual review
 * (and a genuine, correctness-relevant difference, not just a byte
 * count) confirmed this is semantically broken - it would zero SlotRecord
 * fields with garbage offsets instead of 0 - and was rejected without
 * landing; no other candidate beat base score across the whole run. A
 * confirmed, thoroughly-searched -O4 register-allocation tie-break, not
 * a source structure issue - don't re-run the permuter here again
 * without a genuinely new structural angle (see this project's own
 * permuter playbook).
 *
 * RE-CHECKED 2026-09-06: base score re-verified sane (60, matches the
 * figure above - not the inflated-base-score scaffold problem this
 * project has hit elsewhere) confirming this is still a legitimate
 * candidate, then ran ~17,200 more iterations in `--genetic` mode
 * (untried previously) on top of the prior ~24,000 plain-mode
 * iterations - found zero candidates below base score 60, not even a
 * tie. Still unresolved; still don't re-run without a new angle.
 */
void MaybeRunDebugMarkerCallback(void) {
    u8 slotIndex;
    s32 fieldOffset;
    s32 recordOffset;

    if (g_debugMarkerEnabled != 0) {
        u8 i;
        Nop_8010B090();
        ForwardToOSDisableInterrupts();
        MaybeSendDspCommand(fn_8011EF10());
        ForwardToOSEnableInterrupts();

        ForwardToOSDisableInterrupts();
        fn_801183B0();
        ForwardToOSEnableInterrupts();

        ForwardToOSDisableInterrupts();
        g_debugMarkerToggle ^= 1;
        g_debugMarkerPhase = (g_debugMarkerPhase + 1) % 3;
        for (i = 0; i < g_debugMarkerSlotResetCount; i++) {
            fieldOffset = i * 0xF4;
            recordOffset = fieldOffset + 0x24;
            *(u32 *)((u8 *)g_slotRecords + recordOffset) = 0;
            *(u32 *)((u8 *)g_slotRecords + recordOffset + 0x4) = 0;
            *(u32 *)((u8 *)g_slotRecords + recordOffset + 0x8) = 0;
            *(u32 *)((u8 *)g_slotRecords + recordOffset + 0xC) = 0;
            *(u32 *)((u8 *)g_slotRecords + recordOffset + 0x10) = 0;
        }
        ForwardToOSEnableInterrupts();

        slotIndex = 0;
        while (slotIndex < 5) {
            ForwardToOSDisableInterrupts();
            SetDebugMarkerActiveSlotIndex(slotIndex);
            fn_80105FEC(0x100);
            fn_801089F0(0x100);
            ForwardToOSEnableInterrupts();
            slotIndex++;
        }

        ForwardToOSDisableInterrupts();
        SetDebugMarkerActiveSlotIndex(0);
        fn_8011A770();
        ForwardToOSEnableInterrupts();

        ForwardToOSDisableInterrupts();
        fn_8010A7E4();
        ForwardToOSEnableInterrupts();

        ForwardToOSDisableInterrupts();
        fn_8011446C();
        ForwardToOSEnableInterrupts();
    }
}

/**
 * @note Address: 0x8011D480
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * NonMatching - real control flow/logic confirmed via m2c + disasm
 * (same auto_01_8011D32C_text.s extraction). Resets the debug-marker
 * state (g_debugMarkerPhase/g_debugMarkerToggle/lbl_8029C6B8) and registers
 * MaybeRunDebugMarkerCallback as a periodic callback via fn_8011EE28
 * (passed arg3 and arg0), then on success chains through
 * fn_801151D4(arg1, arg2, arg3 & 1) and fn_8011EF40(arg3) - if every
 * stage succeeds it exits the sound critical section and starts an AI
 * DMA (ForwardToAIStartDMA = AIStartDMA), returning 0; any failed stage
 * returns -1 without starting the DMA. This is the real "start a debug
 * marker" entry point - MaybeRunDebugMarkerCallback only runs the actual
 * debug dump once THIS function has both registered it and armed
 * g_debugMarkerEnabled (set by some other, not-yet-identified caller).
 */
s32 MaybeStartDebugMarker(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ForceEnterSoundCriticalSection();

    g_debugMarkerToggle = 0;
    g_debugMarkerPhase = 0;
    lbl_8029C6B8 = 0;

    if (fn_8011EE28(MaybeRunDebugMarkerCallback, arg3, arg0) &&
        fn_801151D4(arg1, arg2, (u8) (arg3 & 1)) &&
        fn_8011EF40(arg3)) {
        ExitSoundCriticalSection();
        ForwardToAIStartDMA();
        return 0;
    }

    return -1;
}

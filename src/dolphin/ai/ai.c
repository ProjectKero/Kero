/* Real Dolphin SDK functions (dolphin/ai/ai.c), all TRUE 100% and
 * byte-contiguous with each other (0x800DF690-0x800DFF78) - fused from 7
 * one-function(s)-per-file splits (AIInitDMA.c, ai_800DF75C.c,
 * AISetStreamPlayState.c, ai_800DF868.c, ai_800DF958.c,
 * __AI_set_stream_sample_rate.c, plus this file's own earlier 5-function
 * fusion) into one file, matching pikmin2's own real single-file layout
 * (see kero_pikmin2_sdk_match memory) - per this project's standing
 * "aggressively fuse SDK/OS code back into its real peer-decomp file
 * shape once its gaps are filled" policy (fusing has historically also
 * fixed hidden register-allocation/scheduling ties by restoring the
 * real -inline auto same-translation-unit visibility the split files
 * couldn't provide - see kero_sdk_gap_lifting_technique memory).
 * AIInit/__AISHandler/__AIDHandler/__AICallbackStackSwitch/__AI_SRC_INIT
 * (0x800DFAA8-0x800DFF78) fill the previously-unclaimed gap right after
 * this file's own original end, replacing the fn_800DFD94 placeholder
 * (__AI_SRC_INIT) that AISetStreamPlayState/AISetDSPSampleRate/
 * __AI_set_stream_sample_rate above already called. */
#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/hw_regs.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSTime.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Declared locally rather than pulling in <dolphin/os.h> - that header's
 * own OSInterrupt.h re-declares __PIRegs (already declared by this
 * file's own <dolphin/hw_regs.h>) with a 2nd AT_ADDRESS attribute,
 * which MWCC rejects with a cryptic parse error rather than a clear
 * redeclaration diagnostic. */
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enable);
extern void OSRegisterVersion(char *version);
extern void __OSSetInterruptHandler(s16 interrupt, void (*handler)(s16, OSContext *));
extern void __OSUnmaskInterrupts(u32 mask);

vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define AI_CONTROL (0)
#define AI_VOLUME (1)
#define AI_SAMPLE_COUNTER (2)
#define AI_CONTROL_PLAY_STATE (0x1)
#define AI_CONTROL_STREAM_SAMPLE_RATE (0x2)
#define AI_CONTROL_STREAM_SAMPLE_COUNT (0x20)
#define AI_CONTROL_DSP_SAMPLE_RATE (0x40)

#define OS_INTERRUPTMASK_DSP_AI 0x00000400
#define OS_INTERRUPTMASK_AI 0x00000080

/* Real __AIVersion (pikmin2 Dolphin/ai/ai.c: `char* __AIVersion = "...";`)
 * - confirmed via raw DOL bytes at 0x80259838, byte-for-byte identical to
 * pikmin2's own string. Landing this real definition also lets dtk's own
 * SPLIT step auto-claim this file's own .sdata pointer word (0x8029BEA8),
 * same mechanism already used for __DVDVersion/__VIVersion. See
 * kero_data_gap_sweep_2026_09_12 memory. */
char *__AIVersion = "<< Dolphin SDK - AI\trelease build: Apr 17 2003 12:33:54 (0x2301) >>";
extern AISCallback __AIS_Callback;
extern AIDCallback __AID_Callback;
extern u8 *__CallbackStack;
extern u8 *__OldStack;
extern vs32 __AI_init_flag;
extern vs32 __AID_Active;

extern OSTime bound_32KHz;
extern OSTime bound_48KHz;
extern OSTime min_wait;
extern OSTime max_wait;
extern OSTime buffer;

static void __AI_SRC_INIT(void);
static void __AISHandler(s16 interrupt, OSContext *context);
static void __AIDHandler(s16 interrupt, OSContext *context);
static void __AICallbackStackSwitch(register AIDCallback cb);

/**
 * @note Address: 0x800DF690
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own AIRegisterDMACallback - confirmed
 * via exact 0x44-byte size match (was previously an m2c-guessed
 * placeholder, dolphin/sweep/sweep_800DF690.c's own fn_800DF690, which
 * already byte-matched but under unconfirmed names/types). Moved into
 * this file (real single contiguous range starts here, not at
 * AIInitDMA) matching pikmin2's own real layout - it's genuinely the
 * first function in pikmin2's ai.c.
 */
AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    AIDCallback old = __AID_Callback;
    s32 previousInterruptState;

    previousInterruptState = OSDisableInterrupts();
    __AID_Callback = callback;
    OSRestoreInterrupts(previousInterruptState);

    return old;
}

/**
 * @note Address: 0x800DF6D4
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 */
void AIInitDMA(u32 address, u32 length) {
    s32 previousInterruptState;

    previousInterruptState = OSDisableInterrupts();

    __DSPRegs[DSP_DMA_START_HI] = (u16) ((__DSPRegs[DSP_DMA_START_HI] & ~0x3FF) | (address >> 16));
    __DSPRegs[DSP_DMA_START_LO] = (u16) ((__DSPRegs[DSP_DMA_START_LO] & ~0xFFE0) | (address & 0xFFFF));
    __DSPRegs[DSP_DMA_CONTROL_LEN] = (u16) ((__DSPRegs[DSP_DMA_CONTROL_LEN] & ~0x7FFF) | ((length >> 5) & 0xFFFF));

    OSRestoreInterrupts(previousInterruptState);
}

/**
 * @note Address: 0x800DF75C
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 */
void AIStartDMA(void) {
    __DSPRegs[DSP_DMA_CONTROL_LEN] |= DSP_DMA_START_FLAG;
}

/**
 * @note Address: 0x800DF774
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 */
u32 AIGetDMAStartAddr(void) {
    const u32 startAddressHigh = (__DSPRegs[DSP_DMA_START_HI] & 0x03FF) << 16;
    const u32 startAddressLow = __DSPRegs[DSP_DMA_START_LO] & 0xFFE0;

    return startAddressHigh | startAddressLow;
}

/**
 * @note Address: 0x800DF790
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 */
void AISetStreamPlayState(u32 playState) {
    s32 previousInterruptState;
    u8 rightVolume;
    u8 leftVolume;

    if (playState == AIGetStreamPlayState()) {
        return;
    }

    if (AIGetStreamSampleRate() == 0 && playState == TRUE) {
        rightVolume = AIGetStreamVolRight();
        leftVolume = AIGetStreamVolLeft();

        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);

        previousInterruptState = OSDisableInterrupts();
        __AI_SRC_INIT();

        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_COUNT) | AI_CONTROL_STREAM_SAMPLE_COUNT;
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_PLAY_STATE) | AI_CONTROL_PLAY_STATE;

        OSRestoreInterrupts(previousInterruptState);

        AISetStreamVolLeft(rightVolume);
        AISetStreamVolRight(leftVolume);
    } else {
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_PLAY_STATE) | playState;
    }
}

/**
 * @note Address: 0x800DF868 (0x800F6A38 pikmin2)
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 */
u32 AIGetStreamPlayState(void) {
    return __AIRegs[AI_CONTROL] & AI_CONTROL_PLAY_STATE;
}

/**
 * @note Address: 0x800DF878 (0x800F6A48 pikmin2)
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 */
void AISetDSPSampleRate(u32 rate) {
    u32 playState;
    s32 previousInterruptState;
    u8 leftVolume;
    u8 rightVolume;
    u32 streamSampleRate;

    if (rate == AIGetDSPSampleRate()) {
        return;
    }

    __AIRegs[AI_CONTROL] &= ~AI_CONTROL_DSP_SAMPLE_RATE;

    if (rate == 0) {
        leftVolume = AIGetStreamVolLeft();
        rightVolume = AIGetStreamVolRight();
        playState = AIGetStreamPlayState();
        streamSampleRate = AIGetStreamSampleRate();

        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);

        previousInterruptState = OSDisableInterrupts();
        __AI_SRC_INIT();

        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_COUNT) | AI_CONTROL_STREAM_SAMPLE_COUNT;
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_RATE) | (streamSampleRate * 2);
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_PLAY_STATE) | playState;

        __AIRegs[AI_CONTROL] |= AI_CONTROL_DSP_SAMPLE_RATE;

        OSRestoreInterrupts(previousInterruptState);

        AISetStreamVolLeft(leftVolume);
        AISetStreamVolRight(rightVolume);
    }
}

/**
 * @note Address: 0x800DF958 (0x800F6B28 pikmin2)
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 */
u32 AIGetDSPSampleRate(void) {
    return ((__AIRegs[AI_CONTROL] >> 6) & 1) ^ 1;
}

/* Only the Newton-Raphson rsqrt refinement itself needs real Gekko
 * paired-single SIMD - N/A here, this is __AI_set_stream_sample_rate,
 * a plain scalar hardware-register function. */

/**
 * @note Address: 0x800DF96C
 * @note Size: 0xD4
 * @note Match: 100% (fuzzy)
 *
 * Real Dolphin SDK function (pikmin2's own static
 * `__AI_set_stream_sample_rate`, 0x800F6B3C). pikmin2's own public
 * `AISetStreamSampleRate` wrapper is dead code there (its own comment
 * marks it "UNUSED FUNCTION") - this is the real internal helper
 * that's actually linked. Now fused into the same translation unit as
 * AIGetStreamPlayState (this file), so the real function can call it
 * directly instead of needing a local static copy.
 */
void __AI_set_stream_sample_rate(u32 rate) {
    s32 previousInterruptState;
    u32 playState;
    u8 leftVolume;
    u8 rightVolume;
    u32 dspSampleRateState;

    if (rate == AIGetStreamSampleRate()) {
        return;
    }

    playState = AIGetStreamPlayState();
    leftVolume = AIGetStreamVolLeft();
    rightVolume = AIGetStreamVolRight();

    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);

    dspSampleRateState = __AIRegs[AI_CONTROL] & AI_CONTROL_DSP_SAMPLE_RATE;
    __AIRegs[AI_CONTROL] &= ~AI_CONTROL_DSP_SAMPLE_RATE;

    previousInterruptState = OSDisableInterrupts();
    __AI_SRC_INIT();

    __AIRegs[AI_CONTROL] |= dspSampleRateState;

    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_COUNT) | AI_CONTROL_STREAM_SAMPLE_COUNT;
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_RATE) | (rate * 2);

    OSRestoreInterrupts(previousInterruptState);

    AISetStreamPlayState(playState);
    AISetStreamVolLeft(leftVolume);
    AISetStreamVolRight(rightVolume);
}

/**
 * @note Address: 0x800F6C10 (pikmin2)
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 */
u32 AIGetStreamSampleRate(void) {
    return (__AIRegs[AI_CONTROL] >> 1) & 1;
}

/**
 * @note Address: 0x800F6C20 (pikmin2)
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 */
void AISetStreamVolLeft(u8 volume) {
    __AIRegs[AI_VOLUME] = (__AIRegs[AI_VOLUME] & ~0xFF) | (volume & 0xFF);
}

/**
 * @note Address: 0x800F6C3C (pikmin2)
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 */
u8 AIGetStreamVolLeft(void) {
    return __AIRegs[AI_VOLUME];
}

/**
 * @note Address: 0x800F6C4C (pikmin2)
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 */
void AISetStreamVolRight(u8 volume) {
    __AIRegs[AI_VOLUME] = (__AIRegs[AI_VOLUME] & ~0xFF00) | ((volume & 0xFF) << 8);
}

/**
 * @note Address: 0x800F6C68 (pikmin2)
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 */
u8 AIGetStreamVolRight(void) {
    return __AIRegs[AI_VOLUME] >> 8;
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x18
 *
 * Real Dolphin SDK function (dolphin/ai/ai.c), inlined below into
 * AIInit's own single call site (no standalone address in pikmin2
 * either).
 */
void AIResetStreamSampleCount(void) {
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_COUNT) | AI_CONTROL_STREAM_SAMPLE_COUNT;
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0xC
 *
 * Real Dolphin SDK function (dolphin/ai/ai.c), inlined below into
 * AIInit's own single call site (no standalone address in pikmin2
 * either).
 */
void AISetStreamTrigger(u32 trigger) {
    __AIRegs[AI_INTRPT_TIMING] = trigger;
}

/**
 * @note Address: 0x800DFAA8
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own AIInit.
 */
void AIInit(u8 *stack) {
    if (__AI_init_flag == TRUE) {
        return;
    }

    OSRegisterVersion(__AIVersion);

    bound_32KHz = OSNanosecondsToTicks(31524);
    bound_48KHz = OSNanosecondsToTicks(42024);
    min_wait = OSNanosecondsToTicks(42000);
    max_wait = OSNanosecondsToTicks(63000);
    buffer = OSNanosecondsToTicks(3000);

    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    AISetStreamTrigger(0);
    AIResetStreamSampleCount();
    __AI_set_stream_sample_rate(1);
    AISetDSPSampleRate(0);

    __AIS_Callback = 0;
    __AID_Callback = 0;
    __CallbackStack = stack;

    __OSSetInterruptHandler(5, __AIDHandler);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler(8, __AISHandler);
    __OSUnmaskInterrupts(0x00800000);

    __AI_init_flag = TRUE;
}

/**
 * @note Address: 0x800DFC14
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own static __AISHandler - confirmed
 * via disasm cross-check (exact 0x7C-byte size match).
 */
static void __AISHandler(s16 interrupt, OSContext *context) {
    OSContext tmpContext;
    __AIRegs[AI_CONTROL] |= 8;
    OSClearContext(&tmpContext);
    OSSetCurrentContext(&tmpContext);
    if (__AIS_Callback != NULL) {
        __AIS_Callback(__AIRegs[AI_SAMPLE_COUNTER]);
    }
    OSClearContext(&tmpContext);
    OSSetCurrentContext(context);
}

/**
 * @note Address: 0x800DFC90
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own static __AIDHandler - confirmed
 * via disasm cross-check (exact 0xAC-byte size match).
 */
static void __AIDHandler(s16 interrupt, OSContext *context) {
    OSContext tempContext;
    u32 temp = __DSPRegs[5];
    __DSPRegs[5] = (temp & ~0xA0) | 8;
    OSClearContext(&tempContext);
    OSSetCurrentContext(&tempContext);
    if (__AID_Callback && !__AID_Active) {
        __AID_Active = TRUE;
        if (__CallbackStack) {
            __AICallbackStackSwitch(__AID_Callback);
        } else {
            __AID_Callback();
        }

        __AID_Active = FALSE;
    }

    OSClearContext(&tempContext);
    OSSetCurrentContext(context);
}

/**
 * @note Address: 0x800DFD3C
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own static __AICallbackStackSwitch -
 * confirmed via disasm cross-check (exact 0x58-byte size match). Genuine
 * asm-only function (raw stack-pointer switch), matches pikmin2's own
 * ASM-qualified source exactly.
 */
ASM static void __AICallbackStackSwitch(register AIDCallback cb) {
#ifdef __MWERKS__ // clang-format off
    fralloc

    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    stw r1, 0(r5)

    lis r5, __CallbackStack@ha
    addi r5, r5, __CallbackStack@l
    lwz r1, 0(r5)

    subi r1, r1, 8
    mtlr cb
    blrl

    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    lwz r1, 0(r5)

    frfree

    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800DFD94
 * @note Size: 0x1E4
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own static __AI_SRC_INIT - confirmed
 * via disasm cross-check (exact 0x1E4-byte size match, same 32KHz/48KHz
 * rising-edge timing measurement loop). Was previously called (as
 * fn_800DFD94) from AISetStreamPlayState/AISetDSPSampleRate/
 * __AI_set_stream_sample_rate above before its own body was landed here.
 */
static void __AI_SRC_INIT(void) {
    OSTime rising_32khz = 0;
    OSTime rising_48khz = 0;
    OSTime diff = 0;
    OSTime t1 = 0;
    OSTime temp = 0;
    u32 temp0 = 0;
    u32 temp1 = 0;
    u32 done = 0;
    u32 volume = 0;
    u32 Init_Cnt = 0;
    u32 walking = 0;

    walking = 0;
    Init_Cnt = 0;
    temp = 0;

    while (!done) {
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x20) | 0x20;
        __AIRegs[AI_CONTROL] &= ~2;
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~1) | 1;

        temp0 = __AIRegs[AI_SAMPLE_COUNTER];

        while (temp0 == __AIRegs[AI_SAMPLE_COUNTER])
            ;
        rising_32khz = OSGetTime();

        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~2) | 2;
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~1) | 1;

        temp1 = __AIRegs[AI_SAMPLE_COUNTER];
        while (temp1 == __AIRegs[AI_SAMPLE_COUNTER])
            ;

        rising_48khz = OSGetTime();

        diff = rising_48khz - rising_32khz;
        __AIRegs[AI_CONTROL] &= ~2;
        __AIRegs[AI_CONTROL] &= ~1;

        if (diff < (bound_32KHz - buffer)) {
            temp = min_wait;
            done = 1;
            ++Init_Cnt;
        } else if (diff >= (bound_32KHz + buffer) && diff < (bound_48KHz - buffer)) {
            temp = max_wait;
            done = 1;
            ++Init_Cnt;
        } else {
            done = 0;
            walking = 1;
            ++Init_Cnt;
        }
    }

    while ((rising_48khz + temp) > OSGetTime())
        ;
}

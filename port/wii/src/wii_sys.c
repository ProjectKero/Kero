/* The Wii build's system layer, on libogc: see wii_sys.h. This is the only
 * file that includes libogc's headers. */
#include <gccore.h>
#include <di/di.h>
#include <fat.h>
#include <math.h>
#include <ogc/lwp_watchdog.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include <unistd.h>
#include <wiiuse/wpad.h>

#include "wii_sys.h"

/* --- The interrupt thread ---------------------------------------------- */

#define DEFER_QUEUE_SIZE 64

typedef struct Deferred {
    void (*fn)(void *);
    void *arg;
} Deferred;

static Deferred sDeferred[DEFER_QUEUE_SIZE];
static u32 sDeferHead;
static u32 sDeferTail;
static lwpq_t sDeferQueue;
static lwp_t sDeferThread;
static u8 sDeferStack[0x8000] ATTRIBUTE_ALIGN(32);

void WiiDefer(void (*fn)(void *), void *arg) {
    u32 level = IRQ_Disable();

    if (sDeferTail - sDeferHead < DEFER_QUEUE_SIZE) {
        sDeferred[sDeferTail % DEFER_QUEUE_SIZE].fn = fn;
        sDeferred[sDeferTail % DEFER_QUEUE_SIZE].arg = arg;
        sDeferTail++;
        LWP_ThreadSignal(sDeferQueue);
    }
    IRQ_Restore(level);
}

static void *DeferThreadMain(void *arg) {
    (void) arg;
    for (;;) {
        u32 level = IRQ_Disable();
        Deferred next;

        while (sDeferHead == sDeferTail) {
            LWP_ThreadSleep(sDeferQueue);
        }
        next = sDeferred[sDeferHead % DEFER_QUEUE_SIZE];
        sDeferHead++;
        next.fn(next.arg);
        IRQ_Restore(level);
    }
    return NULL;
}

static void OnRetrace(u32 count);

/* --- Startup --------------------------------------------------------------- */

static char sAppFolder[256];
static FILE *sLogFile;
static volatile int sResetPressed;
static volatile int sPowerPressed;

static void OnReset(u32 irq, void *ctx) {
    (void) irq;
    (void) ctx;
    sResetPressed = 1;
}

static void OnPower(void) { sPowerPressed = 1; }
static void OnRemotePower(s32 chan) {
    (void) chan;
    sPowerPressed = 1;
}

/* The folder the program was started from: the Homebrew Channel passes the
 * DOL's path as argv[0]. Without one, look for apps/kero on each device. */
static void FindAppFolder(const char *argv0) {
    static const char *const sGuesses[] = {"sd:/apps/kero", "usb:/apps/kero"};
    u32 i;

    if (argv0 != NULL && strchr(argv0, '/') != NULL) {
        char *slash;

        snprintf(sAppFolder, sizeof(sAppFolder), "%s", argv0);
        slash = strrchr(sAppFolder, '/');
        *slash = '\0';
        return;
    }
    for (i = 0; i < sizeof(sGuesses) / sizeof(sGuesses[0]); i++) {
        FILE *probe;
        char path[300];

        snprintf(path, sizeof(path), "%s/boot.dol", sGuesses[i]);
        probe = fopen(path, "rb");
        if (probe != NULL) {
            fclose(probe);
            snprintf(sAppFolder, sizeof(sAppFolder), "%s", sGuesses[i]);
            return;
        }
    }
}

void WiiSysInit(const char *argv0) {
    char path[300];

    /* The SDK's clock: the bus and core speeds the GameCube's boot code
     * leaves in low memory, which the game times itself by. */
    *(volatile u32 *) 0x800000F8 = TB_BUS_CLOCK;
    *(volatile u32 *) 0x800000FC = TB_CORE_CLOCK;

    CONF_Init();
    VIDEO_Init();
    VIDEO_SetPostRetraceCallback(OnRetrace);
    PAD_Init();
    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_ALL, WPAD_FMT_BTNS_ACC);
    SYS_SetResetCallback(OnReset);
    SYS_SetPowerCallback(OnPower);
    WPAD_SetPowerButtonCallback(OnRemotePower);
    SYS_STDIO_Report(true);

    LWP_InitQueue(&sDeferQueue);
    LWP_CreateThread(&sDeferThread, DeferThreadMain, NULL, sDeferStack, sizeof(sDeferStack), LWP_PRIO_HIGHEST);

    fatInitDefault();
    FindAppFolder(argv0);
    if (sAppFolder[0] != '\0') {
        snprintf(path, sizeof(path), "%s/kero.log", sAppFolder);
        sLogFile = fopen(path, "w");
    }
}

const char *WiiSysAppFolder(void) { return sAppFolder[0] != '\0' ? sAppFolder : NULL; }

void WiiSysLog(const char *line) {
    printf("%s\n", line);
    if (sLogFile != NULL) {
        fprintf(sLogFile, "%s\n", line);
        /* All the way to the card, so the log survives a crash or a power-off. */
        fflush(sLogFile);
        fsync(fileno(sLogFile));
    }
}

void WiiSysExit(void) {
    if (sLogFile != NULL) {
        fclose(sLogFile);
    }
    exit(0);
}

void WiiSysFatal(const char *message) {
    static void *sXfb;
    GXRModeObj *mode = VIDEO_GetPreferredMode(NULL);

    WiiSysLog(message);
    if (sXfb == NULL) {
        sXfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(mode));
    }
    VIDEO_Configure(mode);
    VIDEO_SetNextFramebuffer(sXfb);
    VIDEO_SetBlack(false);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    CON_Init(sXfb, 20, 20, mode->fbWidth, mode->xfbHeight, mode->fbWidth * VI_DISPLAY_PIX_SZ);
    printf("\x1b[2;0H");
    printf("Kero can't continue:\n\n%s\n\nPress HOME or START to return to the Homebrew Channel.\n", message);
    for (;;) {
        PADStatus pads[PAD_CHANMAX];

        WPAD_ScanPads();
        PAD_Read(pads);
        if ((WPAD_ButtonsDown(0) & (WPAD_BUTTON_HOME | WPAD_CLASSIC_BUTTON_HOME)) ||
            (pads[0].button & PAD_BUTTON_START) || sResetPressed || sPowerPressed) {
            break;
        }
        VIDEO_WaitVSync();
    }
    if (sPowerPressed) {
        SYS_ResetSystem(SYS_POWEROFF, 0, 0);
    }
    WiiSysExit();
}

/* --- Threads ------------------------------------------------------------- */

int WiiThreadCreate(WiiThread *thread, void *(*entry)(void *), void *arg, void *stackBase, uint32_t stackSize,
                    int priority) {
    lwp_t lwp;

    if (LWP_CreateThread(&lwp, entry, arg, stackBase, stackSize, (u8) priority) < 0) {
        return 0;
    }
    *thread = lwp;
    return 1;
}

WiiThread WiiThreadSelf(void) { return LWP_GetSelf(); }
void WiiThreadSuspend(WiiThread thread) { LWP_SuspendThread(thread); }
void WiiThreadResume(WiiThread thread) { LWP_ResumeThread(thread); }
void WiiThreadSetPriority(WiiThread thread, int priority) { LWP_SetThreadPriority(thread, (u32) priority); }
void WiiThreadYield(void) { LWP_YieldThread(); }

WiiQueue WiiQueueCreate(void) {
    lwpq_t queue;

    LWP_InitQueue(&queue);
    return queue;
}

void WiiQueueSleep(WiiQueue queue) { LWP_ThreadSleep(queue); }
void WiiQueueWakeAll(WiiQueue queue) { LWP_ThreadBroadcast(queue); }

/* Each thread has its own quantization registers (GQRs), as on the
 * GameCube: the game sets them once per thread (OSInitFastCast) and its
 * paired-single loads and stores depend on them. libogc keeps them in the
 * thread's context, but when a thread gives up the CPU itself (sleeping,
 * waiting on a queue) it saves everything except the GQRs, and then restores
 * the stale ones when the thread resumes. So the GQRs are saved here first,
 * on the way into libogc's own save. */
__asm__(".section .text.__wrap___PPCContextPrepareToJump,\"ax\",@progbits\n"
        "\t.globl __wrap___PPCContextPrepareToJump\n"
        "\t.type __wrap___PPCContextPrepareToJump,@function\n"
        "__wrap___PPCContextPrepareToJump:\n"
        "\tmfsprg 5,2\n"
        "\tmfspr 6,913\n\tstw 6,420(5)\n"
        "\tmfspr 6,914\n\tstw 6,424(5)\n"
        "\tmfspr 6,915\n\tstw 6,428(5)\n"
        "\tmfspr 6,916\n\tstw 6,432(5)\n"
        "\tmfspr 6,917\n\tstw 6,436(5)\n"
        "\tmfspr 6,918\n\tstw 6,440(5)\n"
        "\tmfspr 6,919\n\tstw 6,444(5)\n"
        "\tb __real___PPCContextPrepareToJump\n"
        "\t.size __wrap___PPCContextPrepareToJump,.-__wrap___PPCContextPrepareToJump\n"
        "\t.previous\n");

/* --- Time and memory ------------------------------------------------------- */

uint64_t WiiTime(void) { return gettime(); }

void *WiiArena2Lo(void) { return SYS_GetArena2Lo(); }
void *WiiArena2Hi(void) { return SYS_GetArena2Hi(); }
void WiiSetArena2Lo(void *lo) { SYS_SetArena2Lo(lo); }
void WiiSetArena2Hi(void *hi) { SYS_SetArena2Hi(hi); }

/* --- Matrices -------------------------------------------------------------- */

/* The SDK matrix calls the game makes every frame, through libogc's
 * paired-single versions (the same as the GameCube SDK's). */
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab) { ps_guMtxConcat(a, b, ab); }
u32 PSMTXInverse(const Mtx src, Mtx inv) { return ps_guMtxInverse(src, inv); }
void PSMTXTranspose(const Mtx src, Mtx xPose) { ps_guMtxTranspose(src, xPose); }

/* --- Interrupts -------------------------------------------------------------- */

/* libogc's number for each of the SDK's interrupts (__OS_INTERRUPT_*). */
static const s8 sIrqForSdk[] = {
    IRQ_MEM0,     IRQ_MEM1,    IRQ_MEM2,    IRQ_MEM3,       IRQ_MEMADDRESS, IRQ_DSP_AI,   IRQ_DSP_ARAM,
    IRQ_DSP_DSP,  IRQ_AI,      IRQ_EXI0_EXI, IRQ_EXI0_TC,   IRQ_EXI0_EXT,   IRQ_EXI1_EXI, IRQ_EXI1_TC,
    IRQ_EXI1_EXT, IRQ_EXI2_EXI, IRQ_EXI2_TC, IRQ_PI_CP,     IRQ_PI_PETOKEN, IRQ_PI_PEFINISH, IRQ_PI_SI,
    IRQ_PI_DI,    IRQ_PI_RSW,  IRQ_PI_ERROR, IRQ_PI_VI,     IRQ_PI_DEBUG,   IRQ_PI_HSP,
};
#define SDK_IRQ_COUNT ((s32) (sizeof(sIrqForSdk) / sizeof(sIrqForSdk[0])))

static WiiIrqHandler sSdkHandlers[SDK_IRQ_COUNT];

static void IrqTrampoline(KIrqId id, void *user) {
    s16 sdkId = (s16) (uintptr_t) user;

    (void) id;
    sSdkHandlers[sdkId](sdkId, NULL);
}

WiiIrqHandler WiiSetIrqHandler(int16_t id, WiiIrqHandler handler) {
    WiiIrqHandler old = sSdkHandlers[id];

    sSdkHandlers[id] = handler;
    if (handler != NULL) {
        KIrqSet((KIrqId) sIrqForSdk[id], IrqTrampoline, (void *) (uintptr_t) id);
    } else {
        KIrqClear((KIrqId) sIrqForSdk[id]);
    }
    return old;
}

static u32 IrqMaskFromSdk(uint32_t sdkMask) {
    u32 mask = 0;
    s32 id;

    for (id = 0; id < SDK_IRQ_COUNT; id++) {
        if (sdkMask & (0x80000000u >> id)) {
            mask |= IRQMASK(sIrqForSdk[id]);
        }
    }
    return mask;
}

void WiiUnmaskIrqs(uint32_t mask) { KIrqEnable(IrqMaskFromSdk(mask)); }
void WiiMaskIrqs(uint32_t mask) { KIrqDisable(IrqMaskFromSdk(mask)); }

/* --- Video ----------------------------------------------------------------- */

static GXRModeObj sMode;
static void (*sRetraceCallback)(uint32_t);
static volatile u32 sRetraceCount;

static void RunRetraceCallback(void *count) {
    if (sRetraceCallback != NULL) {
        sRetraceCallback((uint32_t) (uintptr_t) count);
    }
}

static void OnRetrace(u32 count) {
    sRetraceCount = count;
    WiiDefer(RunRetraceCallback, (void *) (uintptr_t) count);
}

void WiiVideoConfigure(const void *mode) {
    memcpy(&sMode, mode, sizeof(sMode));
    VIDEO_Configure(&sMode);
}

/* Frame buffers narrower than the mode's are stretched out by the VI. */
void WiiVideoSetFrameWidth(uint32_t width) {
    if (width != 0 && width != sMode.fbWidth) {
        sMode.fbWidth = (u16) width;
        VIDEO_Configure(&sMode);
    }
}

void WiiVideoSetNextFramebuffer(void *xfb) { VIDEO_SetNextFramebuffer(xfb); }
void WiiVideoFlush(void) { VIDEO_Flush(); }
void WiiVideoSetBlack(int black) { VIDEO_SetBlack(black != 0); }
void WiiVideoWaitVSync(void) { VIDEO_WaitVSync(); }
uint32_t WiiVideoRetraceCount(void) { return sRetraceCount; }
/* Only an interlaced picture has real fields. libogc works the field out
 * from where the beam is, which in a progressive frame says "odd" for its
 * whole second half, so the game would wait a retrace at random. Without
 * fields, odd retraces stand in for odd fields, which keeps the game's
 * frames two retraces apart. */
uint32_t WiiVideoNextField(void) {
    return (sMode.viTVMode & 3) == VI_INTERLACE ? VIDEO_GetNextField() : sRetraceCount & 1;
}
uint32_t WiiVideoTvFormat(void) { return VIDEO_GetCurrentTvMode(); }
int WiiVideoWidescreen(void) { return CONF_GetAspectRatio() == CONF_ASPECT_16_9; }

/* Progressive scan, when the console is set to it and a component cable
 * is plugged in, as the system menu requires. */
int WiiVideoProgressive(void) { return CONF_GetProgressiveScan() > 0 && VIDEO_HaveComponentCable(); }
void WiiVideoSetRetraceCallback(void (*callback)(uint32_t)) { sRetraceCallback = callback; }

/* --- Controllers ---------------------------------------------------------- */

static volatile int sHomePressed;

/* A stick's position in the GameCube stick's units. */
static void StickFromJoystick(const joystick_t *js, s8 *x, s8 *y) {
    float mag = js->mag > 1.0f ? 1.0f : js->mag;
    float ang = js->ang * (3.14159265f / 180.0f);

    if (mag < 0.08f) {
        *x = 0;
        *y = 0;
        return;
    }
    *x = (s8) (sinf(ang) * mag * 100.0f);
    *y = (s8) (cosf(ang) * mag * 100.0f);
}

static u8 TriggerFrom(float level) {
    if (level < 0.0f) {
        level = 0.0f;
    }
    return (u8) (level > 1.0f ? 255 : level * 255.0f);
}

/* A Wii Remote standing in for the GameCube controller on its port. */
static void PadFromRemote(s32 chan, PADStatus *pad) {
    WPADData *data = WPAD_Data(chan);
    u32 held;

    if (data == NULL || data->err != WPAD_ERR_NONE) {
        return;
    }
    held = data->btns_h;
    if (held & (WPAD_BUTTON_HOME | WPAD_CLASSIC_BUTTON_HOME)) {
        sHomePressed = 1;
    }
    memset(pad, 0, sizeof(*pad));
    pad->err = PAD_ERR_NONE;
    if (data->exp.type == WPAD_EXP_CLASSIC) {
        const classic_ctrl_t *cc = &data->exp.classic;

        if (held & WPAD_CLASSIC_BUTTON_A) pad->button |= PAD_BUTTON_A;
        if (held & WPAD_CLASSIC_BUTTON_B) pad->button |= PAD_BUTTON_B;
        if (held & WPAD_CLASSIC_BUTTON_X) pad->button |= PAD_BUTTON_X;
        if (held & WPAD_CLASSIC_BUTTON_Y) pad->button |= PAD_BUTTON_Y;
        if (held & WPAD_CLASSIC_BUTTON_PLUS) pad->button |= PAD_BUTTON_START;
        if (held & (WPAD_CLASSIC_BUTTON_ZR | WPAD_CLASSIC_BUTTON_ZL)) pad->button |= PAD_TRIGGER_Z;
        if (held & WPAD_CLASSIC_BUTTON_FULL_L) pad->button |= PAD_TRIGGER_L;
        if (held & WPAD_CLASSIC_BUTTON_FULL_R) pad->button |= PAD_TRIGGER_R;
        if (held & WPAD_CLASSIC_BUTTON_UP) pad->button |= PAD_BUTTON_UP;
        if (held & WPAD_CLASSIC_BUTTON_DOWN) pad->button |= PAD_BUTTON_DOWN;
        if (held & WPAD_CLASSIC_BUTTON_LEFT) pad->button |= PAD_BUTTON_LEFT;
        if (held & WPAD_CLASSIC_BUTTON_RIGHT) pad->button |= PAD_BUTTON_RIGHT;
        StickFromJoystick(&cc->ljs, &pad->stickX, &pad->stickY);
        StickFromJoystick(&cc->rjs, &pad->substickX, &pad->substickY);
        pad->triggerL = (held & WPAD_CLASSIC_BUTTON_FULL_L) ? 255 : TriggerFrom(cc->l_shoulder);
        pad->triggerR = (held & WPAD_CLASSIC_BUTTON_FULL_R) ? 255 : TriggerFrom(cc->r_shoulder);
    } else if (data->exp.type == WPAD_EXP_NUNCHUK) {
        /* Upright, with the Nunchuk's stick as the control stick. */
        if (held & WPAD_BUTTON_A) pad->button |= PAD_BUTTON_A;
        if (held & WPAD_BUTTON_B) pad->button |= PAD_BUTTON_B;
        if (held & WPAD_NUNCHUK_BUTTON_C) pad->button |= PAD_BUTTON_X;
        if (held & WPAD_NUNCHUK_BUTTON_Z) pad->button |= PAD_TRIGGER_Z;
        if (held & WPAD_BUTTON_1) pad->button |= PAD_BUTTON_Y;
        if (held & WPAD_BUTTON_2) pad->button |= PAD_TRIGGER_R;
        if (held & WPAD_BUTTON_PLUS) pad->button |= PAD_BUTTON_START;
        if (held & WPAD_BUTTON_MINUS) pad->button |= PAD_TRIGGER_L;
        if (held & WPAD_BUTTON_UP) pad->button |= PAD_BUTTON_UP;
        if (held & WPAD_BUTTON_DOWN) pad->button |= PAD_BUTTON_DOWN;
        if (held & WPAD_BUTTON_LEFT) pad->button |= PAD_BUTTON_LEFT;
        if (held & WPAD_BUTTON_RIGHT) pad->button |= PAD_BUTTON_RIGHT;
        StickFromJoystick(&data->exp.nunchuk.js, &pad->stickX, &pad->stickY);
    } else {
        /* Held sideways: the d-pad is the control stick. */
        if (held & WPAD_BUTTON_2) pad->button |= PAD_BUTTON_A;
        if (held & WPAD_BUTTON_1) pad->button |= PAD_BUTTON_B;
        if (held & WPAD_BUTTON_A) pad->button |= PAD_BUTTON_X;
        if (held & WPAD_BUTTON_B) pad->button |= PAD_TRIGGER_Z;
        if (held & WPAD_BUTTON_PLUS) pad->button |= PAD_BUTTON_START;
        if (held & WPAD_BUTTON_MINUS) pad->button |= PAD_BUTTON_Y;
        if (held & WPAD_BUTTON_UP) pad->stickX = -100;
        if (held & WPAD_BUTTON_DOWN) pad->stickX = 100;
        if (held & WPAD_BUTTON_LEFT) pad->stickY = -100;
        if (held & WPAD_BUTTON_RIGHT) pad->stickY = 100;
    }
    if (pad->button & PAD_TRIGGER_L) {
        pad->triggerL = 255;
    }
    if (pad->button & PAD_TRIGGER_R) {
        pad->triggerR = 255;
    }
}

static PADStatus sLastPads[PAD_CHANMAX];
static BOOL sRemoteInUse[PAD_CHANMAX];

void WiiPadRead(void *status) {
    PADStatus *pads = status;
    u32 resetMask = 0;
    s32 chan;

    PAD_Read(pads);
    WPAD_ScanPads();
    for (chan = 0; chan < PAD_CHANMAX; chan++) {
        /* A read between two of the controller's polls has no new data and
         * comes back zeroed: keep the last state the controller sent, or
         * the stick reads as centred and held buttons as tapped. */
        if (pads[chan].err == PAD_ERR_TRANSFER) {
            if (sLastPads[chan].err == PAD_ERR_NONE) {
                pads[chan] = sLastPads[chan];
            }
        } else {
            sLastPads[chan] = pads[chan];
        }
        sRemoteInUse[chan] = pads[chan].err == PAD_ERR_NO_CONTROLLER;
        if (sRemoteInUse[chan]) {
            /* Keep probing the empty port: a GameCube controller that wasn't
             * ready at boot or was plugged in later only shows up after a
             * reset, and the game won't ask for one while a Wii Remote is
             * standing in on that port. */
            resetMask |= PAD_CHAN0_BIT >> chan;
            PadFromRemote(chan, &pads[chan]);
        }
    }
    if (resetMask != 0) {
        PAD_Reset(resetMask);
    }
}

void WiiPadReset(uint32_t mask) { PAD_Reset(mask); }

void WiiPadMotor(int32_t chan, uint32_t command) {
    PAD_ControlMotor(chan, command);
    /* The Wii Remote only rumbles while it's the controller on that port. */
    WPAD_Rumble(chan, command == PAD_MOTOR_RUMBLE && sRemoteInUse[chan]);
}

int WiiHomePressed(void) { return sHomePressed; }
int WiiResetPressed(void) { return sResetPressed; }
int WiiPowerPressed(void) { return sPowerPressed; }

/* --- Audio ------------------------------------------------------------------- */

static void (*sDmaCallback)(void);

static void RunDmaCallback(void *arg) {
    (void) arg;
    if (sDmaCallback != NULL) {
        sDmaCallback();
    }
}

static void OnDma(void) { WiiDefer(RunDmaCallback, NULL); }

void WiiAudioInit(void) {
    AUDIO_Init(NULL);
    AUDIO_RegisterDMACallback(OnDma);
}

void WiiAudioInitDMA(uint32_t start, uint32_t length) { AUDIO_InitDMA((u32) MEM_PHYSICAL_TO_K0(start), length); }
void WiiAudioStartDMA(void) { AUDIO_StartDMA(); }
void WiiAudioStopDMA(void) { AUDIO_StopDMA(); }
uint32_t WiiAudioDMAStart(void) { return AUDIO_GetDMAStartAddr(); }
void WiiAudioSetRate32k(int rate32k) { AUDIO_SetDSPSampleRate(rate32k ? AI_SAMPLERATE_32KHZ : AI_SAMPLERATE_48KHZ); }
void WiiAudioSetDMACallback(void (*callback)(void)) { sDmaCallback = callback; }

/* --- DSP ------------------------------------------------------------------- */

typedef struct DspTaskPair {
    dsptask_t task;
    WiiDspTask *wii;
} DspTaskPair;

static DspTaskPair sDspTasks[4];

typedef enum DspEvent { DSP_EVENT_INIT, DSP_EVENT_RESUME, DSP_EVENT_DONE, DSP_EVENT_REQUEST } DspEvent;

static void RunDspCallback(WiiDspTask *wii, DspEvent event) {
    void (*callback)(void *) = NULL;

    switch (event) {
    case DSP_EVENT_INIT: callback = wii->initCallback; break;
    case DSP_EVENT_RESUME: callback = wii->resumeCallback; break;
    case DSP_EVENT_DONE: callback = wii->doneCallback; break;
    case DSP_EVENT_REQUEST: callback = wii->requestCallback; break;
    }
    if (callback != NULL) {
        callback(wii->owner);
    }
}

static DspTaskPair *PairOf(dsptask_t *task) { return (DspTaskPair *) task; }

static void RunDspInit(void *pair) { RunDspCallback(((DspTaskPair *) pair)->wii, DSP_EVENT_INIT); }
static void RunDspResume(void *pair) { RunDspCallback(((DspTaskPair *) pair)->wii, DSP_EVENT_RESUME); }
static void RunDspDone(void *pair) { RunDspCallback(((DspTaskPair *) pair)->wii, DSP_EVENT_DONE); }
static void RunDspRequest(void *pair) { RunDspCallback(((DspTaskPair *) pair)->wii, DSP_EVENT_REQUEST); }

static void OnDspInit(dsptask_t *task) { WiiDefer(RunDspInit, PairOf(task)); }
static void OnDspResume(dsptask_t *task) { WiiDefer(RunDspResume, PairOf(task)); }
static void OnDspDone(dsptask_t *task) { WiiDefer(RunDspDone, PairOf(task)); }
static void OnDspRequest(dsptask_t *task) { WiiDefer(RunDspRequest, PairOf(task)); }

void WiiDspInit(void) { DSP_Init(); }

void WiiDspAddTask(WiiDspTask *wii) {
    DspTaskPair *pair = NULL;
    u32 i;

    for (i = 0; i < sizeof(sDspTasks) / sizeof(sDspTasks[0]); i++) {
        if (sDspTasks[i].wii == NULL || sDspTasks[i].wii == wii) {
            pair = &sDspTasks[i];
            break;
        }
    }
    if (pair == NULL) {
        WiiSysFatal("Too many DSP tasks.");
        return;
    }
    memset(&pair->task, 0, sizeof(pair->task));
    pair->wii = wii;
    pair->task.prio = wii->priority;
    pair->task.iram_maddr = wii->iramMem;
    pair->task.iram_len = wii->iramLength;
    pair->task.iram_addr = wii->iramAddr;
    pair->task.dram_maddr = wii->dramMem;
    pair->task.dram_len = wii->dramLength;
    pair->task.dram_addr = wii->dramAddr;
    pair->task.init_vec = wii->initVector;
    pair->task.resume_vec = wii->resumeVector;
    pair->task.init_cb = wii->initCallback != NULL ? OnDspInit : NULL;
    pair->task.res_cb = wii->resumeCallback != NULL ? OnDspResume : NULL;
    pair->task.done_cb = wii->doneCallback != NULL ? OnDspDone : NULL;
    pair->task.req_cb = wii->requestCallback != NULL ? OnDspRequest : NULL;
    DSP_AddTask(&pair->task);
}

uint32_t WiiDspCheckMailTo(void) { return DSP_CheckMailTo(); }
uint32_t WiiDspCheckMailFrom(void) { return DSP_CheckMailFrom(); }
uint32_t WiiDspReadMailFrom(void) { return DSP_ReadMailFrom(); }
void WiiDspSendMailTo(uint32_t mail) { DSP_SendMailTo(mail); }
uint32_t WiiDspReadCPUToDSPMbox(void) { return DSP_ReadCPUtoDSP(); }
void WiiDspAssertInt(void) { DSP_AssertInt(); }
uint32_t WiiDspDMAStatus(void) { return DSP_GetDMAStatus(); }
void WiiDspReset(void) { DSP_Reset(); }
void WiiDspHalt(void) { DSP_Halt(); }

/* --- The disc drive ----------------------------------------------------------
 * A GameCube disc is read with the drive's own read command, as the
 * GameCube does: the Wii's drive interface only lets programs read the
 * start of a disc through IOS. That takes the Homebrew Channel's hardware
 * access (meta.xml's <ahb_access/>), which leaves the drive's registers
 * open to us. */

#define DI_REGS ((volatile u32 *) 0xCD806000)
#define DI_SR 0
#define DI_CVR 1
#define DI_CMD0 2
#define DI_CMD1 3
#define DI_CMD2 4
#define DI_MAR 5
#define DI_LENGTH 6
#define DI_CR 7
#define DI_SR_DEINT 0x04
#define DI_CR_DMA_START 0x3
#define HW_AHBPROT (*(volatile u32 *) 0xCD800064)

static u8 sDriveBuffer[0x8000] ATTRIBUTE_ALIGN(32);

/* Runs one read command into `buf`; 0 on success. `buf` and `length` must be
 * 32-byte aligned. Waits by sleeping, so other threads run meanwhile. */
static int DriveCommand(u32 command, void *buf, u32 length, u32 offset) {
    u32 waited = 0;

    DCInvalidateRange(buf, length);
    /* Clear the status, with its interrupts left off: we poll instead. */
    DI_REGS[DI_SR] = 0x54;
    DI_REGS[DI_CVR] = 0;
    DI_REGS[DI_CMD0] = command;
    DI_REGS[DI_CMD1] = offset >> 2;
    DI_REGS[DI_CMD2] = length;
    DI_REGS[DI_MAR] = (u32) MEM_VIRTUAL_TO_PHYSICAL(buf);
    DI_REGS[DI_LENGTH] = length;
    DI_REGS[DI_CR] = DI_CR_DMA_START;
    while (DI_REGS[DI_CR] & 1) {
        usleep(200);
        if (++waited > 50000) {
            return -1;
        }
    }
    return (DI_REGS[DI_SR] & DI_SR_DEINT) ? -1 : 0;
}

int WiiDriveOpen(void *id32) {
    u32 waited;

    if (HW_AHBPROT != 0xFFFFFFFF) {
        return 0;
    }
    /* With a disc just put in, let IOS spin the drive up and read it. */
    if (DriveCommand(0xA8000040, sDriveBuffer, 32, 0) != 0) {
        DI_Init();
        DI_Mount();
        for (waited = 0; (DI_GetStatus() & DVD_INIT) && waited < 1500; waited++) {
            usleep(10000);
        }
        if (DriveCommand(0xA8000040, sDriveBuffer, 32, 0) != 0) {
            return 0;
        }
    }
    memcpy(id32, sDriveBuffer, 32);
    return 1;
}

int32_t WiiDriveRead(void *addr, int32_t length, uint32_t offset) {
    u8 *out = addr;
    int32_t done = 0;

    /* Read whole 32-byte blocks into our own buffer and copy out what was
     * asked for, so any address, length and offset work. */
    while (done < length) {
        u32 start = offset & ~31u;
        u32 skip = offset - start;
        u32 want = (u32) (length - done);
        u32 chunk = skip + want > sizeof(sDriveBuffer) ? sizeof(sDriveBuffer) : (skip + want + 31) & ~31u;
        u32 copy = chunk - skip < want ? chunk - skip : want;

        if (DriveCommand(0xA8000000, sDriveBuffer, chunk, start) != 0) {
            return done > 0 ? done : -1;
        }
        memcpy(out + done, sDriveBuffer + skip, copy);
        done += (int32_t) copy;
        offset += copy;
    }
    return done;
}

/* --- The memory card in slot A ---------------------------------------------
 * Directory entries pass through as the card holds them: 64 bytes, the
 * layout of the SDK's CARDDir. */

static u8 sCardWorkArea[CARD_WORKAREA_SIZE] ATTRIBUTE_ALIGN(32);

int32_t WiiCardProbe(int32_t *memSize, int32_t *sectorSize) {
    static int sInited;

    if (!sInited) {
        sInited = 1;
        CARD_Init("GKRE", "B2");
    }
    return CARD_ProbeEx(0, memSize, sectorSize);
}

int32_t WiiCardMount(void) { return CARD_Mount(0, sCardWorkArea, NULL); }
int32_t WiiCardUnmount(void) { return CARD_Unmount(0); }
int32_t WiiCardFormat(void) { return CARD_Format(0); }

int32_t WiiCardGetEntry(int32_t fileNo, void *entry) { return CARD_GetStatusEx(0, fileNo, entry); }
int32_t WiiCardSetEntry(int32_t fileNo, void *entry) { return CARD_SetStatusEx(0, fileNo, entry); }

int32_t WiiCardFreeBlocks(uint32_t *blocks) {
    u16 free;
    s32 result = CARD_GetFreeBlocks(0, &free);

    *blocks = free;
    return result;
}

int32_t WiiCardCreate(const char *name, uint32_t size, int32_t *fileNo) {
    card_file file;
    s32 result = CARD_Create(0, name, size, &file);

    if (result >= 0) {
        *fileNo = file.filenum;
        CARD_Close(&file);
    }
    return result;
}

int32_t WiiCardDelete(const char *name) { return CARD_Delete(0, name); }

/* Reads or writes part of the file `name`, in whole sectors. */
/* The card's DMA only reaches MEM1, so transfers go through a buffer there. */
int32_t WiiCardTransfer(const char *name, void *buf, uint32_t length, uint32_t offset, int write) {
    card_file file;
    u8 *bounce;
    s32 result = CARD_Open(0, name, &file);

    if (result < 0) {
        return result;
    }
    bounce = memalign(32, length);
    if (bounce == NULL) {
        CARD_Close(&file);
        return CARD_ERROR_INSSPACE;
    }
    if (write) {
        memcpy(bounce, buf, length);
        DCFlushRange(bounce, length);
        result = CARD_Write(&file, bounce, length, offset);
    } else {
        DCInvalidateRange(bounce, length);
        result = CARD_Read(&file, bounce, length, offset);
        DCInvalidateRange(bounce, length);
        memcpy(buf, bounce, length);
    }
    free(bounce);
    CARD_Close(&file);
    return result;
}

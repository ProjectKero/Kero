/* The Wii build's system layer, on libogc: see wii_sys.h. This is the only
 * file that includes libogc's headers. */
#include <gccore.h>
#include <fat.h>
#include <math.h>
#include <ogc/lwp_watchdog.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
        fflush(sLogFile);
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

/* --- Time and memory ------------------------------------------------------- */

uint64_t WiiTime(void) { return gettime(); }

void *WiiArena1Lo(void) { return SYS_GetArena1Lo(); }
void *WiiArena1Hi(void) { return SYS_GetArena1Hi(); }
void WiiSetArena1Lo(void *lo) { SYS_SetArena1Lo(lo); }
void WiiSetArena1Hi(void *hi) { SYS_SetArena1Hi(hi); }
void *WiiArena2Lo(void) { return SYS_GetArena2Lo(); }
void *WiiArena2Hi(void) { return SYS_GetArena2Hi(); }
void WiiSetArena2Lo(void *lo) { SYS_SetArena2Lo(lo); }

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

void WiiVideoSetNextFramebuffer(void *xfb) { VIDEO_SetNextFramebuffer(xfb); }
void WiiVideoFlush(void) { VIDEO_Flush(); }
void WiiVideoSetBlack(int black) { VIDEO_SetBlack(black != 0); }
void WiiVideoWaitVSync(void) { VIDEO_WaitVSync(); }
uint32_t WiiVideoRetraceCount(void) { return sRetraceCount; }
uint32_t WiiVideoNextField(void) { return VIDEO_GetNextField(); }
uint32_t WiiVideoTvFormat(void) { return VIDEO_GetCurrentTvMode(); }
int WiiVideoWidescreen(void) { return CONF_GetAspectRatio() == CONF_ASPECT_16_9; }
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

void WiiPadRead(void *status) {
    PADStatus *pads = status;
    s32 chan;

    PAD_Read(pads);
    WPAD_ScanPads();
    for (chan = 0; chan < PAD_CHANMAX; chan++) {
        if (pads[chan].err == PAD_ERR_NO_CONTROLLER) {
            PadFromRemote(chan, &pads[chan]);
        }
    }
}

void WiiPadReset(uint32_t mask) { PAD_Reset(mask); }

void WiiPadMotor(int32_t chan, uint32_t command) {
    PAD_ControlMotor(chan, command);
    WPAD_Rumble(chan, command == PAD_MOTOR_RUMBLE);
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

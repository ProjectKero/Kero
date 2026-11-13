/* The DSP for the port. MusyX runs the AX microcode on the console: every
 * 5ms frame the CPU builds a command list (salBuildCommandList) and mails
 * its address, and the DSP mixes the voices' parameter blocks (_PB) into
 * 32kHz buffers, hands the aux buses to the CPU for its effects, and writes
 * the final stereo frame to the AI buffer. Here the command list runs on
 * the CPU when the address mail arrives.
 *
 * Sample data lives in ARAM, which Aurora keeps in a host buffer. The
 * parameter blocks and the mix buffers are in main memory in the port's own
 * byte order, since MusyX writes them as C structs and arrays. */
#include <dolphin/ar.h>
#include <dolphin/dsp.h>
#include <string.h>

#include "musyx/voice.h"
#include "musyx/dspvoice.h"
#include "game/PortHooks.h"
#include "port.h"

#define FRAME_MS 5
#define MS_SAMPLES 32
#define FRAME_SAMPLES (FRAME_MS * MS_SAMPLES)

/* The nine mix buffers, in the order the setup and upload commands use. */
enum { MAIN_L, MAIN_R, MAIN_S, AUXA_L, AUXA_R, AUXA_S, AUXB_L, AUXB_R, AUXB_S, BUFFER_COUNT };

static s32 sMix[BUFFER_COUNT][FRAME_SAMPLES];

/* Main memory at an address the CPU gave the DSP (DSP_MRAM_ADDR). */
static inline void *DspMram(u32 addr) {
#ifdef KERO_PORT_64BIT
    return PortPtrFromOffset((s32) addr);
#else
    return (void *) (uintptr_t) addr;
#endif
}

static inline void *HiLo(u16 hi, u16 lo) { return DspMram(((u32) hi << 16) | lo); }

static inline s16 ClampS16(s32 value) {
    if (value > 0x7FFF) {
        return 0x7FFF;
    }
    if (value < -0x8000) {
        return -0x8000;
    }
    return (s16) value;
}

/* SETUP: starts the frame's mix buffers at each buffer's depop level,
 * ramping by its delta (the studio parameter block, _SPB). Each level is a
 * word the CPU stores whole (DoDepopFade), so it is read whole. */
static void SetupProcessing(const u16 *spb) {
    s32 b;
    s32 i;

    for (b = 0; b < BUFFER_COUNT; b++) {
        s32 value;
        s16 delta = (s16) spb[b * 3 + 2];

        memcpy(&value, &spb[b * 3], sizeof(value));

        for (i = 0; i < FRAME_SAMPLES; i++) {
            sMix[b][i] = value + i * delta;
        }
    }
}

/* DL_AND_VOL_MIX: mixes another studio's main L/R/S into this one's main,
 * aux A and aux B buses at the three volumes. */
static void DownloadAndMixWithVolume(const s32 *lrs, u16 volMain, u16 volAuxA, u16 volAuxB) {
    const u16 volumes[3] = {volMain, volAuxA, volAuxB};
    s32 bus;
    s32 ch;
    s32 i;

    for (bus = 0; bus < 3; bus++) {
        for (ch = 0; ch < 3; ch++) {
            const s32 *in = lrs + ch * FRAME_SAMPLES;
            s32 *out = sMix[bus * 3 + ch];

            for (i = 0; i < FRAME_SAMPLES; i++) {
                out[i] += (s32) (((s64) in[i] * volumes[bus]) >> 15);
            }
        }
    }
}

/* The sample reader (the DSP's accelerator): ARAM addresses count in units
 * of the sample format, nibbles for ADPCM. An ADPCM frame is 16 nibbles,
 * a header byte (predictor and scale) and 14 samples. */
typedef struct SampleReader {
    _PB *pb;
    const u8 *aram;
    u32 start;
    u32 end;
    u32 cur;
    u16 format;
    s16 yn1;
    s16 yn2;
    u16 predScale;
    BOOL stopped;
} SampleReader;

static void ReaderSetup(SampleReader *r, _PB *pb) {
    r->pb = pb;
    r->aram = ARGetStorageAddress();
    r->start = (((u32) pb->addr.loopAddressHi << 16) | pb->addr.loopAddressLo) & 0x3FFFFFFF;
    r->end = (((u32) pb->addr.endAddressHi << 16) | pb->addr.endAddressLo) & 0x3FFFFFFF;
    r->cur = (((u32) pb->addr.currentAddressHi << 16) | pb->addr.currentAddressLo) & 0xBFFFFFFF;
    r->format = pb->addr.format;
    r->yn1 = (s16) pb->adpcm.yn1;
    r->yn2 = (s16) pb->adpcm.yn2;
    r->predScale = pb->adpcm.pred_scale & 0x7F;
    r->stopped = FALSE;
}

static void ReaderStore(const SampleReader *r, _PB *pb) {
    pb->addr.currentAddressHi = (u16) (r->cur >> 16);
    pb->addr.currentAddressLo = (u16) r->cur;
    pb->adpcm.yn1 = (u16) r->yn1;
    pb->adpcm.yn2 = (u16) r->yn2;
    pb->adpcm.pred_scale = r->predScale;
}

static inline u8 AramByte(const SampleReader *r, u32 address) {
    return address < 0x1000000 ? r->aram[address] : 0;
}

/* The sample ran past its end: loop back, or stop the voice. A stream
 * keeps its decoder history across the loop and counts the pass. */
static void ReaderEndReached(SampleReader *r) {
    _PB *pb = r->pb;

    r->cur = r->start;
    if (pb->addr.loopFlag) {
        r->predScale = pb->adpcmLoop.loop_pred_scale & 0x7F;
        if (pb->loopType != 1) {
            r->yn1 = (s16) pb->adpcmLoop.loop_yn1;
            r->yn2 = (s16) pb->adpcmLoop.loop_yn2;
        } else {
            pb->streamLoopCnt++;
        }
    } else {
        pb->state = 0;
        r->stopped = TRUE;
    }
}

static s16 ReadSample(SampleReader *r) {
    const _PB *pb = r->pb;
    u32 size = r->format & 3;
    u32 decode = (r->format >> 2) & 3;
    u32 step = 2;
    s32 raw;
    s32 value;

    if (r->stopped) {
        return 0;
    }
    switch (size) {
    case 0: {
        u8 byte = AramByte(r, r->cur >> 1);

        raw = (r->cur & 1) ? (byte & 0xF) : (byte >> 4);
        break;
    }
    case 1:
        raw = AramByte(r, r->cur);
        break;
    default:
        raw = (AramByte(r, r->cur * 2) << 8) | AramByte(r, r->cur * 2 + 1);
        break;
    }
    if (decode == 0) {
        s32 coef = (r->predScale >> 4) & 7;
        s32 c1 = (s16) pb->adpcm.a[coef][0];
        s32 c2 = (s16) pb->adpcm.a[coef][1];

        if (raw >= 8) {
            raw -= 16;
        }
        value = ClampS16((raw << (r->predScale & 0xF)) + ((0x400 + c1 * r->yn1 + c2 * r->yn2) >> 11));
        r->yn2 = r->yn1;
        r->yn1 = (s16) value;
        r->cur++;
        if ((r->end & 0xF) == 0 && r->cur == r->end) {
            r->cur = r->start + 1;
        } else if ((r->end & 0xF) == 1 && r->cur == r->end - 1) {
            r->cur = r->start;
        } else if ((r->cur & 0xF) == 0) {
            r->predScale = AramByte(r, (r->cur & ~0xFu) >> 1) & 0x7F;
            r->cur += 2;
            step += 2;
        }
    } else {
        static const u8 kGainShift[4] = {11, 0, 16, 0};
        u32 shift = kGainShift[(r->format >> 4) & 3];

        value = (s16) (((s32) (s16) pb->adpcm.gain * (s16) raw) >> shift);
        r->yn2 = r->yn1;
        r->yn1 = (s16) value;
        r->cur++;
    }
    if (r->cur == r->end + step - 1) {
        ReaderEndReached(r);
    }
    return (s16) value;
}

/* Resamples the voice into `count` output samples at its pitch ratio
 * (16.16). The last four input samples carry over between calls; the
 * output point lies between the middle two. */
static void ReadResampled(SampleReader *r, _PB *pb, s16 *out, u32 count) {
    u32 ratio = ((u32) pb->src.ratioHi << 16) | pb->src.ratioLo;
    u32 pos = pb->src.currentAddressFrac;
    s16 *hist = (s16 *) pb->src.last_samples;
    u32 i;

    if (pb->srcSelect == 2) {
        for (i = 0; i < count; i++) {
            out[i] = ReadSample(r);
        }
        if (count >= 4) {
            memcpy(hist, out + count - 4, 4 * sizeof(s16));
        }
        return;
    }
    for (i = 0; i < count; i++) {
        s32 frac;

        pos += ratio;
        while (pos >= 0x10000) {
            hist[0] = hist[1];
            hist[1] = hist[2];
            hist[2] = hist[3];
            hist[3] = ReadSample(r);
            pos -= 0x10000;
        }
        frac = (s32) (pos & 0xFFFF);
        if (pb->srcSelect == 1) {
            out[i] = (s16) ((hist[1] * (0x10000 - frac) + hist[2] * frac) >> 16);
        } else {
            /* Cubic (Catmull-Rom) through the four samples. */
            float t = frac / 65536.0f;
            float p0 = hist[0], p1 = hist[1], p2 = hist[2], p3 = hist[3];
            float v = p1 + 0.5f * t * (p2 - p0 + t * (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3 + t * (3.0f * (p1 - p2) + p3 - p0)));

            out[i] = ClampS16((s32) v);
        }
    }
    pb->src.currentAddressFrac = (u16) pos;
}

static void MixAdd(s32 *out, const s16 *in, u32 count, u16 *volume, u16 delta, u16 *dpop, BOOL ramp) {
    u32 i;

    if (!ramp) {
        delta = 0;
    }
    for (i = 0; i < count; i++) {
        s16 sample = ClampS16(((s32) in[i] * *volume) >> 15);

        out[i] += sample;
        *volume += delta;
        *dpop = (u16) sample;
    }
}

/* One millisecond of one voice. The mixer control word of this microcode:
 * 1 aux A, 2 aux B, 4 surround, 8 ramp the volumes, 0x10 Dolby Pro Logic II
 * (main L/R always mix). */
static void ProcessVoiceMs(_PB *pb, u32 offset) {
    u16 ctrl = pb->mixerCtrl;
    BOOL ramp = (ctrl & 8) != 0;
    BOOL auxA;
    BOOL auxB;
    BOOL surround;
    SampleReader reader;
    s16 samples[MS_SAMPLES];
    _PBMIX *m = &pb->mix;
    _PBDPOP *d = &pb->dpop;
    u32 i;

    if (pb->state != 1) {
        return;
    }
    if (ctrl & 0x10) {
        auxB = (ctrl & 6) == 0;
        auxA = (ctrl & 7) == 1;
        surround = FALSE;
    } else {
        auxA = (ctrl & 1) != 0;
        auxB = (ctrl & 2) != 0;
        surround = (ctrl & 4) != 0;
    }
    ReaderSetup(&reader, pb);
    ReadResampled(&reader, pb, samples, MS_SAMPLES);
    ReaderStore(&reader, pb);
    for (i = 0; i < MS_SAMPLES; i++) {
        samples[i] = ClampS16(((s32) samples[i] * (s16) pb->ve.currentVolume) >> 15);
        pb->ve.currentVolume += pb->ve.currentDelta;
    }
    MixAdd(&sMix[MAIN_L][offset], samples, MS_SAMPLES, &m->vL, m->vDeltaL, &d->aL, ramp);
    MixAdd(&sMix[MAIN_R][offset], samples, MS_SAMPLES, &m->vR, m->vDeltaR, &d->aR, ramp);
    if (surround) {
        MixAdd(&sMix[MAIN_S][offset], samples, MS_SAMPLES, &m->vS, m->vDeltaS, &d->aS, ramp);
    }
    if (auxA) {
        MixAdd(&sMix[AUXA_L][offset], samples, MS_SAMPLES, &m->vAuxAL, m->vDeltaAuxAL, &d->aAuxAL, ramp);
        MixAdd(&sMix[AUXA_R][offset], samples, MS_SAMPLES, &m->vAuxAR, m->vDeltaAuxAR, &d->aAuxAR, ramp);
        if (surround || (ctrl & 0x10)) {
            MixAdd(&sMix[AUXA_S][offset], samples, MS_SAMPLES, &m->vAuxAS, m->vDeltaAuxAS, &d->aAuxAS, ramp);
        }
    }
    if (auxB) {
        MixAdd(&sMix[AUXB_L][offset], samples, MS_SAMPLES, &m->vAuxBL, m->vDeltaAuxBL, &d->aAuxBL, ramp);
        MixAdd(&sMix[AUXB_R][offset], samples, MS_SAMPLES, &m->vAuxBR, m->vDeltaAuxBR, &d->aAuxBR, ramp);
        if (surround) {
            MixAdd(&sMix[AUXB_S][offset], samples, MS_SAMPLES, &m->vAuxBS, m->vDeltaAuxBS, &d->aAuxBS, ramp);
        }
    }
}

/* PROCESS: every voice in the parameter block list, a millisecond at a
 * time. Before each millisecond the voice's queued updates for it are
 * written into its block (pairs of word offset and value). */
static void ProcessPBList(_PB *pb) {
    while (pb != NULL) {
        const u16 *updates = HiLo(pb->update.dataHi, pb->update.dataLo);
        u32 next = 0;
        s32 ms;

        for (ms = 0; ms < FRAME_MS; ms++) {
            u32 n;

            for (n = 0; n < pb->update.updNum[ms] && updates != NULL; n++, next++) {
                u16 word = updates[next * 2];

                if (word < sizeof(_PB) / sizeof(u16)) {
                    ((u16 *) pb)[word] = updates[next * 2 + 1];
                }
            }
            ProcessVoiceMs(pb, ms * MS_SAMPLES);
        }
        pb = HiLo(pb->nextHi, pb->nextLo);
    }
}

static void Upload(s32 *dst, s32 first, s32 count) {
    s32 b;

    for (b = 0; b < count; b++) {
        memcpy(dst + b * FRAME_SAMPLES, sMix[first + b], sizeof(sMix[0]));
    }
}

/* MIX_AUXA/MIX_AUXB: hands an aux bus's L/R/S to the CPU (when `write` is
 * set) and adds the CPU's processed output from `read` into the main bus. */
static void MixAuxSamples(s32 first, s32 *write, const s32 *read) {
    s32 b;
    s32 i;

    if (write != NULL) {
        Upload(write, first, 3);
    }
    for (b = 0; b < 3; b++) {
        for (i = 0; i < FRAME_SAMPLES; i++) {
            sMix[MAIN_L + b][i] += read[b * FRAME_SAMPLES + i];
        }
    }
}

/* MIX_AUXB_LR (Pro Logic II): hands aux B L/R to the CPU and replaces it
 * with the CPU's output, which also goes into main L/R. */
static void MixAuxBLR(s32 *write, const s32 *read) {
    s32 b;
    s32 i;

    Upload(write, AUXB_L, 2);
    for (b = 0; b < 2; b++) {
        for (i = 0; i < FRAME_SAMPLES; i++) {
            sMix[AUXB_L + b][i] = read[b * FRAME_SAMPLES + i];
            sMix[MAIN_L + b][i] += read[b * FRAME_SAMPLES + i];
        }
    }
}

/* SET_OPPOSITE_LR: starts the main bus from the previous frame's surround,
 * out of phase between left and right (matrixed surround). */
static void SetOppositeLR(const s32 *surround) {
    s32 i;

    for (i = 0; i < FRAME_SAMPLES; i++) {
        sMix[MAIN_L][i] = -surround[i];
        sMix[MAIN_R][i] = surround[i];
        sMix[MAIN_S][i] = 0;
    }
}

/* OUTPUT: keeps the surround for the next frame and writes the frame to
 * the AI buffer as 16-bit (right, left) pairs. */
static void OutputSamples(s32 *surround, s16 *out) {
    s32 i;

    memcpy(surround, sMix[MAIN_S], sizeof(sMix[0]));
    for (i = 0; i < FRAME_SAMPLES; i++) {
        out[i * 2] = ClampS16(sMix[MAIN_R][i]);
        out[i * 2 + 1] = ClampS16(sMix[MAIN_L][i]);
    }
}

static void RunCommandList(const u16 *cmd) {
    _PB *pb = NULL;

    for (;;) {
        switch (*cmd++) {
        case 0: /* SETUP */
            SetupProcessing(HiLo(cmd[0], cmd[1]));
            cmd += 2;
            break;
        case 1: /* DL_AND_VOL_MIX */
            DownloadAndMixWithVolume(HiLo(cmd[0], cmd[1]), cmd[2], cmd[3], cmd[4]);
            cmd += 5;
            break;
        case 2: /* PB_ADDR */
            pb = HiLo(cmd[0], cmd[1]);
            cmd += 2;
            break;
        case 3: /* PROCESS */
            ProcessPBList(pb);
            break;
        case 4: /* MIX_AUXA */
        case 5: /* MIX_AUXB */
            MixAuxSamples(cmd[-1] == 4 ? AUXA_L : AUXB_L, HiLo(cmd[0], cmd[1]), HiLo(cmd[2], cmd[3]));
            cmd += 4;
            break;
        case 6: /* UPLOAD_LRS */
            Upload(HiLo(cmd[0], cmd[1]), MAIN_L, 3);
            cmd += 2;
            break;
        case 9: /* MIX_AUXB_NOWRITE */
            MixAuxSamples(AUXB_L, NULL, HiLo(cmd[0], cmd[1]));
            cmd += 2;
            break;
        case 13: /* MORE */
            cmd = HiLo(cmd[0], cmd[1]);
            break;
        case 14: /* OUTPUT */
            OutputSamples(HiLo(cmd[0], cmd[1]), HiLo(cmd[2], cmd[3]));
            cmd += 4;
            break;
        case 15: /* END */
            return;
        case 16: /* MIX_AUXB_LR */
            MixAuxBLR(HiLo(cmd[0], cmd[1]), HiLo(cmd[2], cmd[3]));
            cmd += 4;
            break;
        case 17: /* SET_OPPOSITE_LR */
            SetOppositeLR(HiLo(cmd[0], cmd[1]));
            cmd += 2;
            break;
        default:
            PortLog("DSP: unknown command %04x", cmd[-1]);
            return;
        }
    }
}

/* The DSP task interface. There is one task, the microcode MusyX loads.
 * Its start is reported by an interrupt, taken once the CPU has interrupts
 * on (MusyX waits for it with them on). A command list mail pair runs the
 * list, after which the task yields back to the CPU as the microcode does. */
static DSPTaskInfo *sTask;
static BOOL sExpectAddress;
static BOOL sInitPending;

void PortDspInterrupt(void) {
    if (sInitPending) {
        sInitPending = FALSE;
        if (sTask->init_cb != NULL) {
            sTask->init_cb(sTask);
        }
    }
}

void DSPInit(void) {}
BOOL DSPCheckInit(void) { return TRUE; }
u32 DSPCheckMailToDSP(void) { return 0; }
u32 DSPCheckMailFromDSP(void) { return 0; }
u32 DSPGetDMAStatus(void) { return 0; }
void DSPHalt(void) {}
void DSPReset(void) {}

DSPTaskInfo *DSPAddTask(DSPTaskInfo *task) {
    sTask = task;
    sInitPending = TRUE;
    return task;
}

void DSPSendMailToDSP(u32 mail) {
    if (!sExpectAddress) {
        sExpectAddress = (mail & 0xFFFF0000) == 0xBABE0000;
        return;
    }
    sExpectAddress = FALSE;
    RunCommandList(DspMram(mail));
    if (sTask != NULL && sTask->res_cb != NULL) {
        sTask->res_cb(sTask);
    }
}

void PPCSync(void) {}

/* ARAM below this belongs to the system; MusyX starts its zero buffer and
 * sample data here. */
u32 ARGetBaseAddress(void) { return 0x4000; }

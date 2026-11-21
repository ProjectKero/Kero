#ifndef _MUSYX_HARDWARE
#define _MUSYX_HARDWARE

#include "musyx/musyx.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The address the DSP is given for main memory at `ptr`: the address itself
 * on the GameCube, its offset from the start of main memory where a pointer
 * is wider than 32 bits (see PortOffsetFromPtr), and its physical address on
 * the Wii, whose DSP also reaches MEM2. */
#ifdef KERO_PORT_64BIT
#define DSP_MRAM_ADDR(ptr) ((u32)PortOffsetFromPtr(ptr))
#elif defined(KERO_PORT_WII)
#define DSP_MRAM_ADDR(ptr) ((u32)(ptr) & 0x3FFFFFFF)
#else
#define DSP_MRAM_ADDR(ptr) ((u32)(ptr))
#endif

#define HW_MAX_STREAM_BUFFERS 64
#define HW_STREAM_BUFFER_INVALID 0xFF

// Notifications delivered through SND_MESSAGE_CALLBACK.
#define HW_MESSAGE_SAMPLE_END 0
#define HW_MESSAGE_VOICE_KILL 1
#define HW_MESSAGE_VIRTUAL_SAMPLE_START 2
#define HW_MESSAGE_VIRTUAL_SAMPLE_END 3

typedef struct DSPADPCMblock {
  // total size: 0x6
  signed short Y0;        // offset 0x0, size 0x2
  signed short Y1;        // offset 0x2, size 0x2
  unsigned char PS;       // offset 0x4, size 0x1
  unsigned char reserved; // offset 0x5, size 0x1
} DSPADPCMblock;
typedef struct DSPADPCMplusInfo {
  // total size: 0x2E
  unsigned short numCoef;     // offset 0x0, size 0x2
  unsigned char initialPS;    // offset 0x2, size 0x1
  unsigned char loopPS;       // offset 0x3, size 0x1
  signed short loopY0;        // offset 0x4, size 0x2
  signed short loopY1;        // offset 0x6, size 0x2
  signed short coefTab[8][2]; // offset 0x8, size 0x20
  DSPADPCMblock blk[1];       // offset 0x28, size 0x6
} DSPADPCMplusInfo;

typedef struct ARAMInfo {
  // total size: 0xC
  u32 aramBase;  // offset 0x0, size 0x4
  u32 aramTop;   // offset 0x4, size 0x4
  u32 aramWrite; // offset 0x8, size 0x4
} ARAMInfo;

typedef void* (*ARAMUploadCallback)(u32, u32);
typedef u32 (*SND_MESSAGE_CALLBACK)(u32, u32);

#if MUSY_VERSION <= MUSY_VERSION_CHECK(2, 0, 1)
extern SND_HOOKS salHooks;
#else
extern SND_HOOKS_EX salHooks;
#endif

u32 hwFrq2Pitch(u32 frq);
void hwOff(s32 vid);
bool hwIsStudioActive(u8 studio);
void* hwGetStreamPlayBuffer(u8 hwStreamHandle);
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
u32 hwGetStreamARAMAddr(u8 hwStreamHandle);
#endif
s32 hwInit(u32* frq, u16 numVoices, u16 numStudios, u32 flags); /* extern */
void hwExit();
void hwInitSamplePlayback(u32 v, u16 smpID, void* newsmp, u32 set_defadsr, u32 prio,
                          u32 callbackUserValue, u32 setSRC, u8 itdMode);
void hwSetVolume(u32 v, u8 table, float vol, u32 pan, u32 span, float auxa, float auxb);
void hwSetPitch(u32 v, u16 speed);
void hwInitIrq();
void hwExitIrq();
void hwEnableIrq();
void hwDisableIrq();
void* hwTransAddr(void* samples);
void hwExitStream(u8 id);
void hwSaveSample(void* header, void* data
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                  ,
                  ARAMInfo* aramInfo
#endif
);
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
u32 hwGetAvailableSampleMemory(ARAMInfo* ai);
#endif
void hwRemoveSample(void* header, void* data
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                    ,
                    ARAMInfo* aramInfo
#endif
);
bool hwGetVirtualSampleState(u32 voice);
bool hwVoiceInStartup(u32 v);
void hwBreak(s32 vid);
u32 hwGetPos(u32 v);
void hwInitSampleMem(u32 baseAddr, u32 length);
void hwExitSampleMem();
void hwSetVirtualSampleLoopBuffer(u32 voice, void* addr, u32 len);
u16 hwGetSampleID(u32 voice);
u8 hwGetSampleType(u32 voice);
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
void* hwGetSampleExtraData(u32 voice);
#endif
void hwChangeStudioMix(u8 studio, u32 isMaster);
void hwSetStreamLoopPS(u32 voice, u8 ps);
void hwFlushStream(void* base, u32 offset, u32 bytes, u8 hwStreamHandle, void (*callback)(size_t),
                   size_t user);
void hwSetSaveSampleCallback(ARAMUploadCallback callback, u32 chunckSize);
void hwSyncSampleMem();
void hwSetAUXProcessingCallbacks(u8 studio, SND_AUX_CALLBACK auxA, void* userA,
                                 SND_AUX_CALLBACK auxB, void* userB);
void hwSetMesgCallback(SND_MESSAGE_CALLBACK callback);
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
void hwSetFilter(u32 v, unsigned char mode, unsigned short coefA, unsigned short coefB);
void hwLowPassFrqToCoef(u32 frq, unsigned short* _a0, unsigned short* _b1);
void hwEnableCompressor();
void hwDisableCompressor();
#endif
void hwSetSRCType(u32 v, u8 salSRCType);
void hwSetITDMode(u32 v, u8 mode);
void hwSetPolyPhaseFilter(u32 v, u8 salCoefSel);
bool hwAddInput(u8 studio, SND_STUDIO_INPUT* in_desc);
bool hwRemoveInput(u8 studio, SND_STUDIO_INPUT* in_desc);
void hwChangeStudio(u32 v, u8 studio);
void hwDisableHRTF();
void hwStart(u32 v, u8 studio);
void hwKeyOff(u32 v);
void hwFrameDone();
void hwActivateStudio(u8 studio, bool isMaster, SND_STUDIO_TYPE type);
void hwDeactivateStudio(u8);
void hwSetPriority(u32 v, u32 prio);
u32 hwIsActive(u32);
u32 hwGlobalActivity();
void hwSetAUXProcessingCallbacks(u8 studio, SND_AUX_CALLBACK auxA, void* userA,
                                 SND_AUX_CALLBACK auxB, void* userB);
u8 hwInitStream(u32 len);
u8 hwGetTimeOffset();
u32 hwGetVirtualSampleID(u32 v);
void hwIRQEnterCritical();
void hwIRQLeaveCritical();
void hwSetADSR(u32 v, void* _adsr, u8 mode);

#ifdef __cplusplus
}
#endif

#endif // _MUSYX_HARDWARE

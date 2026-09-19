#ifndef _DOLPHIN_OS
#define _DOLPHIN_OS

#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/dvd.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/os/OSAlloc.h>
#include <dolphin/os/OSArena.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSError.h>
#include <dolphin/os/OSFont.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSMessage.h>
#include <dolphin/os/OSMutex.h>
#include <dolphin/os/OSUtil.h>
#include <dolphin/os/OSReset.h>
#include <dolphin/os/OSResetSW.h>
#include <dolphin/os/OSRtc.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/os/OSTime.h>

typedef struct OSBootInfo {
    /* 0x00 */ DVDDiskID disk_info;
    /* 0x20 */ u32 boot_code;
    /* 0x24 */ u32 version;
    /* 0x28 */ u32 memory_size;
    /* 0x2C */ u32 console_type;
    /* 0x30 */ void* arena_lo;
    /* 0x34 */ void* arena_hi;
    /* 0x38 */ void* fst_location;
    /* 0x3C */ u32 fst_max_length;
} OSBootInfo;

/* real SDK defines, verbatim (pikmin2 os.h) */
#define OS_CONSOLE_RETAIL4     0x00000004
#define OS_CONSOLE_RETAIL3     0x00000003
#define OS_CONSOLE_RETAIL2     0x00000002
#define OS_CONSOLE_RETAIL1     0x00000001
#define OS_CONSOLE_RETAIL      0x00000000
#define OS_CONSOLE_DEVHW4      0x10000007
#define OS_CONSOLE_DEVHW3      0x10000006
#define OS_CONSOLE_DEVHW2      0x10000005
#define OS_CONSOLE_DEVHW1      0x10000004
#define OS_CONSOLE_MINNOW      0x10000003
#define OS_CONSOLE_ARTHUR      0x10000002
#define OS_CONSOLE_PC_EMULATOR 0x10000001
#define OS_CONSOLE_EMULATOR    0x10000000
#define OS_CONSOLE_DEVELOPMENT 0x10000000
#define OS_CONSOLE_DEVKIT      0x10000000
#define OS_CONSOLE_TDEVKIT     0x20000000

u32 OSGetConsoleType(void);
void OSRegisterVersion(const char* version);
void OSInit(void);
void OSPanic(char* file, int line, char* msg, ...);
void OSReport(const char* fmt, ...);

/* real SDK globals/functions, verbatim (projectPiki/pikmin2 include/Dolphin/os.h
 * and OS/OSExpansion.h - exact SDK build match, see kero_pikmin2_sdk_match memory) */
/* AT_ADDRESS's bitfield-address hack is a per-TU codegen hint, not just a
 * linker-visible attribute - a plain `extern` here (no AT_ADDRESS) made
 * every TU that only sees this declaration emit wrong sda21-relative
 * addressing for a global 0x2A0000+ bytes outside the SDA window. Guarded
 * against dolphin/os/OSUtil.h's own real (correctly-annotated) definition
 * of the same symbol, which some TUs pull in first via dsp.h/card.h/
 * hw_regs.h - redeclaring it here too would conflict. */
#ifndef _DOLPHIN_OS_OSUTIL_H
extern vu16 __OSDeviceCode AT_ADDRESS(OS_BASE_CACHED | 0x30E6);
#endif
extern BOOL __OSInIPL;
u32 __OSGetDIConfig(void);
void __OSEnableBarnacle(s32 chan, u32 dev);
void OSSetWirelessID(s32 channel, u16 id);
u16 OSGetWirelessID(s32 channel);
void __OSInitAudioSystem(void);
void __OSStopAudioSystem(void);
BOOL __PADDisableRecalibration(BOOL disable);

static inline void OSInitFastCast(void)
{
    // clang-format off
#if defined(__MWERKS__) && !defined(PERMUTER)
    /* PERMUTER guard: decomp-permuter's pycparser-based C parser can't handle
     * this MWCC inline asm block (see tools/permuter_work's preprocess.py
     * patch, which defines PERMUTER=1) - skipped there, never in real builds. */
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr GQR2, r3
        li r3, 5
        oris r3, r3, 5
        mtspr GQR3, r3
        li r3, 6
        oris r3, r3, 6
        mtspr GQR4, r3
        li r3, 7
        oris r3, r3, 7
        mtspr GQR5, r3
    }
#endif
    // clang-format on
}

#ifdef DEBUG
#define ASSERTLINE(line, cond)     ((cond) || (OSPanic(__FILE__, line, "Failed assertion " #cond), 0))
#define ASSERTMSGLINE(line, cond, msg)     ((cond) || (OSPanic(__FILE__, line, msg), 0))
#define ASSERTMSG1LINE(line, cond, msg, arg1)     ((cond) || (OSPanic(__FILE__, line, msg, arg1), 0))
#define ASSERTMSG2LINE(line, cond, msg, arg1, arg2)     ((cond) || (OSPanic(__FILE__, line, msg, arg1, arg2), 0))
#else
#define ASSERTLINE(line, cond) (void)0
#define ASSERTMSGLINE(line, cond, msg) (void)0
#define ASSERTMSG1LINE(line, cond, msg, arg1) (void)0
#define ASSERTMSG2LINE(line, cond, msg, arg1, arg2) (void)0
#endif

#define ASSERT(cond) ASSERTLINE(__LINE__, cond)

#endif

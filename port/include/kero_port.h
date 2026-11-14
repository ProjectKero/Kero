/* Force-included into every game file in the port build (-include). Fills
 * the gaps between Kero's SDK headers and Aurora's. */
#ifndef KERO_PORT_H
#define KERO_PORT_H

#include <dolphin/types.h>

/* The game writes ATTRIBUTE_ALIGN after the declarator, as CodeWarrior
 * wants. Aurora's MSVC spelling (__declspec) must come before it, so give
 * clang the attribute form on every target. */
#ifdef __clang__
#undef ATTRIBUTE_ALIGN
#define ATTRIBUTE_ALIGN(num) __attribute__((aligned(num)))
#endif

/* A native 64-bit build, where a pointer no longer fits the 32-bit slots
 * the game's data and some SDK structures keep them in. */
#if defined(_WIN64) || defined(__LP64__)
#define KERO_PORT_64BIT 1
#endif

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

/* SDK macros Kero's headers define and Aurora's leave out. */
#define PADStopMotorHard(chan) PADControlMotor((chan), PAD_MOTOR_STOP_HARD)
#define VIPadFrameBufferWidth(width) ((u16) (((u16) (width) + 15) & ~15))
#define VI_DISPLAY_PIX_SZ 2
void GXClearGPMetric(void);

/* The game's data files are big-endian and parsed in place. These convert
 * a freshly loaded buffer to native byte order (port/src/port_swap.c). */
struct TexturePair;
struct TexImageDesc;
struct TextureCatalog;
void PortSwapTexturePair(struct TexturePair *pair);
void PortSwapTexImageDesc(struct TexImageDesc *image);
void PortSwapTextureCatalog(struct TextureCatalog *catalog);
void PortSwapCourseFile(void *raw);
void PortSwapSoundGroupData(void *header);
void PortSwapMusyxSongPack(void *pack);
void PortSwapMsfFile(void *data);
void PortSwapResourceBlob(void *data);
void PortSwapAnimSkeletonData(void *data);
void PortSwapDemoArchive(void *archive);
struct THPHeader;
struct THPFrameCompInfo;
struct THPVideoInfo;
struct THPAudioInfo;
struct THPPlayer;
void PortSwapTHPHeader(struct THPHeader *header);
void PortSwapTHPFrameCompInfo(struct THPFrameCompInfo *info);
void PortSwapTHPVideoInfo(struct THPVideoInfo *info);
void PortSwapTHPAudioInfo(struct THPAudioInfo *info);
void PortSwapTHPFrameOffsets(u32 *offsets);
void PortSwapTHPFrame(u8 *frame);
void PortSwapTHPMovieData(struct THPPlayer *player);

#include "kero_port_hooks.h"

#endif

/* Force-included into every game file in the port build (-include). Fills
 * the gaps between Kero's SDK headers and Aurora's. */
#ifndef KERO_PORT_H
#define KERO_PORT_H

#include <dolphin/types.h>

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

/* How many times wider than 4:3 the game culls the play field for: the
 * window's width, and never less than 21:9, so that widening the window a
 * little in mid-course doesn't pop things in at the edges
 * (port/src/port_widescreen.c). */
f32 PortCullWidth(void);

/* While TRUE, 2D drawing spans the whole widescreen frame instead of its 4:3
 * middle: for full-screen fades, which must cover the widened play field. */
void PortDrawFullWidth(BOOL full);

/* While TRUE, draws are pulled slightly towards the camera. The game draws
 * decals by drawing course triangles again over themselves with a LEQUAL
 * depth test, which needs both draws to compute bit-identical depths; not
 * every GPU shader compiler keeps them identical (port/src/port_decal.c). */
void PortSetDecalDepthOffset(BOOL on);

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
void PortSwapDemoArchiveSection(int index, void *data);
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

#endif

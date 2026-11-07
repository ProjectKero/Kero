#include <dolphin/os.h>
#include <dolphin/os/OSFastCast.h>
#include <dolphin/dvd.h>
#include <dolphin/card.h>

#include "game/ByteSwap.h"
#include "game/GameSystem.h"
#include "game/GameInit.h"
#include "doom/z_zone.h"
#include "game/RenderPipeline.h"
#include "dolphin/gx/GXFrameBuffer.h"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/types.h"
#include "dolphin/vi/vifuncs.h"


/* EFB copy clear color {0, 0x80, 0xA0, 0}: teal-blue, alpha 0, followed by
 * 4 bytes of zero padding. */
__declspec(section ".sdata2")
const struct {
    GXColor color;
    u8 pad[4];
} kCopyClearColor = {KERO_GXCOLOR(0, 0x80, 0xa0, 0), KERO_GXCOLOR(0, 0, 0, 0)};

/**
 * @note Address: 0x8012F68C
 * @note Size: 0x84
 *
 * Top-level engine bring-up: OS/DVD/VI subsystem init, fast-cast setup,
 * the 4-controller pad system, the game heap, the render engine, the
 * memory card subsystem, and the GX copy-clear color.
 */
void GameInit(void)
{
    OSInit();
    DVDInit();
    VIInit();

    OSInitFastCast();

    InitPadSystem(4); /* the 4 is never read */
    Z_Init();
    RenderEngine_init();
    CARDInit();

    GXSetCopyClear(kCopyClearColor.color, 0xFFFFFF);
}

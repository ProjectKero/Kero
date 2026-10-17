#include <dolphin/os.h>
#include <dolphin/os/OSFastCast.h>
#include <dolphin/dvd.h>
#include <dolphin/card.h>

#include "game/GameSystem.h"
#include "game/GameInit.h"
#include "doom/z_zone.h"
#include "game/RenderPipeline.h"
#include "dolphin/gx/GXFrameBuffer.h"
#include "dolphin/gx/GXStruct.h"
#include "dolphin/types.h"
#include "dolphin/vi/vifuncs.h"


/* CARDInit: Dolphin SDK function (dolphin/card/CARDBios.c); the call
 * sequence is the __CARDBlock[0/1].diskID guard, then
 * OSRegisterVersion/DSPInit/OSInitAlarm, a for(channel<2) loop calling
 * OSInitThreadQueue+OSCreateAlarm per card slot at the same struct offsets
 * 0x8c/0xe0, then __CARDSetDiskID(OSPhysicalToCached(0)), then
 * OSRegisterResetFunction) - was fn_800E3650, real address 0x800E3650.
 * Defined in dolphin/card/CARDBios.c; declared via dolphin/card.h. */

/* InitPadSystem: landed true, see GameSystem_2. The `4` GameInit
 * passes here is dead: the incoming r3 is overwritten immediately and never
 * read again. Kept as `(int)` to match the call site's ABI. */

/* RenderEngine_init: real confirmed name (was the placeholder "InitVideo") -
 * an OSPanic call inside it embeds its own real file+function name verbatim
 * ("render.c", "RenderEngine_init: invalid TV format\n"), landed in
 * src/game/RenderEngine.c. */

/* EFB copy clear color {0, 0x80, 0xA0, 0}: teal-blue, alpha 0.
 * symbols.txt declares this object's own real size as 0x8, not 0x4 -
 * dtk enforces the split can't cut a symbol in half, so the trailing
 * 4 bytes (confirmed all zero via tools/elfutil.py dolval; no other
 * caller found) are claimed here too, as trailing padding on the same
 * object, rather than fighting the declared size. */
__declspec(section ".sdata2")
const struct {
    GXColor color;
    u8 pad[4];
} kCopyClearColor = {{0, 0x80, 0xa0, 0}, {0, 0, 0, 0}};

/**
 * @note Address: 0x8012F68C
 * @note Size: 0x84
 * @note Match: 100%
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

    InitPadSystem(4);
    Z_Init();
    RenderEngine_init();
    CARDInit();

    GXSetCopyClear(kCopyClearColor.color, 0xFFFFFF);
}

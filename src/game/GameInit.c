#include <dolphin/os.h>
#include <dolphin/os/OSFastCast.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include <dolphin/card.h>
#include <dolphin/gx.h>
#include "game/GameSystem.h"
#include "game/GameInit.h"
#include "game/GameHeap.h"
#include "game/RenderEngine.h"

// FIXME: stale comments below (detached from the functions they reference)

/* CARDInit: real Dolphin SDK function (dolphin/card/CARDBios.c), confirmed
 * via disasm cross-check against pikmin2's real CARDInit (structurally
 * identical call sequence: the __CARDBlock[0/1].diskID guard, then
 * OSRegisterVersion/DSPInit/OSInitAlarm, a for(channel<2) loop calling
 * OSInitThreadQueue+OSCreateAlarm per card slot at the same struct offsets
 * 0x8c/0xe0, then __CARDSetDiskID(OSPhysicalToCached(0)), then
 * OSRegisterResetFunction) - was fn_800E3650, real address 0x800E3650.
 * Independently landed 2026-09-10 (dolphin/card/CARDBios.c's own body,
 * NonMatching - see that function's own doc comment for the 1-instruction
 * residual); referenced here by real name/address only - declared via
 * dolphin/card.h (above), not a local extern. */

/* InitPadSystem: landed true, see game/GameSystem_2.c. The `4` GameInit
 * passes here is DEAD - confirmed via disasm the incoming r3 is
 * overwritten immediately and never read again, an m2c-style leftover-
 * live-register artifact in the ORIGINAL extern (same class as the
 * GXSetMisc/VIGetTvFormat spurious-arg bugs documented elsewhere this
 * project) - kept as `(int)` here to match the real call site's ABI, not
 * because the value matters. */

/* InitGameHeap: real address 0x8012822C, size 0xB8, now independently
 * landed (46/47 instructions true byte-identical) - see
 * src/game/GameHeap.c. Calls real OSGetArenaLo/OSGetArenaHi/OSSetArenaLo
 * (clamping the usable arena to 24MB = 0x1800000 if larger), then
 * initializes a custom free-list heap object and calls the real OSInitMutex
 * on a shared mutex (confirmed via GameHeapAlloc's own lock/unlock pair
 * matching pikmin2's OSMutex.c byte-for-byte; OSInitMutex is now
 * independently landed too, see dolphin/os/OSMutex.c). Declared in
 * game/GameHeap.h. */

/* GameHeapAlloc: real address 0x80128028, size 0x10C, now independently
 * landed (real logic/struct layout confirmed via disasm, not yet true
 * 100%) - see src/game/GameHeapAlloc.c and include/game/GameHeap.h. The
 * custom heap's alloc function: rounds the requested size up to 32 bytes,
 * locks/unlocks the shared heap mutex, first-fit-searches the free-block
 * circular list, splits the found block if leftover space exceeds 0x40
 * bytes, and returns the data pointer (blockPtr+0x20) or NULL if no block
 * was big enough. Referenced here by real name/address only - GameInit()
 * doesn't call it directly, RenderEngine_init does. Declared in
 * game/GameHeap.h. */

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
 * @note Match: 100% (fuzzy)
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
    InitGameHeap();
    RenderEngine_init();
    CARDInit();

    GXSetCopyClear(kCopyClearColor.color, 0xFFFFFF);
}

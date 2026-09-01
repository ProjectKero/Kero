#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>

/* CARDInit: real Dolphin SDK function (dolphin/card/CARDBios.c), confirmed
 * via disasm cross-check against pikmin2's real CARDInit (structurally
 * identical call sequence: the __CARDBlock[0/1].diskID guard, then
 * OSRegisterVersion/DSPInit/OSInitAlarm, a for(channel<2) loop calling
 * OSInitThreadQueue+OSCreateAlarm per card slot at the same struct offsets
 * 0x8c/0xe0, then __CARDSetDiskID(OSPhysicalToCached(0)), then
 * OSRegisterResetFunction) - was fn_800E3650, real address 0x800E3650. Not
 * independently landed yet (its own body is still auto-blob passthrough),
 * referenced here by real name/address only. */
extern void CARDInit(void);

/* InitPadSystem: real address 0x8012EE24, size 0x34. Calls the real
 * PADInit() then memset()s the real PadSlotTable global (.bss:0x8029A740,
 * size 0xD0, confirmed via symbols.txt) to zero. The `4` GameInit passes
 * here is DEAD - confirmed via disasm the incoming r3 is overwritten
 * immediately and never read again, an m2c-style leftover-live-register
 * artifact in the ORIGINAL extern (same class as the GXSetMisc/
 * VIGetTvFormat spurious-arg bugs documented elsewhere this project) -
 * kept as `(int)` here to match the real call site's ABI, not because the
 * value matters. */
extern void InitPadSystem(int unused);

/* InitGameHeap: real address 0x8012822C, size 0xB8, now independently
 * landed (46/47 instructions true byte-identical) - see
 * src/game/GameHeap.c. Calls real OSGetArenaLo/OSGetArenaHi/OSSetArenaLo
 * (clamping the usable arena to 24MB = 0x1800000 if larger), then
 * initializes a custom free-list heap object and calls the real OSInitMutex
 * on a shared mutex (was misidentified as game-specific "InitLockObject"
 * until its lock/unlock pair - see GameHeapAlloc below - matched pikmin2's
 * OSMutex.c byte-for-byte; OSInitMutex is now independently landed too, see
 * dolphin/os/OSMutex.c). */
extern void InitGameHeap(void);

/* GameHeapAlloc: real address 0x80128028, size 0x10C, now independently
 * landed (real logic/struct layout confirmed via disasm, not yet true
 * 100%) - see src/game/GameHeapAlloc.c and include/game/GameHeap.h. The
 * custom heap's alloc function: rounds the requested size up to 32 bytes,
 * locks/unlocks the shared heap mutex, first-fit-searches the free-block
 * circular list, splits the found block if leftover space exceeds 0x40
 * bytes, and returns the data pointer (blockPtr+0x20) or NULL if no block
 * was big enough. Referenced here by real name/address only - GameInit()
 * doesn't call it directly, InitVideo does. */
extern void *GameHeapAlloc(u32 size);

/* InitVideo: real address 0x80134584, size 0x544 - the largest of
 * GameInit's game-side calls. Structurally: an "already initialized" guard
 * (early-return if a real global flag is set), zeroes a 0x1420-byte
 * buffer, calls GameHeapAlloc (see above), then calls the real
 * GXInit() and VIGetTvFormat() (both already-confirmed real SDK functions)
 * and dispatches on the TV format (0/2/5) to select and copy one of
 * several mode-specific 0x1e0-byte render-config tables. Game code, name
 * reflects confirmed behavior (see InitGameHeap's comment on why there's
 * no "original name" to chase here). Not independently landed yet. */
extern void InitVideo(void);

/* Real address is 0x8029FDB8 (.sdata2, real symbols.txt entry, size 0x8),
 * NOT 0x802A3DB8 - the original extern here used a wrong/guessed
 * _SDA2_BASE_ (get the real one via `python configure.py --map` and
 * build/GKREB2/main.elf.MAP, never guess - see kero_sda_base_and_dol_byte_trap
 * memory). Manual SDA2-relative arithmetic on the `lwz r0, -0x4ae8(r2)`
 * instruction landed 0x140 bytes off (0x8029FEF8) - trust dtk's own
 * relocation-name output (raw_bytes_match's diff) over hand computation
 * when they disagree. Real object is 8 bytes total, purpose/name
 * unconfirmed. */
extern GXColor lbl_8029FDB8;

void GameInit(void)
{
    OSInit();
    DVDInit();
    VIInit();

    OSInitFastCast();

    InitPadSystem(4);
    InitGameHeap();
    InitVideo();
    CARDInit();

    GXSetCopyClear(lbl_8029FDB8, 0xFFFFFF);
}

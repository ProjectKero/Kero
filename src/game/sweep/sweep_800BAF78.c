#include <dolphin/types.h>
#include "game/GameHeap.h"

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/struct layout unconfirmed -
 * treat "fn_"/arg0 as placeholders, not verified beyond the offsets this
 * function itself touches. The sweep's own raw decompile guessed
 * GameHeapAlloc's return as s32 - fixed to its real void* signature
 * (game/GameHeap.h) with an explicit cast, since it's stored into an s32
 * slot here.
 *
 * INVESTIGATED further (2026-09 sweep-depth pass), still not graduated:
 * sole confirmed caller is still-undecompiled fn_8006F690 (0x8006F690),
 * which calls this as `fn_800BAF78(newObj, fn_8006F5A4, 0x10, 0)` -
 * `arg1` here is a REAL FUNCTION's address (fn_8006F5A4, 0x8006F5A4,
 * 0xAC bytes, itself still undecompiled), so `arg0+0x74` is a callback
 * function-pointer slot on whatever object this is, not a sub-object
 * pointer (a real, confirmed case of this project's generic "+0x74"
 * offset convention meaning something different here than in the many
 * other structs that use it as a task/channel pointer). `arg2`=0x10 has
 * bit 2 clear at this call site, so `+0x70` gets the literal `arg3`(0)
 * rather than a GameHeapAlloc'd buffer. See game/sweep/sweep_800BAF1C.c
 * for the full disasm writeup of fn_8006F690's other work (float pair
 * init, literal pixel-dimension pokes, etc.) - same object, same
 * caller. */
void fn_800BAF78(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(s32 *) ((u8 *) arg0 + 0x74) = arg1;
    *(s32 *) ((u8 *) arg0 + 0x6C) = arg2;
    if (arg2 & 2) {
        *(s32 *) ((u8 *) arg0 + 0x70) = (s32) GameHeapAlloc(arg3);
    } else {
        *(s32 *) ((u8 *) arg0 + 0x70) = arg3;
    }
}

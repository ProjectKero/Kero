#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002A110
 * @note Size: 0xB4
 *
 * Entry 8 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. Left as an empty stub: disasm
 * shows a dynamically-realigned Vec4-sized stack frame built from 2
 * overlapping `psq_l ..., 0, qr2` DEQUANTIZE loads per output (offsets
 * differing by only 2 bytes, e.g. reading samples at +0x14 and +0x16
 * as one pair, then +0x16 and +0x18 as the next) against a real scale
 * pair at `lbl_8029BFFC`, applied twice (from `list[-3]`/`list[-2]`,
 * each a single word holding 2+ packed 16-bit samples) into 2 Vec4
 * scratch buffers, then `fn_801400A0(list[-4], list[-1]_as_float,
 * scratch1, scratch2)` and a `lbl_80262520`-active-flag byte set.
 * Reads like a packed-rotation/quaternion decompression - real GQR2
 * quantize-load format and exact field semantics not confirmed enough
 * to hand-write correctly; not guessed.
 */
void fn_8002A110(ActorEventRecord *record, void *list) {
}

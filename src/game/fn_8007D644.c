#include <dolphin/types.h>
#include "game/fn_8007D644.h"

extern u8 lbl_80263F10[0x238]; /* real 0x38-byte-stride record array, see game/DolphinRuntimeState.c's own extern */

/**
 * @note Address: 0x8007D644
 * @note Size: 0x58
 * @note Match: 96.14%
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * signature confirmed via game/ActorEventHandlerCluster_8002D488.c's
 * own MaybeForwardThreeValues2 caller
 * (`fn_8007D644(list[-3], list[-2], list[-1])`). Indexes the
 * 0x38-byte-stride lbl_80263F10 array by `a`; sets bit 0 of the
 * record's own +0x2 u16 flags field, writes `c` into a byte at
 * `record + b`'s own +0x5 offset, writes the record's own +0x4 u16
 * value (and that value plus `c`) into 2 bytes at a separate
 * `record + (b-1)*2` offset (+0x18/+0x17 respectively), then adds `c`
 * into the record's own +0x4 field in place. Every read of the +0x4
 * field is a fresh reload, matching retail's real disasm exactly
 * (not cached in a local).
 *
 * NonMatching, 13/22 raw_bytes_match word-diffs, same LENGTH as
 * retail (0x58/0x58) - a pure register-allocation tie: retail reuses
 * the `a*0x38` mulli's own destination register in place for `record`
 * (r6) and assigns `record+b`/`record+(b-1)*2` to r4/r3 respectively;
 * every variant tried here (explicit `byteEntry`/`pairEntry` locals,
 * an inline `record[b+5]` expression, reordering declarations to
 * match retail's exact instruction order, an explicit `recordOffset`
 * temp) instead allocates a fresh register (r7) for `record` and
 * swaps which of `record+b`/`record+(b-1)*2` gets r3 vs r4 - same
 * logic, same instruction count, different specific registers. Not
 * chased further.
 */
void fn_8007D644(s32 a, s32 b, s32 c) {
    u8 *record = lbl_80263F10 + a * 0x38;
    u8 *pairEntry = record + (b - 1) * 2;

    *(u16 *) (record + 2) |= 1;
    record[b + 5] = (u8) c;
    pairEntry[0x18] = (u8) *(u16 *) (record + 4);
    pairEntry[0x17] = (u8) *(u16 *) (record + 4) + c;
    *(u16 *) (record + 4) += c;
}

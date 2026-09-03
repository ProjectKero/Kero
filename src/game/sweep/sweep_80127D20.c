/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): initializes a
 * small (>=0xA-byte) cursor struct from a byte stream `arg1` - stores
 * the stream pointer at +0, a constant 2 at +4, then reads ONE byte
 * from the stream and splits it into 2 nibbles: high nibble (masked to
 * 3 bits, `>>4 & 7`) into +8, low nibble (`& 0xF`) into +9, and
 * advances the stream pointer by 1. This is a classic "nibble-packed
 * stream reader init" shape (e.g. a compressed-animation/VQ/ADPCM-style
 * decoder cursor), but I could not confirm the domain:
 *  - All 3 bl callers are inside ONE still-undecompiled function,
 *    fn_8012782C (0x8012782C, size 0x464) - no independently-landed
 *    caller to borrow field names/context from.
 *  - No other named function exists anywhere near this address range
 *    (0x80125000-0x80129000) except game/GameHeapAlloc.c's cluster,
 *    which is unrelated (heap allocator, not a stream format).
 *  - The `& 7` mask on the high nibble (discarding its own top bit) is
 *    a real, distinctive detail worth preserving for the next
 *    investigator - most "read a nibble" helpers don't discard a bit
 *    like this, suggesting the high nibble's true range is 0-7 (a
 *    3-bit field), not a generic 4-bit nibble.
 * UPDATE (same pass): disassembled fn_8012782C's own prologue (up to and
 * including its first call to this cursor-init) rather than the whole
 * 0x464 bytes. Real shape found: takes (arg0=header ptr, arg1=?,
 * arg2=?, ?, arg5), reads header->0(a size) and computes an "end
 * pointer" = header + size + 0x50 (0x50-byte header framing a following
 * data blob), and picks a stride of 1 or 2 ("bytes per sample"-shaped)
 * depending on whether arg5==1 - then, only if header->0 is itself
 * nonzero, calls this file's fn_80127D20(&localCursor, header+0x50) to
 * start reading the nibble stream from right after that same 0x50-byte
 * header. This is consistent with the original "compressed stream
 * decoder" reading, now with a concrete header shape (u32 size at +0,
 * 0x50-byte header, variable element width). Checked fn_8012782C's own 2
 * real bl callers (0x80079B94 inside fn_80079B0C, 0x80079CB4 inside
 * fn_80079C28, both 0x80079xxx) - that address range also holds this
 * project's MaybeSend/ReceiveQueueMessage(2) pair (0x80079AA4-0x80079E90),
 * which could mean this is really a queued-message payload decoder
 * rather than audio, but address proximity to unrelated named functions
 * has been a false lead before in this project (see sweep_800BC148.c's
 * own writeup) - not treated as confirmation, just a lead. Both callers
 * are themselves still undecompiled. Next step if revisited: decompile
 * fn_80079B0C (0x11C bytes) or fn_80079C28 (0xD4 bytes) - either would
 * show what "header" really is and settle audio-vs-message-payload.
 *
 * UPDATE (2026-09 pass): traced fn_80079C28 in full via disasm while
 * investigating the (now graduated) game/ReceiveBlockingQueueMessage2.c.
 * It's a genuine worker-loop: receive a message from ctx+0x1A50, resolve
 * an item/table entry via still-undecompiled fn_800D3C90, scan a counted
 * list for entries with type byte==1 and call fn_8012782C on each one's
 * computed table address, then send a blocking completion message back
 * on ctx+0x1A70 (game/SendBlockingQueueMessage.c) before looping. This
 * is real, concrete evidence for the "message-payload decoder" reading
 * over "audio" - a genuine message-queue-driven worker consumes this
 * cursor-reader's output per dispatched item. Still not fully confirmed
 * (fn_80079C28 and fn_800D3C90 aren't independently landed, and the item
 * table's own contents aren't decoded), but this is the strongest lead
 * yet and should be the starting point for the next investigator. */
void fn_80127D20(void *arg0, u8 *arg1) {

    M2C_FIELD(arg0, u8 **, 0) = arg1;

    M2C_FIELD(arg0, s32 *, 4) = 2;

    M2C_FIELD(arg0, s8 *, 8) = (s8) (((u8) *M2C_FIELD(arg0, u8 **, 0) >> 4U) & 7);

    M2C_FIELD(arg0, s8 *, 9) = (s8) (*M2C_FIELD(arg0, u8 **, 0) & 0xF);

    M2C_FIELD(arg0, u8 **, 0) = (u8 *) (M2C_FIELD(arg0, u8 **, 0) + 1);

}


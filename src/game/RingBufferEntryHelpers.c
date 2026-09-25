#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AppendS32RingBufferEntry.h"
#include "game/StoreIndexedRingEntryAndField.h"


extern f32 lbl_80263DB8[4]; /* real .bss object, size 0x10, real type confirmed via symbols.txt's own data:float detection - see game/DolphinRuntimeState.c's own declaration */

/**
 * @note Address: 0x80074144
 * @note Size: 0x20
 * @note Match: 79.38% (fuzzy)
 *
 * Appends `b` into a real 256-entry s32 ring buffer at `a`'s own `+0x74`
 * substruct's `+0x230` (indexed by a free-running byte counter at that
 * substruct's own `+0x22C`), then advances the counter.
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * retail keeps the sub-struct base and the index-offset entry pointer
 * in different registers, and stores the final field via 2 separate
 * instructions (materialize entry, then an immediate-offset `stw`)
 * where this compiles a single indexed `stwx` instead; the same
 * register/addressing-mode tie class documented in game/
 * AppendTimedEventCluster_80060DE8.c.
 */
void AppendS32RingBufferEntry(s32 a, s32 b) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    s32 index = sub[0x22C];
    u8 *entry = sub + (index & 0xFF) * 4;

    sub[0x22C] = index + 1;
    *(s32 *) (entry + 0x230) = b;
}

/**
 * @note Address: 0x80074164
 * @note Size: 0x24
 * @note Match: 74.44% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Stores `c`
 * into the shared lbl_80263DB8 float table at index `b`, and stores
 * `d+1` (truncated to a byte) into `a->0x74`'s own object at byte
 * offset `b+0x248`. Real object/field shapes otherwise unconfirmed -
 * part of a large batch-mined "forward 4 values to a 4-arg target"
 * opcode cluster (see this file's sole real caller, game/
 * ActorEventHandlerCluster_8002E934.c) whose targets are mostly not
 * independently landed/verified.
 *
 * NonMatching, real logic 100% confirmed. Real instruction TYPES match
 * retail exactly (lwz/lis/slwi/addi/addi/add/stfsx/stb, 9 total,
 * confirmed via direct objdump comparison) once the `obj+b` pointer
 * arithmetic is separately materialized (`slot` below) instead of
 * folded into one combined `obj+b+0x248` expression (which -O4
 * reassociates into an indexed `stbx`, same class as game/SetPositionVelocityRotateCallbackField.c's
 * documented case) - what remains is a pure register-allocation tie on
 * which physical register holds `obj+b` vs the float-table base. NOTE:
 * report.json's own fuzzy_match_percent for this exact tie is
 * COUNTERINTUITIVELY LOWER (74.4%) than the wrong-instruction-type
 * indexed-store version (83.3%) - trust the instruction-type comparison
 * here, not the raw percentage (see kero_register_tiebreak_playbook).
 */
void StoreIndexedRingEntryAndField(s32 a, s32 b, f32 c, s32 d) {
    u8 *obj = *(u8 **) ((u8 *) a + 0x74);
    u8 value = (u8) (d + 1);
    u8 *slot = obj + b;

    lbl_80263DB8[b] = c;
    *(u8 *) (slot + 0x248) = value;
}

#include "game/fn_80074188.h"

/**
 * @note Address: 0x80074188
 * @note Size: 0x60
 * @note Match: 79.17% (fuzzy)
 *
 * NonMatching: same register-tiebreak class as this file's other 2
 * functions (materialize entry pointer + immediate `stfs` vs a single
 * indexed `stfsx`, at every one of the 4 field stores) - accepted as
 * an honest residual.
 *
 * First-time decompile of a previously fully-unclaimed gap, address-
 * contiguous right after this file's other 2 functions. Appends `b`
 * (a Vec3) into a real ring buffer at `a`'s own `+0x74` substruct's
 * `+0xC0` (indexed by a free-running byte counter at that substruct's
 * own `+0x39`, 0xC-byte stride), stores `c` into a parallel 4-byte-
 * stride ring at the same substruct's own `+0x1D4`, then advances the
 * shared counter. Real struct/field names unconfirmed - kept as raw
 * offsets. Real caller(s) not independently confirmed.
 */
void fn_80074188(s32 a, Vec *b, f32 c) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);

    *(f32 *) (sub + sub[0x39] * 0xC + 0xC0) = b->x;
    *(f32 *) (sub + sub[0x39] * 0xC + 0xC4) = b->y;
    *(f32 *) (sub + sub[0x39] * 0xC + 0xC8) = b->z;
    *(f32 *) (sub + sub[0x39] * 4 + 0x1D4) = c;

    sub[0x39] = sub[0x39] + 1;
}

#include "game/fn_800741E8.h"

/**
 * @note Address: 0x800741E8
 * @note Size: 0x60
 * @note Match: 79.17% (fuzzy)
 *
 * NonMatching: same file-wide register-tiebreak class as this file's
 * other functions - accepted as an honest residual.
 *
 * First-time decompile of a previously fully-unclaimed gap, address-
 * contiguous right after fn_80074188. Same shape as fn_80074188 but on
 * a separate parallel pair of rings: appends `b` (a Vec3) into a's own
 * `+0x74` substruct's `+0x48` (0xC-byte stride), stores `c` into a
 * parallel 4-byte-stride ring at that substruct's own `+0x1B0`, both
 * indexed by their own running byte counter at `+0x38` (distinct from
 * fn_80074188's `+0x39` counter). Real struct/field names unconfirmed.
 */
void fn_800741E8(s32 a, Vec *b, f32 c) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);

    *(f32 *) (sub + sub[0x38] * 0xC + 0x48) = b->x;
    *(f32 *) (sub + sub[0x38] * 0xC + 0x4c) = b->y;
    *(f32 *) (sub + sub[0x38] * 0xC + 0x50) = b->z;
    *(f32 *) (sub + sub[0x38] * 4 + 0x1B0) = c;

    sub[0x38] = sub[0x38] + 1;
}

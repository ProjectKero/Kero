#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/fn_8003E43C.h"
#include "game/sweep_data/fn_8003E518.h"

/* Local prototype with a real (s32, not void) return type - retail's
 * own compiled code for THIS caller returns this call's own result
 * directly rather than re-setting r3 to 0 afterward. */
extern s32 fn_80062350(void);
#include "game/CompareAndTriggerHeight.h"
#include "game/fn_80037204.h"

/* Not yet decompiled elsewhere - each declared with the same real
 * 1-argument shape confirmed via this function's own jump-table call
 * sites (r3 still holds `ctx`, untouched since the preceding subtype
 * load; none of these `bl` targets are set up with any other
 * register). */
extern s32 fn_80085AD4(void *ctx);
extern s32 fn_80053664(void *ctx);
extern s32 fn_8004ED54(void *ctx);
extern s32 fn_8004EAE8(void *ctx);
extern s32 fn_80052F14(void *ctx);
extern s32 fn_800676A8(void *ctx);
extern s32 fn_80078C4C(void *ctx);
extern s32 fn_80076B48(void *ctx);
extern s32 fn_80076994(void *ctx);
extern s32 fn_800867B0(void *ctx);
extern s32 fn_80087B0C(void *ctx);
extern s32 fn_8008EBF0(void *ctx);

/* Local prototypes with a WIDER (s32) return type than these functions'
 * own real, honest `u8` return type (see their real headers) - retail's
 * own compiled code for THIS caller never masks their return value back
 * down to a byte before propagating it further, confirming retail's
 * real per-TU view of these callees at this specific call site used a
 * wider return type too (same benign per-callsite K&R prototype
 * mismatch this project already documents elsewhere, e.g.
 * game/fn_800AFFB4.c's own doc comment). */
extern s32 MaybeResetActorCounterByte0x1DToOne(Actor *actor);
extern s32 MaybeCheckAndMarkSlotFlag(void *ctx);
extern s32 SetLevelSlotStateByteAndFlag(void *ctx);
extern s32 MaybeResetActorCounterByte0x1EToOne_2(Actor *actor);

/**
 * @note Address: 0x8003E43C
 * @note Size: 0xDC
 * @note Match: 94.5% (3 of 55 instructions differ)
 *
 * ~16 real call sites project-wide, always as `fn_8003E43C(ctx, x)`
 * where `x` is a real, confirmed DEAD argument (ground-truth disasm
 * shows the real body never reads it at all - see this file's own
 * header) - same shape as this session's own game/fn_8003E3D4.c.
 *
 * Subtype (`ctx+0x17`) dispatch table with 0x43 (67) real jump-table
 * slots, most of them falling through to "return 0" - real jump table
 * recovered from ground-truth disasm at 0x80167EC0. On a match, tail-
 * calls the mapped handler with `ctx` as its sole argument and returns
 * its result directly; unmapped subtypes return 0. Two case GROUPS
 * share a single handler each: 0x1F/0x42 both call fn_80062350 (a real,
 * confirmed 0-argument function per its own existing header - see
 * game/CompareAndTriggerHeight.c's own identical call), and 0x28/0x2C
 * both call fn_80078C4C.
 *
 * Case bodies declared in the SAME order as their real per-case code
 * address in retail (not ascending case-value order) to reproduce
 * retail's real code layout - same technique as this session's own
 * game/InitCtxSubtypeAndAllocExtraData.c landing. 4 of the mapped
 * handlers (MaybeResetActorCounterByte0x1DToOne, MaybeCheckAndMarkSlotFlag,
 * SetLevelSlotStateByteAndFlag, MaybeResetActorCounterByte0x1EToOne_2) are
 * called here through LOCAL prototypes with a wider (s32, and for 2 of
 * them fewer-argument) signature than their own real headers declare -
 * retail's own compiled code for THIS specific caller never masks their
 * return value back to a byte nor sets up the extra dead arguments,
 * confirming retail's real per-TU view at this exact call site used the
 * wider/narrower shape (the same benign per-callsite K&R mismatch this
 * project already documents elsewhere, e.g. game/fn_800AFFB4.c's own doc
 * comment) - not a bug in those other, already-landed functions.
 *
 * This file physically claims the full .data range from its own
 * compiler-generated jump table (0x80167EC0) through the START of the
 * NEXT function's jump table (0x80167FCC-0x801680D8, fn_8003E518's own
 * jumptable_80167FCC, kept here verbatim rather than in
 * game/sweep_data/sweep_data_80167448_2.c to avoid a real dtk
 * link-order cycle from interleaving 2 files' .data claims around a
 * 3rd file's own range in between) - verified via a fully clean
 * from-scratch rebuild (`rm -rf build/GKREB2/{obj,src}` first) that
 * this split introduces ZERO net DOL difference project-wide.
 *
 * Remaining 3-instruction residual is the jump table's own base-register
 * choice (r6 in retail vs r5 here) - a pure register-allocation tiebreak
 * (confirmed via "raw bytes differ (non-relocated half)", i.e. the
 * embedded register field itself, not a relocation/symbol-name gap;
 * `tools/adopt_unit_symbols.py` was deliberately NOT run on this still-
 * NonMatching unit, since it would silently launder this real gap into
 * a false-clean relocation match rather than fix it - see that tool's
 * own "links byte-exact" precondition). Not chased further given the
 * size.
 */
s32 fn_8003E43C(void *ctx, void *unused) {
    u8 subtype = ((Actor *) ctx)->subtype;

    switch (subtype) {
    case 2:
        return fn_80085AD4(ctx);
    case 4:
        return fn_80053664(ctx);
    case 0x11:
        return fn_8004ED54(ctx);
    case 0x16:
        return fn_8004EAE8(ctx);
    case 0x13:
        return fn_80052F14(ctx);
    case 7:
        return fn_80037204(ctx, unused);
    case 9:
        return MaybeResetActorCounterByte0x1DToOne((Actor *) ctx);
    case 0xC:
        return MaybeCheckAndMarkSlotFlag(ctx);
    case 0x12:
        return SetLevelSlotStateByteAndFlag(ctx);
    case 0x1C:
        return MaybeResetActorCounterByte0x1EToOne_2((Actor *) ctx);
    case 0x1F:
    case 0x42:
        return fn_80062350();
    case 0x24:
        return fn_800676A8(ctx);
    case 0x25:
        return CompareAndTriggerHeight(ctx, unused);
    case 0x28:
    case 0x2C:
        return fn_80078C4C(ctx);
    case 0x2E:
        return fn_80076B48(ctx);
    case 0x2F:
        return fn_80076994(ctx);
    case 0x35:
        return fn_800867B0(ctx);
    case 0x37:
        return fn_80087B0C(ctx);
    case 0x3A:
        return fn_8008EBF0(ctx);
    default:
        return 0;
    }
}

/* Real jump table for the still-undecompiled fn_8003E518 (a sibling
 * subtype dispatcher at the very next .text address) - physically
 * adjacent to this file's own claimed .data range, kept here rather
 * than in game/sweep_data/sweep_data_80167448_2.c to avoid that
 * file's own .data claim having to interleave with this one (a real
 * dtk link-order cycle otherwise). Belongs to fn_8003E518, not to
 * this file's own logic. */
void *jumptable_80167FCC[67] = {
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x30),
    (void*)((u8*)fn_8003E518 + 0x38),
    (void*)((u8*)fn_8003E518 + 0x48),
    (void*)((u8*)fn_8003E518 + 0x50),
    (void*)((u8*)fn_8003E518 + 0x58),
    (void*)((u8*)fn_8003E518 + 0x60),
    (void*)((u8*)fn_8003E518 + 0x68),
    (void*)((u8*)fn_8003E518 + 0x70),
    (void*)((u8*)fn_8003E518 + 0x78),
    (void*)((u8*)fn_8003E518 + 0x80),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x88),
    (void*)((u8*)fn_8003E518 + 0x98),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x90),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xa0),
    (void*)((u8*)fn_8003E518 + 0xa8),
    (void*)((u8*)fn_8003E518 + 0x40),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xb0),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xb8),
    (void*)((u8*)fn_8003E518 + 0xc0),
    (void*)((u8*)fn_8003E518 + 0xc8),
    (void*)((u8*)fn_8003E518 + 0xd0),
    (void*)((u8*)fn_8003E518 + 0xd8),
    (void*)((u8*)fn_8003E518 + 0xe0),
    (void*)((u8*)fn_8003E518 + 0xe8),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xd0),
    (void*)((u8*)fn_8003E518 + 0xf0),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x108),
    (void*)((u8*)fn_8003E518 + 0xf8),
    (void*)((u8*)fn_8003E518 + 0x100),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x120),
    (void*)((u8*)fn_8003E518 + 0x118),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x130),
    (void*)((u8*)fn_8003E518 + 0x138),
    (void*)((u8*)fn_8003E518 + 0x128),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x140),
    (void*)((u8*)fn_8003E518 + 0x148),
    (void*)((u8*)fn_8003E518 + 0x150),
    (void*)((u8*)fn_8003E518 + 0x158),
    (void*)((u8*)fn_8003E518 + 0x160),
    (void*)((u8*)fn_8003E518 + 0x168),
    (void*)((u8*)fn_8003E518 + 0x170),
    (void*)((u8*)fn_8003E518 + 0x178),
    (void*)((u8*)fn_8003E518 + 0x110),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x180),
    (void*)((u8*)fn_8003E518 + 0x188),
    (void*)((u8*)fn_8003E518 + 0xd0),
};

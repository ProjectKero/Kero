#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/AllocTask.h"
#include "game/fn_80006888.h"
#include "game/fn_8003B620.h"
#include "game/fn_80055B60.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/MaybeClearChannelBitField0x18.h"
#include "game/MaybeClearChannelFlagAndResetFloat0x48.h"
#include "game/MaybeSetChannelBitField0x18.h"
#include "game/OpAddStatePositionOffsetToTarget.h"
#include "game/OpForwardExtraDataField0x4WithFallback.h"
#include "game/OpForwardThreeValues1.h"
#include "game/OpForwardTwoValuesResult1.h"
#include "game/OpSetChannelFloatField0x40.h"
#include "game/OpSetChannelFloatField0x4C.h"
#include "game/OpSetChannelFloatField0x58.h"
#include "game/OpSetChannelFloatField0x60.h"
#include "game/OpSetChannelFloatField0x6C.h"
#include "game/OpSetChannelFourFloatField0xF0.h"
#include "game/OpSetIndexedChannelFloatField0x4C.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kActorEventFloatZero;
extern f32 lbl_8029BFFC[2];

/* "channels" family shared shape, batch-mined from
 * g_actorEventOpcodeTable: `stack[-3]`'s own `+0x68`/`+0x6C` fields are
 * a "channel" pointer pair, and its `+8`-byte neighbor holds a second
 * such pair at the same relative offsets (so 4 channel pointers total:
 * `+0x68`, `+0x6C`, `+0x70`, `+0x74`). `stack[-2]` selects which channel
 * to touch: `-1` broadcasts the write to all 4 (each individually
 * NULL-checked, unrolled rather than looped in retail - the indexed
 * `else` branch matches retail exactly, confirmed via raw_bytes_match),
 * any other value indexes a single channel via `base[index*4 + 0x68]`
 * (also NULL-checked). Real struct/field names unconfirmed - "channel"
 * is a working label, not a confirmed concept. Shared by
 * OpSetChannelFloatField0x58/0x40/0x6C/0x60/0x4C,
 * OpSetChannelFourFloatField0xF0, MaybeClearChannelFlagAndResetFloat0x48,
 * and MaybeClearChannelBitField0x18/MaybeSetChannelBitField0x18 below
 * (previously 3 separate files each with their own identical copy of
 * this typedef - consolidated to one definition now that they're in one
 * TU). More siblings of this family live in
 * game/SetChannelShortField0xC.c, game/SetChannelFloatField0x50Conditional.c,
 * and game/SetChannelBitField0x102.c (non-contiguous, so kept as
 * separate files/Objects). One further sibling at 0x80027BE4-adjacent
 * (see MaybeClearChannelFlagAndResetFloat0x48's own comment) additionally
 * writes a hardcoded float constant.
 *
 * NOT byte-matched on the `-1` broadcast path. The inherited comment
 * here previously claimed every variant was "short by exactly one
 * instruction" (retail computes the 2nd pair's base via a real runtime
 * `addi r3, r3, 8` off the 1st pair's own base register, reusing that
 * incremented register for both of the 2nd pair's field loads) - a
 * `ChannelPair *pair1 = (ChannelPair *)(base + 8 + 0x68)` phrasing (a
 * SEPARATE pointer independently derived from the original base) always
 * got constant-folded by MWCC into 4 flat immediate offsets instead,
 * losing the real `addi`. IMPROVED (2026-09, near-100% hunt pass):
 * declaring the pair as `void **pair = (void**)(base+0x68);`, using it
 * for the 1st pair's 2 fields, THEN REASSIGNING THE SAME VARIABLE
 * (`pair = (void**)((u8*)pair + 8);`) before the 2nd pair's 2 fields -
 * i.e. a flat `void**` pointer that is genuinely MUTATED in place,
 * not a second independently-computed `ChannelPair*` - gets MWCC to
 * finally emit a real `addi` instead of folding, closing the 4-byte
 * length gap entirely on OpSetChannelFloatField0x58/0x40/0x6C/0x60/0x4C
 * (confirmed via raw_bytes_match: 18->13 real diffs each, correct
 * length now) and meaningfully shrinking MaybeClearChannelFlagAndReset-
 * Float0x48 (29->26) and MaybeClearChannelBitField0x18/
 * MaybeSetChannelBitField0x18 (27->16 each, length gap 4 bytes closed).
 * Remaining diffs on all of these were a register-allocation tie-break
 * (which physical register holds `base` vs the reused
 * load/compare/store scratch value) - the real `addi` now appears, just
 * on a different register/immediate pairing than retail (`addi r3,r5,
 * 0x70` here vs retail's `addi r3,r3,0x8`); tried a decomp-permuter run
 * (~3000 iterations, real GC/2.7 flags) from this improved base without
 * finding anything below the new score at the time.
 *
 * FURTHER IMPROVED (2026-09, fresh pass): re-reading the FIRST pair
 * pointer directly from `stack[-3]+0x68` (instead of through the
 * function-top `base` local) and, on the bitfield pair siblings, indexing
 * the reassigned `pair` pointer directly (`pair[0]`/`pair[1]`) rather
 * than routing each through a named `target` scratch, reproduces
 * retail's register roles for the FIRST TWO "channels" sub-blocks
 * exactly: MaybeClearChannelBitField0x18/MaybeSetChannelBitField0x18
 * 16->9 each; MaybeClearChannelFlagAndResetFloat0x48 separately improved
 * 26->19 via a different lever (see its own comment - the
 * `kActorEventFloatZero` constant needed to be block-scoped per branch,
 * not hoisted to function-top). All 3 now have a real, MUCH smaller
 * residual confined to the 3rd/4th sub-block only (after the
 * `pair = pair + 8` increment) - see MaybeSetChannelBitField0x18's own
 * comment for the exact remaining register-allocation gap, every manual
 * lever tried against it this pass, and a fresh ~40min genetic-permuter
 * run's plateau. OpSetChannelFourFloatField0xF0's much larger
 * 256-vs-700-byte gap is a separate, still-uninvestigated structural
 * issue, not the same class as the 4-byte gap above; the indexed `else`
 * branch (not affected by any of this) still matches retail exactly on
 * every variant.
 */
typedef struct {
    void *primary;
    void *secondary;
} ChannelPair;

/**
 * @note Address: 0x8002772C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Reads `stack[-1]`'s
 * own extra-data buffer (+0x74) and forwards its +0x4 s32 field into
 * dest->result, or 0 if the extra-data pointer is NULL - same
 * NULL-fallback shape as game/GetActorExtraDataField.c, offset +0x4
 * instead of +0x0/+0xBC.
 */
void OpForwardExtraDataField0x4WithFallback(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 4);
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80027754
 * @note Size: 0x4C
 *
 * Batch-mined from g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. Adds a stored position (g_levelData's own
 * `+0x2DC/+0x2E0/+0x2E4` floats) to `stack[-3..-1]` and stores the sum
 * into `stack[-4]`'s own `+0x38/+0x3C/+0x40` fields. No-op if
 * `stack[-4]` or g_levelData is NULL.
 *
 * CORRECTION (file fusion pass, 2026-09): the pre-merge configure.py
 * Object() comment claimed "TRUE 100%, confirmed via raw_bytes_match"
 * for this function - re-verified false via raw_bytes_match against
 * the leftover pre-merge .o (retail=76 bytes, ours=152 bytes, 20 real
 * diffs) both before and after this merge (byte-identical diff in
 * both cases, so the merge itself changed nothing - this was already
 * a stale/incorrect Matching claim). Real logic above is unchanged and
 * still believed correct; the actual codegen gap has not been
 * investigated.
 */
void OpAddStatePositionOffsetToTarget(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *target = (void *) stack[-4];
    void *state;

    if (target == NULL) {
        return;
    }

    state = g_levelData;
    if (state == NULL) {
        return;
    }

    *(f32 *) ((u8 *) target + 0x38) = *(f32 *) ((u8 *) state + 0x2DC) + stack[-3];
    *(f32 *) ((u8 *) target + 0x3C) = *(f32 *) ((u8 *) state + 0x2E0) + stack[-2];
    *(f32 *) ((u8 *) target + 0x40) = *(f32 *) ((u8 *) state + 0x2E4) + stack[-1];
}

/**
 * @note Address: 0x800277A0
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Forwards 2 argSlots
 * values to fn_80006888, storing its return into dest->result.
 */
void OpForwardTwoValuesResult1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = fn_80006888(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800277D8
 * @note Size: 0x20
 *
 * Batch-mined from g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. `stack[-3]`'s own `+0x68` is treated as the
 * base of a flat pointer array (same "channels" shape as
 * OpSetChannelFloatField0x58/etc. below), indexed by `stack[-2]` with no
 * NULL check on the selected channel before writing `stack[-1]` (as f32)
 * into its `+0x4C` field - retail trusts the caller to pass a valid
 * index/non-NULL channel here (unlike the checked siblings, which
 * also support a `-1` broadcast-to-all-4 mode this one lacks).
 *
 * CORRECTION (file fusion pass, 2026-09): the pre-merge configure.py
 * Object() comment claimed "TRUE 100%, confirmed via raw_bytes_match"
 * for this function - re-verified false via raw_bytes_match against
 * the leftover pre-merge .o (retail=32 bytes, ours=68 bytes, 9 real
 * diffs) both before and after this merge (byte-identical diff in
 * both cases, so the merge itself changed nothing - this was already
 * a stale/incorrect Matching claim). Real logic above is unchanged and
 * still believed correct; the actual codegen gap has not been
 * investigated.
 */
void OpSetIndexedChannelFloatField0x4C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void **channels = (void **) ((u8 *) stack[-3] + 0x68);
    void *target = channels[stack[-2]];

    *(f32 *) ((u8 *) target + 0x4C) = stack[-1];
}

/**
 * @note Address: 0x800277F8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 3 argSlots values (see
 * game/ActorEventRecord.h) to a 3-arg target. Reached only through
 * g_actorEventOpcodeTable, entry 204 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardThreeValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80055B60(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80027828
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, entry 86 of the
 * 508-entry dispatch table (.data:0x80166C58, see
 * game/ActorEventRecord.h; no direct `bl` callers found anywhere else
 * in the project). Real logic confirmed via ground-truth disasm:
 * forwards `stack[-4]`/`stack[-3]`/`stack[-2]` plus
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-1]) + 4 to fn_8003B620
 * (not independently landed).
 */
void OpForwardThreeValuesAndResolvedOffset1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    void *a = (void *) listI[-4];
    void *b = (void *) listI[-3];
    s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

    fn_8003B620(a, b, (void *) listI[-2], (void *) (resolved + 4));
}

/**
 * @note Address: 0x8002788C
 * @note Size: 0x78
 *
 * Writes `stack[-1]` (as f32, loaded once and reused) into each
 * selected channel's own `+0x58` field.
 */
void OpSetChannelFloatField0x58(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    void *target;

    if (index == -1) {
        void **pair = (void **) (base + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
        pair = (void **) ((u8 *) pair + 8);
        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
    }
}

/**
 * @note Address: 0x80027904
 * @note Size: 0x78
 *
 * Sibling of OpSetChannelFloatField0x58 (same shape): writes
 * `stack[-1]` into each selected channel's `+0x40` field.
 *
 * NonMatching, 97.40% fuzzy (13/30 words differ, length matches at
 * 0x78): retail keeps `base` in r3 throughout and re-derives the last
 * 2 channel pointers via `addi r3,r3,0x8` then reusing the SAME +0x68/
 * +0x6c immediate offsets, rather than materializing a separate `pair`
 * pointer already offset to `base+0x68`. Tried 2 structural rewrites -
 * (1) a flat `channels[0..3]` array-subscript form (matching the
 * `else` branch's own style): MWCC over-optimizes this into a shorter,
 * MORE different 116-byte body (25 diffs, length itself wrong); (2) an
 * explicit `base2 = base + 8` local mirroring retail's exact
 * computation shape: identical result to (1), byte-for-byte - MWCC
 * apparently canonicalizes both source shapes to the same output,
 * neither reproduces retail's real register/offset choice. Also tried
 * reordering the 3 top `stack[-N]` local declarations (14 diffs, worse).
 * Reverted to this file's original `pair`-pointer form since it's the
 * closest of everything tried. Same shape/residual almost certainly
 * present in siblings OpSetChannelFloatField0x4C/0x58/0x60/0x6C - not
 * independently re-verified, but don't re-attempt the same 3 rewrites
 * there without a new angle.
 */
void OpSetChannelFloatField0x40(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    void *target;

    if (index == -1) {
        void **pair = (void **) (base + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
        pair = (void **) ((u8 *) pair + 8);
        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
    }
}

/**
 * @note Address: 0x8002797C
 * @note Size: 0x78
 *
 * Sibling of OpSetChannelFloatField0x58 (same shape): writes
 * `stack[-1]` into each selected channel's `+0x6C` field.
 */
void OpSetChannelFloatField0x6C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    void *target;

    if (index == -1) {
        void **pair = (void **) (base + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
        pair = (void **) ((u8 *) pair + 8);
        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
    }
}

/**
 * @note Address: 0x800279F4
 * @note Size: 0x100
 *
 * Same family, but the channel-array base is `stack[-6]` (one more
 * argSlot back than the single-float siblings) and it writes 4
 * consecutive f32 fields (`+0xF0/+0xF4/+0xF8/+0xFC`, likely a Vec4 or
 * RGBA-shaped field) from `stack[-4]/stack[-3]/stack[-2]/stack[-1]`
 * (each loaded once and reused); `stack[-5]` is the channel-select
 * index (-1 = broadcast).
 */
void OpSetChannelFourFloatField0xF0(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-6];
    s32 index = stack[-5];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) stack[-6] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = stack[-4];
            *(f32 *) ((u8 *) target + 0xF4) = stack[-3];
            *(f32 *) ((u8 *) target + 0xF8) = stack[-2];
            *(f32 *) ((u8 *) target + 0xFC) = stack[-1];
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = stack[-4];
            *(f32 *) ((u8 *) target + 0xF4) = stack[-3];
            *(f32 *) ((u8 *) target + 0xF8) = stack[-2];
            *(f32 *) ((u8 *) target + 0xFC) = stack[-1];
        }
        target = pair1->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = stack[-4];
            *(f32 *) ((u8 *) target + 0xF4) = stack[-3];
            *(f32 *) ((u8 *) target + 0xF8) = stack[-2];
            *(f32 *) ((u8 *) target + 0xFC) = stack[-1];
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = stack[-4];
            *(f32 *) ((u8 *) target + 0xF4) = stack[-3];
            *(f32 *) ((u8 *) target + 0xF8) = stack[-2];
            *(f32 *) ((u8 *) target + 0xFC) = stack[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = stack[-4];
            *(f32 *) ((u8 *) target + 0xF4) = stack[-3];
            *(f32 *) ((u8 *) target + 0xF8) = stack[-2];
            *(f32 *) ((u8 *) target + 0xFC) = stack[-1];
        }
    }
}

/**
 * @note Address: 0x80027AF4
 * @note Size: 0x78
 *
 * Sibling of OpSetChannelFloatField0x58 (same shape): writes
 * `stack[-1]` into each selected channel's `+0x60` field.
 */
void OpSetChannelFloatField0x60(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    void *target;

    if (index == -1) {
        void **pair = (void **) (base + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
        pair = (void **) ((u8 *) pair + 8);
        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
    }
}

/**
 * @note Address: 0x80027B6C
 * @note Size: 0x78
 *
 * Sibling of OpSetChannelFloatField0x58 (same shape): writes
 * `stack[-1]` into each selected channel's `+0x4C` field.
 */
void OpSetChannelFloatField0x4C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    void *target;

    if (index == -1) {
        void **pair = (void **) (base + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
        pair = (void **) ((u8 *) pair + 8);
        target = pair[0];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
        target = pair[1];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
    }
}

/**
 * @note Address: 0x80027BE4
 * @note Size: 0xB8
 * @note Match: 97.65% (IMPROVED 2026-09, 26->19 real diffs: `kActorEventFloatZero`
 * was hoisted into one function-top local, forcing MWCC to load it
 * unconditionally before the branch; retail loads it lazily, once per
 * branch, right before first use. Declaring a separate `zero` local
 * block-scoped to each branch - and in the `else` arm, scoped inside the
 * `if (target != NULL)` body rather than before it - reproduces both the
 * placement and the load-per-branch count exactly)
 *
 * Same "channels" family (see this file's top comment). Sibling of
 * MaybeClearChannelBitField0x18 below, but the mask is a fixed 0x4 (not
 * stack[-1]) and it also resets the target's own `+0x48` float to 0.0f.
 * Length now matches exactly; remaining residual is the same
 * register-allocation tie-break documented on MaybeClearChannelBitField0x18/
 * MaybeSetChannelBitField0x18 below (which physical register holds the
 * `pair+8`-incremented pointer vs. the reused target-scratch value in the
 * 3rd/4th sub-block) - tried the same direct-`stack[-3]`/direct-pair[N]-
 * indexing fix that closed 7 more bytes on the sibling bitfield functions
 * here too; it regressed this function (26->29) instead, so not applied.
 */
void MaybeClearChannelFlagAndResetFloat0x48(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    void *target;

    if (index == -1) {
        void **pair = (void **) (base + 0x68);
        f32 zero = kActorEventFloatZero;

        target = pair[0];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
        target = pair[1];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
        pair = (void **) ((u8 *) pair + 8);
        target = pair[0];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
        target = pair[1];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
    } else {
        void **channels = (void **) (base + 0x68);

        target = channels[index];
        if (target != NULL) {
            f32 zero = kActorEventFloatZero;

            *(u16 *) ((u8 *) target + 0x18) &= ~4;
            *(f32 *) ((u8 *) target + 0x48) = zero;
        }
    }
}

/**
 * @note Address: 0x80027C9C
 * @note Size: 0xB0
 * @note Match: 98.80% (IMPROVED 2026-09, 16->9 real diffs: computing the
 * first pair pointer directly from `stack[-3]` instead of through the
 * cached `base` local, and indexing the reassigned `pair` pointer
 * directly (`pair[0]`/`pair[1]`) instead of routing each through a named
 * `target` scratch variable, reproduces retail's register roles for the
 * first two "channels" sub-blocks exactly)
 *
 * Same "channels" family (see this file's top comment). Bit-mask
 * variant targeting the `+0x18` u16 field instead of a plain float
 * store: ANDs `~stack[-1]` into each selected channel's `+0x18` u16
 * field (clears the bits set in `stack[-1]`). Remaining residual (9
 * diffs) is confined to the 3rd/4th sub-block (after `pair = pair + 8`):
 * retail reuses ONE register for the incremented pointer across both
 * remaining loads (`addi r3,r3,0x8` then `lwz r4,0x68(r3)`/
 * `lwz r4,0x6c(r3)`), while MWCC here always materializes the
 * incremented pointer into a fresh register AND separately re-derives
 * the first load's address from the pre-increment base (`addi r6,r5,0x70`
 * / `lwz r5,0x70(r5)`) - a real register-allocation tie-break, not a
 * missing/wrong statement. Tried (2026-09, this pass): a 2-iteration
 * `for` loop over the pair pairs (wrong shape - MWCC emitted a real
 * `mtctr`/`bdnz` loop, 36 diffs); a `static inline` OR-helper called at
 * all 5 sites (5-call-site inlining diverged further, 36 diffs); mutating
 * `base` itself in place instead of a separate `pair` local (lost the
 * `addi` again via constant-folding on the 3rd/4th block, 36 diffs);
 * re-deriving the 2nd pair from `stack[-3]+0x70` directly instead of
 * `pair+8` (10 diffs, worse than the 9 landed here); a `ChannelPair`
 * struct-typed pointer instead of `void**` (27 diffs, much worse). See
 * MaybeSetChannelBitField0x18 below (identical shape/residual) for a
 * ~40min genetic decomp-permuter pass run against this same class of
 * gap - plateaued at score 65 with no further real improvement, not
 * independently re-run here.
 */
void MaybeClearChannelBitField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    void *target;

    if (index == -1) {
        void **pair = (void **) ((u8 *) stack[-3] + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~stack[-1];
        }
        pair = (void **) ((u8 *) pair + 8);
        if (pair[0] != NULL) {
            *(u16 *) ((u8 *) pair[0] + 0x18) &= ~stack[-1];
        }
        if (pair[1] != NULL) {
            *(u16 *) ((u8 *) pair[1] + 0x18) &= ~stack[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) &= ~stack[-1];
        }
    }
}

/**
 * @note Address: 0x80027D4C
 * @note Size: 0xB0
 * @note Match: 98.80% (IMPROVED 2026-09, 16->9 real diffs - see
 * MaybeClearChannelBitField0x18 above for the fix and full residual
 * writeup, identical shape/gap on this `or`-instead-of-`andc` sibling).
 * Also ran a bounded genetic decomp-permuter pass from the
 * pre-improvement (16-diff) baseline (`-j 18 --stall-timeout 460`, ~40
 * real wall-clock minutes, several thousand iterations across many
 * generations): plateaued at score 65 (its own instruction-similarity
 * metric, not a byte count) and never found anything better; its best
 * candidates were semantically-empty perturbations (`pair + 8` computed
 * via `void**` element arithmetic - which would actually be WRONG,
 * `+8*sizeof(void*)` instead of `+8` bytes - and a no-op `index += 0;`),
 * confirming this specific register-allocation tie-break is not
 * reachable by statement-reordering/perturbation alone from this
 * baseline.
 *
 * Bit-set variant (sibling of MaybeClearChannelBitField0x18, `or`
 * instead of `andc`): ORs `stack[-1]` into each selected channel's
 * `+0x18` u16 field.
 */
void MaybeSetChannelBitField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    void *target;

    if (index == -1) {
        void **pair = (void **) ((u8 *) stack[-3] + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= stack[-1];
        }
        pair = (void **) ((u8 *) pair + 8);
        if (pair[0] != NULL) {
            *(u16 *) ((u8 *) pair[0] + 0x18) |= stack[-1];
        }
        if (pair[1] != NULL) {
            *(u16 *) ((u8 *) pair[1] + 0x18) |= stack[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x18) |= stack[-1];
        }
    }
}

/**
 * @note Address: 0x80027DFC
 * @note Size: 0x158
 *
 * Entry 202 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same AllocTask +
 * template-copy shape as OpAllocTaskAndApplySpawnTemplateInline1 below (AllocTask(stack[-3],
 * stack[-5]+0x38, NULL, 0, 0x70), stored into stack[-5]'s own
 * `stack[-4]`-indexed +0x68 table slot; template resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-2])), but with a
 * DIFFERENT destination field mapping and 3 extra packed-word ->
 * paired-float conversions: tmpl's own +0x3C/+0x40/+0x44 fields are
 * each dequantized (real Gekko GQR2-quantized `psq_l`, undecodable by
 * m2c - see kero_ps_math_asm_blocks memory, same technique
 * game/LevelStateUpdate.c already uses for a GQR2 quantize-store) into
 * 2 floats apiece, scaled by the shared paired constant lbl_8029BFFC,
 * and written to the new task's own +0xE0/+0xE8, +0xF0/+0xF8, +0x100/
 * +0x108 fields. Finally stores tmpl's own +0x48 field (u16) into the
 * task's own +0xA, `stack[-5]` into the task's own +0x0 back-pointer,
 * and `stack[-1]` (u16) into the task's own +0xC. NonMatching: the
 * length matches exactly and the psq_l/ps_mul/psq_st mnemonic sequence
 * for all 3 dequantize blocks is byte-identical to retail (confirms the
 * reversed shape is correct); a residual register-allocation gap
 * remains in the simple field-copy loop (f0 vs f3) and the constant
 * pointer's materialization timing.
 */
void OpAllocTaskAndApplySpawnTemplateInlineQuantized1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *owner = (u8 *) listI[-5];
    s32 slotIdx = listI[-4];
    void *task = AllocTask(listI[-3], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        u8 *tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-2]);

        *(s32 *) ((u8 *) task + 0x34) = *(s32 *) (tmpl + 0x4);
        *(f32 *) ((u8 *) task + 0x54) = *(f32 *) (tmpl + 0x8);
        *(f32 *) ((u8 *) task + 0x58) = *(f32 *) (tmpl + 0xC);
        *(f32 *) ((u8 *) task + 0x50) = *(f32 *) (tmpl + 0x10);
        *(f32 *) ((u8 *) task + 0x3C) = *(f32 *) (tmpl + 0x14);
        *(f32 *) ((u8 *) task + 0x40) = *(f32 *) (tmpl + 0x18);
        *(f32 *) ((u8 *) task + 0x5C) = *(f32 *) (tmpl + 0x1C);
        *(f32 *) ((u8 *) task + 0x60) = *(f32 *) (tmpl + 0x20);
        *(f32 *) ((u8 *) task + 0x64) = *(f32 *) (tmpl + 0x24);
        *(f32 *) ((u8 *) task + 0x68) = *(f32 *) (tmpl + 0x28);
        *(f32 *) ((u8 *) task + 0x6C) = *(f32 *) (tmpl + 0x2C);
        *(f32 *) ((u8 *) task + 0x70) = *(f32 *) (tmpl + 0x30);
        *(f32 *) ((u8 *) task + 0x74) = *(f32 *) (tmpl + 0x34);
        *(f32 *) ((u8 *) task + 0x78) = *(f32 *) (tmpl + 0x38);

        {
            s32 stage;
            register void *pTmpl = tmpl;
            register void *pTask = task;
            register void *pStage = &stage;
            register f32 *pConst = lbl_8029BFFC;

#ifdef __MWERKS__ // clang-format off
            ASM {
                lwz    r0, 0x3c(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                psq_l  f0, 0(pConst), 0, 0
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0xe0(pTask), 0, 0
                psq_st f1, 0xe8(pTask), 0, 0

                lwz    r0, 0x40(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0xf0(pTask), 0, 0
                psq_st f1, 0xf8(pTask), 0, 0

                lwz    r0, 0x44(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0x100(pTask), 0, 0
                psq_st f1, 0x108(pTask), 0, 0
            }
#endif // clang-format on
        }

        *(u16 *) ((u8 *) task + 0xA) = (u16) *(s32 *) (tmpl + 0x48);
        *(void **) task = owner;
        *(u16 *) ((u8 *) task + 0xC) = (u16) listI[-1];
    }
}

/**
 * @note Address: 0x80027F54
 * @note Size: 0x100
 *
 * Entry 87 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: allocates a task via AllocTask(stack[-2],
 * stack[-4]+0x38, NULL, 0, 0x70) (same fixed stride=0x70 shape
 * game/ApplySpawnTemplateToTask.c's own comment documents, but with a
 * NULL tick callback here), stores it into stack[-4]'s own
 * `stack[-3]`-indexed (stride 4) +0x68 table slot. If the allocation
 * succeeded, resolves a template via ResolveRelOffsetEntry(record->
 * ownerPtr, stack[-1]) and copies its fields into the new task - the
 * exact same 18-field mapping game/ApplySpawnTemplateToTask.c
 * implements, inlined here rather than called (retail's own machine
 * code for this caller has the copies inline, not a `bl`), then stores
 * `stack[-4]` into the new task's own +0x0 back-pointer field.
 */
void OpAllocTaskAndApplySpawnTemplateInline1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *owner = (u8 *) listI[-4];
    s32 slotIdx = listI[-3];
    void *task = AllocTask(listI[-2], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        u8 *tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

        *(s32 *) ((u8 *) task + 0x34) = *(s32 *) (tmpl + 0x4);
        *(f32 *) ((u8 *) task + 0x54) = *(f32 *) (tmpl + 0x8);
        *(f32 *) ((u8 *) task + 0x58) = *(f32 *) (tmpl + 0xC);
        *(f32 *) ((u8 *) task + 0x50) = *(f32 *) (tmpl + 0x10);
        *(f32 *) ((u8 *) task + 0x3C) = *(f32 *) (tmpl + 0x14);
        *(f32 *) ((u8 *) task + 0x5C) = *(f32 *) (tmpl + 0x18);
        *(f32 *) ((u8 *) task + 0x64) = *(f32 *) (tmpl + 0x1C);
        *(f32 *) ((u8 *) task + 0x68) = *(f32 *) (tmpl + 0x20);
        *(f32 *) ((u8 *) task + 0x70) = *(f32 *) (tmpl + 0x24);
        *(f32 *) ((u8 *) task + 0xE0) = *(f32 *) (tmpl + 0x28);
        *(f32 *) ((u8 *) task + 0xE4) = *(f32 *) (tmpl + 0x2C);
        *(f32 *) ((u8 *) task + 0xE8) = *(f32 *) (tmpl + 0x30);
        *(f32 *) ((u8 *) task + 0xEC) = *(f32 *) (tmpl + 0x34);
        *(f32 *) ((u8 *) task + 0x100) = *(f32 *) (tmpl + 0x38);
        *(f32 *) ((u8 *) task + 0x104) = *(f32 *) (tmpl + 0x3C);
        *(f32 *) ((u8 *) task + 0x108) = *(f32 *) (tmpl + 0x40);
        *(f32 *) ((u8 *) task + 0x10C) = *(f32 *) (tmpl + 0x44);
        *(s16 *) ((u8 *) task + 0xA) = (s16) *(s32 *) (tmpl + 0x48);

        *(void **) task = owner;
    }
}

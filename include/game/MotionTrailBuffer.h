#ifndef GAME_MOTIONTRAILBUFFER_H
#define GAME_MOTIONTRAILBUFFER_H

#include <dolphin/types.h>

/**
 * Global scratch "motion trail / marker history" buffer (real backing
 * storage: game/DolphinRuntimeState.c, .bss, 0x130 bytes; was an opaque
 * `u8 lbl_802639C0[0x130]` byte array). Entirely zeroed in one shot by
 * `OpResetTrailBufferAndComputeScale` (game/ActorEventHandlerCluster_8002E934.c)
 * at the start of each Champion-mode ball/marker sub-state sequence
 * (`DispatchChampionBallMarker`'s own phase 0, game/DispatchChampionBallMarker.c) - every counter below
 * starts back at 0 each cycle, so none of them need to survive across
 * cycles.
 *
 * Holds (at least) 5 independent counted regions, each a parallel-array
 * or scalar-pair "kind id + scaled time" record fed by
 * `g_actorEventOpcodeTable` dispatch handlers in
 * game/ActorEventHandlerCluster_8002E934.c and later drained by
 * `DispatchChampionBallMarker`'s phase 0/7 handlers into `AppendActorHistoryEntry`
 * (game/AppendActorHistoryEntry.c) calls against 2 specific actors
 * (`temp_r30->0x38`/`temp_r30->0x3C`). Every "time" value across every
 * region is computed the same way at its writer
 * (`kOneThirtieth * (f32) rawValue`) and every "kind" value is read the
 * same way (`*(u16 *)(g_actorTable[idx - 1] + 0x14)`, a table-entry's own
 * type/kind field) - the whole buffer is one recurring idiom applied to
 * 3 differently-sized regions, not 3 unrelated designs.
 *
 * Every field below is confirmed via a project-wide audit (2026-09-16) of
 * every file that reads/writes a `lbl_802639C0` byte offset directly, PLUS
 * ground-truth disasm of `OpAppendMotionTrailHistoryEntries` (0x8002EDF4),
 * `OpAppendTrailBufferEntry` (0x8002EFD0), and `DispatchChampionBallMarker`'s own case
 * 0/case 7 blocks (0x8004C60C-0x8004C650, 0x8004C464-0x8004C4B0):
 *
 *  - entryTimes/entryKinds (+0x00/+0x40, 16 entries each): a parallel
 *    f32/u16 pair, written together by `OpAppendTrailBufferEntry`
 *    (indexed by `entryCount`, incremented after each append; retail
 *    re-reads `entryCount` fresh at each use rather than caching it -
 *    matches that function's own doc comment). Drained by
 *    `DispatchChampionBallMarker`'s case 0 (the `doTransition` block): walks BOTH arrays
 *    with 2 independent cursors, one incrementing by `entryTimes`' own
 *    natural 4-byte stride, the other by `entryKinds`' own natural 2-byte
 *    stride (ground-truth-confirmed via disasm at 0x8004C624-0x8004C640 -
 *    `addi r26,r26,0x4` / `addi r25,r25,0x2` - correcting a real bug in
 *    the previously-landed C, which incremented BOTH cursors by 8), and
 *    forwards each pair `(actor=temp_r30->0x38, kind=entryKinds[i],
 *    b=0, time=entryTimes[i])` to `AppendActorHistoryEntry`. 16-entry
 *    capacity is structural (0x40-0x00)/4 == (0x60-0x40)/2 == 16, ending
 *    exactly where the other starts on both sides - no bounds check
 *    confirmed at either writer or reader.
 *  - pairKindA/pairKindB/pairKindADup (+0x60/+0x62/+0x64): 3 independent
 *    u16 scalars (NOT array slots - no confirmed loop/index touches
 *    them), all written once by `OpSetTrailBufferPairKindsAndMode`:
 *    pairKindA and pairKindADup both get the SAME value (that function's
 *    own doc comment already notes storing "the first at +0x60 and
 *    +0x64"), pairKindB gets an independent second lookup's kind. Read
 *    back by `DispatchChampionBallMarker`'s case 0, forwarded as the `kind` argument to
 *    3 `AppendActorHistoryEntry` calls against
 *    `temp_r30->0x3C`'s own history (with `lbl_8029D500`/`lbl_8029D504`
 *    as the scaled-time argument instead of a stored time field, since
 *    these are one-shot marker-pair kind ids, not a counted array).
 *  - entryKinds2/entryTimes2 (+0x66/+0xC8, 5 entries each): a second
 *    parallel u16/f32 pair, written together by
 *    `OpAppendMotionTrailHistoryEntries`'s "block 2" (indexed by
 *    `entryCount2`, incremented after each append - no bounds check
 *    confirmed). Real capacity is forced to 5 (not the naively-possible
 *    7 that would fit `+0x66..+0x74`): `entryCount`/`mode` independently
 *    and unambiguously occupy `+0x70`/`+0x72` (see above/below), so
 *    `entryKinds2` cannot extend past `+0x70` without colliding with
 *    them - it ends exactly there with zero slack (`(0x70-0x66)/2 == 5`).
 *    `entryTimes2`'s own matching capacity is likewise 5 (same counter
 *    indexes both arrays in lockstep); its remaining physical bytes
 *    before `+0xE6` are genuinely unconfirmed padding, not additional
 *    slots - see `pad_0xDC` below. No confirmed reader of either array
 *    anywhere in the project (write-only, like `ScaleRecord.unk10`/
 *    `unk14`).
 *  - entryCount (+0x70): u16 counter for the `entryTimes`/`entryKinds`
 *    pair above (see `OpAppendTrailBufferEntry`).
 *  - mode (+0x72): u16, written the literal value `3` by
 *    `OpSetTrailBufferPairKindsAndMode` - a mode/state flag, no confirmed
 *    reader.
 *  - entryCount2 (+0x74): u16 counter for the `entryKinds2`/`entryTimes2`
 *    pair above (see `OpAppendMotionTrailHistoryEntries`'s block 2).
 *  - distanceScale (+0x78): f32, `lbl_8029D004 / lbl_8029D008` - a
 *    computed distance-normalization divisor, set once by
 *    `OpResetTrailBufferAndComputeScale` right after the memset. Read
 *    back by `DispatchChampionBallMarker`'s case 0 as `ComputeDistance3D(dst) /
 *    distanceScale` (see game/DispatchChampionBallMarker.c's own top comment for a
 *    still-open, separately-tracked residual on exactly how retail
 *    computes the numerator this divides).
 *  - ring/ringCounter (+0x7C/+0xC4, 6 entries): a color/time/
 *    prev-counter ring, written by `OpAppendMotionTrailHistoryEntries`'s
 *    "block 1". For the entry at `ringCounter` (pre-increment): `color`
 *    gets a packed RGBA byte word (alpha forced to 0xFF), `time` gets a
 *    scaled value; the entry at `clamp(ringCounter - 1, 0)` gets its OWN
 *    `prevCounter` stamped with the current (pre-increment) `ringCounter`
 *    raw value (ground-truth-confirmed carry-mask clamp idiom at
 *    0x8002EE48-0x8002EE68, matching the already-landed C's plain
 *    ternary). `ringCounter` is then incremented with a bare `addi/sth` -
 *    **no mask or wraparound of any kind exists in this function**
 *    (ground-truth-confirmed - the only reset is the full-buffer memset
 *    at the top of a new cycle). 6-entry capacity is structural
 *    ((0xC4-0x7C)/0xC == 6, ending exactly at `ringCounter` with zero
 *    slack) but NOT enforced: nothing stops `ringCounter` from exceeding
 *    5 within a single cycle and overwriting `ringCounter` itself (and
 *    beyond) with ring data - a genuine latent retail bug/quirk, not a
 *    transcription error on this project's side. No confirmed reader of
 *    `ring` anywhere in the project (likely a rendering/trail-visual
 *    consumer outside this audit's file set).
 *  - pad_0xDC: genuinely unconfirmed byte range (+0xDC-+0xE5) - no
 *    consuming file anywhere in the project accesses any offset inside
 *    it - kept as plain byte padding per this project's own standing
 *    rule (kero_data_structure_not_just_bytes): don't guess a name/type
 *    for bytes with no confirmed access site. May simply be
 *    `entryTimes2`'s own unused physical tail (its parallel u16 array is
 *    capped at 5 by the `entryCount`/`mode` collision above; nothing
 *    requires the f32 array to be equally short, but nothing confirms it
 *    is longer either).
 *  - ptrCount (+0xE6): u16 counter for the `actorEntries`/`floatEntries`
 *    pair below (see game/SetActorExtraDataVec3Field0x54.c's
 *    `AppendMotionTrailActor`, TRUE 100% matched - treated as ground truth for this
 *    pair's shape). No bounds check against the structural 9-entry
 *    capacity confirmed at either writer (`AppendMotionTrailActor`) or reader
 *    (`DispatchChampionBallMarker`'s case 7).
 *  - actorEntries (+0xE8, 9 entries): raw `void *` pointers, appended by
 *    `AppendMotionTrailActor`. Drained by `DispatchChampionBallMarker`'s case 7, which walks BOTH
 *    this array and `floatEntries` with a SINGLE cursor incrementing by
 *    their shared 4-byte natural stride (ground-truth-confirmed at
 *    0x8004C47C-0x8004C498 - `addi r27,r27,0x4` - correcting a real bug
 *    in the previously-landed C, which incremented the cursor by 0x10),
 *    dereferencing each stored pointer's own `+0x14` field (a kind/type
 *    id, same convention as `g_actorTable[idx]->+0x14` elsewhere in this
 *    project) and forwarding `(actor=temp_r30->0x38, kind=*(ptr+0x14),
 *    b=0, time=floatEntries[i])` to `AppendActorHistoryEntry`. Real
 *    9-entry capacity: `(0x10C-0xE8)/4 == (0x130-0x10C)/4 == 9`, ending
 *    exactly at the struct's own end on both sides with zero slack.
 *  - floatEntries (+0x10C, 9 entries): f32, parallel to `actorEntries`,
 *    same `ptrCount` index - occupies the struct's exact tail (see
 *    game/SetActorExtraDataVec3Field0x54.c's own doc comment for the
 *    original capacity-9 derivation).
 *
 * `AppendActorHistoryEntry`'s real 4th-arg call-site type mismatch
 * (the previously-shared, now-deleted `include/game/fn_8002F544.h`
 * guessed a different, wrong 3rd/4th argument order) was fixed project-
 * wide as part of this same pass - see
 * include/game/AppendActorHistoryEntry.h.
 */
typedef struct MotionTrailBufferEntry {
    u32 color;         /* +0x00 rel - packed RGBA, alpha forced 0xFF */
    f32 time;          /* +0x04 rel */
    u16 prevCounter;   /* +0x08 rel - the OTHER slot's raw pre-increment ringCounter */
    u8 pad2[2];        /* +0x0A rel - unconfirmed */
} MotionTrailBufferEntry; /* 0xC bytes */

typedef struct MotionTrailBuffer {
    f32 entryTimes[16];              /* +0x00 */
    u16 entryKinds[16];              /* +0x40 */
    u16 pairKindA;                   /* +0x60 */
    u16 pairKindB;                   /* +0x62 */
    u16 pairKindADup;                /* +0x64 - duplicate of pairKindA, see above */
    u16 entryKinds2[5];              /* +0x66 */
    u16 entryCount;                  /* +0x70 */
    u16 mode;                        /* +0x72 - always written literal 3 */
    u16 entryCount2;                 /* +0x74 */
    f32 distanceScale;               /* +0x78 */
    MotionTrailBufferEntry ring[6];  /* +0x7C */
    u16 ringCounter;                 /* +0xC4 - UNMASKED increment, see above */
    f32 entryTimes2[5];              /* +0xC8 */
    u16 trackedKinds[5];             /* +0xDC - the primitive texture ids the decal hook TrailDecalPrimitiveHook binds a texture for */
    u16 ptrCount;                    /* +0xE6 */
    struct Actor *actorEntries[9];  /* +0xE8 */
    f32 floatEntries[9];             /* +0x10C */
} MotionTrailBuffer; /* 0x130 bytes */

#endif

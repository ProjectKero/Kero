#ifndef _GAME_SLOTRECORD
#define _GAME_SLOTRECORD

#include <dolphin/types.h>
#include "game/RampState.h"

/* Real struct type for the array pointed to by g_slotRecords (stride 0xF4,
 * confirmed via MWCC's addressing-mode codegen - a struct-typed array
 * subscript is what makes the compiler emit retail's plain immediate-offset
 * load/store instead of an indexed one, meaning retail's own source really
 * did declare this as a typed struct array, not raw pointer arithmetic; see
 * kero_indexed_load_store_plateau memory). 13 fields confirmed so far -
 * everything else is unnamed padding until a use is found. field0x24
 * through field0x34 (5 consecutive s32 words) are zeroed together by
 * MaybeRunDebugMarkerCallback's per-slot reset loop (game/DebugMarker.c) -
 * confirmed address-only, no independent behavioral meaning found yet.
 *
 * pad_0x38 (0x38-0x70, 0x38 bytes) and pad_0xCC (0xCC-0xEC, 0x20 bytes) are
 * this struct's 2 largest remaining opaque ranges - investigated 2026-09-10
 * and deliberately left unnamed: dsp/BuildDspCommandBuffer.c's own giant
 * per-frame task processor is the ONLY place either range is touched
 * (confirmed via project-wide grep for every other g_slotRecords/SlotRecord*
 * user), and that function's own top comment already explains why its
 * "task"/"voice" pointer can't be trusted field-by-field: the same byte
 * offset means different things depending on which of 3 real records
 * (a per-channel record, a per-task/voice SlotRecord, and a per-note
 * template struct reached via `note`, above) the current local variable
 * actually points to at that point in the function, and disentangling
 * which offsets genuinely belong to SlotRecord itself (vs. the channel or
 * note structs it also walks) was explicitly deferred there as a "future
 * consolidation pass", not attempted under time pressure. Both ranges
 * plausibly hold real per-voice playback-position/note-shape fields
 * (see that file's own extensive inline commentary for what's understood
 * about their runtime behavior) but naming individual SlotRecord fields
 * from that one function's evidence alone risks exactly the kind of wrong
 * guess this project's "name it if you understand it" convention exists
 * to avoid - a future pass with a 2nd independent access site (e.g. once
 * one of the still-undecompiled 0x8010xxxx-0x8011xxxx sound-engine bl
 * callers lands) is the real way to close this. */
typedef struct SlotRecord {
    /* Pointer to this task's live "note" parameter record - confirmed via
     * dsp/IntegrateDspParamDeltas.c's own MaybeIntegrateDspParamDeltas,
     * where the 2nd param (`voice`, real type SlotRecord* - it's walked
     * straight out of the same +0xC "active task" list `next` chases, and
     * its own +0xED reset matches `field0xED` below) reads `voice->note`
     * then several of that pointee's own fields (+0x52..+0x62, s16
     * pitch/volume/pan-style deltas) to integrate into a per-channel
     * accumulator. dsp/BuildDspCommandBuffer.c
     * independently dereferences the exact same offset on its own "task"/
     * "voice" pointer the same way (`temp_r19_2 = *(u8 **) temp_r29;`),
     * corroborating but not itself retyped (that whole function's
     * "task" pointer is deliberately left raw - see its own file comment).
     * The pointee struct's own layout isn't independently confirmed
     * (every known caller treats it as an untyped scratch pointer), so
     * this stays void* rather than a guessed struct pointer. */
    void *note; /* +0x00 */
    /* +0x04/+0x08 remain genuinely unclear: dsp/BuildDspCommandBuffer.c's
     * own "task"/"voice" pointer touches +0x04 (as another void* - a
     * per-task DSP command-stream scratch-buffer cursor, later
     * DCStoreRangeNoSync'd) but +0x04's evidence comes ONLY from that one
     * function's own admittedly-ambiguous pointer (its "task" name is
     * overloaded across 3 different real records in that file - see its
     * own comment), so it's left unnamed rather than guessed from a
     * single risky source; +0x08 has no independent use found at all. */
    u8 pad_0x04[0xC - 0x4];
    /* Doubly-linked "active task" list pointers, confirmed via
     * game/UnlinkTaskFromChannelList.c's own +0xC/+0x10 symmetry writeup
     * (also walked as "next" by dsp/BuildDspCommandBuffer.c's own
     * `M2C_FIELD(var_r14, void **, 0xC)` traversal) - NOT yet retyped to
     * SlotRecord* at either call site (both still use raw `void*` +
     * byte-offset casts, deliberately, since this list-unlink function's
     * own residual gap is a delicate register-allocation tie-break -
     * retyping risks perturbing it without a way to re-verify until this
     * is revisited with a live build). */
    void *next; /* +0xC */
    void *prev; /* +0x10 */
    u8 pad_0x14[0x1C - 0x14];
    s32 field0x1C;
    u8 pad_0x20[0x24 - 0x20];
    s32 field0x24;
    s32 field0x28;
    s32 field0x2C;
    s32 field0x30;
    s32 field0x34;
    u8 pad_0x38[0x70 - 0x38];
    u16 field0x70;
    u8 pad_0x72[0x90 - 0x70 - 2];
    u8 field0x90;
    u8 pad_0x91[0x9C - 0x90 - 1];
    u8 field0x9C;
    u8 pad_0x9D[0xA0 - 0x9C - 1];
    s8 field0xA0;
    u8 pad_0xA1[0xA4 - 0xA1];
    /* Real ramp/modulation-ramp state machine, confirmed 0x28 bytes - see
     * include/game/RampState.h for the full 2-mode (envelope/vibrato)
     * writeup and dsp/PitchRampState.c for its 5 manipulating functions.
     * Nothing accesses this field through a SlotRecord* yet
     * (BuildDspCommandBuffer.c still passes `task+0xA4` as a raw offset,
     * not `&task->ramp`) - update BuildDspCommandBuffer.c's callers if/when
     * that consolidation happens. */
    RampState ramp; /* +0xA4 */
    u8 pad_0xCC[0xEC - 0xCC];
    /* "is this task linked into its channel's active-task list" flag -
     * confirmed via game/UnlinkTaskFromChannelList.c (cleared once
     * unlinked, checked as a no-op guard on entry). */
    u8 linked; /* +0xEC */
    /* Both +0xED and +0xEE are cleared to 0 by game/MaybeLinkTaskToChannelList.c
     * (TRUE 100%) at the exact moment a task is (re-)linked into a channel's
     * active-task list, right alongside `linked`/`channelIdx` - i.e. both
     * are real "fresh task" state, not padding. dsp/BuildDspCommandBuffer.c
     * (NonMatching, 84% fuzzy - corroborating but not itself retyped, see
     * that file's own comment on why) independently confirms both as
     * distinct u8 fields with consistent per-frame roles:
     *   +0xED: a one-shot "explicit fade-out has been started" latch. Set
     *     to 1 exactly when field0x24 bit 0x20 (a "kill/steal this voice"
     *     request - see MaybeLinkTaskToChannelList.c's own comment on that
     *     bit) fires MaybeStartRampFadeOut(ramp, 0xA); tested (`!= 0`) to
     *     gate an early per-record integrate pass, and while still 0 the
     *     per-step loop instead calls MaybeRefreshRampFadeOut whenever a
     *     DIFFERENT bit (field0x24 & 0x40) requests a fade refresh - i.e.
     *     "start" only ever fires once per link, matching the "reset to 0
     *     on link" write here exactly.
     *   +0xEE: cleared here and again by the first per-record integrate
     *     pass right after MaybeIntegrateDspParamDeltas runs; tested
     *     alongside `linked` (`linked != 1 || field0xEE != 0`) as part of
     *     the condition that unlinks a task during that same pass - real
     *     purpose beyond "a carried-over/needs-reintegrate marker, cleared
     *     once consumed" not independently confirmed. */
    u8 field0xED; /* +0xED */
    u8 field0xEE; /* +0xEE */
    /* Owning channel index into lbl_8028CDC0's 0xBC-stride array -
     * confirmed via game/UnlinkTaskFromChannelList.c's own list-head
     * repoint (`lbl_8028CDC0[channelIdx*0xBC]+0x48`). */
    u8 channelIdx; /* +0xEF */
    u8 pad_0xF0[0xF4 - 0xF0];
} SlotRecord;

extern SlotRecord *g_slotRecords;

#endif

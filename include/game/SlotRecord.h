#ifndef _GAME_SLOTRECORD
#define _GAME_SLOTRECORD

#include <dolphin/types.h>

/* Real struct type for the array pointed to by g_slotRecords (stride 0xF4,
 * confirmed via MWCC's addressing-mode codegen - a struct-typed array
 * subscript is what makes the compiler emit retail's plain immediate-offset
 * load/store instead of an indexed one, meaning retail's own source really
 * did declare this as a typed struct array, not raw pointer arithmetic; see
 * kero_indexed_load_store_plateau memory). 10 fields confirmed so far -
 * everything else is unnamed padding until a use is found. field0x24
 * through field0x34 (5 consecutive s32 words) are zeroed together by
 * MaybeRunDebugMarkerCallback's per-slot reset loop (game/DebugMarker.c) -
 * confirmed address-only, no independent behavioral meaning found yet. */
typedef struct SlotRecord {
    u8 pad_0x00[0xC];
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
     * dsp/PitchRampState.c's own top comment for the full 2-mode
     * (envelope/vibrato) writeup and its real `RampState` field layout.
     * Kept as a raw byte blob here (not the real `RampState` type) since
     * that type is currently local to PitchRampState.c and nothing in
     * this project accesses it through a SlotRecord* yet (BuildDspCommandBuffer.c
     * passes `task+0xA4` as a raw offset, not `&task->ramp`) - move
     * RampState to a shared header and retype this field if/when that
     * changes. */
    u8 ramp[0x28]; /* +0xA4 */
    u8 pad_0xCC[0xEC - 0xCC];
    /* "is this task linked into its channel's active-task list" flag -
     * confirmed via game/UnlinkTaskFromChannelList.c (cleared once
     * unlinked, checked as a no-op guard on entry). */
    u8 linked; /* +0xEC */
    u8 pad_0xED[0xEF - 0xED];
    /* Owning channel index into lbl_8028CDC0's 0xBC-stride array -
     * confirmed via game/UnlinkTaskFromChannelList.c's own list-head
     * repoint (`lbl_8028CDC0[channelIdx*0xBC]+0x48`). */
    u8 channelIdx; /* +0xEF */
    u8 pad_0xF0[0xF4 - 0xF0];
} SlotRecord;

extern SlotRecord *g_slotRecords;

#endif

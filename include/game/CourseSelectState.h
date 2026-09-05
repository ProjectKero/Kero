#ifndef _GAME_COURSESELECTSTATE
#define _GAME_COURSESELECTSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* Real per-frame state for GAME_STATE_COURSE_SELECT (3) - the "pick a
 * planet" world-select screen, confirmed via a real screenshot (a rotating
 * 3D "Ribbetopia" planet model with its name/description). Allocated
 * (GameHeapAlloc(0x230), zeroed) by MaybeInitCourseSelectState and pointed
 * to by the real global `lbl_8029C0A8` - the SAME global
 * GAME_STATE_CHARACTER_SELECT's own CharacterSelectState uses (the 2
 * states are never live at once, so they share one allocation slot).
 *
 * CourseSelectState is 0x230 bytes, the EXACT same size as
 * CharacterSelectState, and shares that struct's 0x14 (helpOverlayHandle)
 * and 0x154 (helpOverlayWanted) fields byte-for-byte (confirmed via 3
 * independent call sites each: fn_800BFC14/fn_800BC618 alloc/free gated on
 * these same offsets) - strong evidence both "carousel" menu screens were
 * built from one shared template. Only fields touched by
 * Init/Update/Exit/MaybeUpdateCourseSelectSelection are named here; most of
 * the 0x230 bytes remain unconfirmed padding.
 *
 * THE REAL 3D ROTATION MECHANISM (see MaybeInitCourseSelectState.c and
 * MaybeUpdateCourseSelectSelection.c for the full writeup): unlike
 * CharacterSelectState's own "carousel" field (highlightPulsePhase, later
 * found to only feed a 2D color-tint blend), this screen's rotation is a
 * REAL Mtx44-based transform - MaybeInitCourseSelectState calls
 * game/BuildRotationMatrices.c's own `fn_801420F8` (a real Y-axis
 * rotation-matrix builder: Mtx44Identity + SinCosPoly) once per spawned
 * planet actor and copies the resulting 3x3 rotation submatrix into that
 * actor's own render-slot transform fields (+0x44..+0x64 on the shared
 * `lbl_80262AD8[2]` record - the SAME field range game/CharacterSelectState.c's
 * own render-slot write touches, confirming this is a real GX/actor
 * transform slot, not 2D UI state). MaybeUpdateCourseSelectSelection then
 * RE-BUILDS that same 3x3 submatrix every frame during a world-switch
 * transition by hand (inlined SinCosPoly + paired-single ps_merge/ps_neg,
 * matching fn_801420F8's exact cos/0/-sin / 0/1/0 / sin/0/cos cell layout),
 * blending the Y-axis angle between 2 entries of `lbl_80168548` via
 * GetHermiteWeight01 - and those angle entries are REAL evenly-spaced
 * carousel positions: `lbl_80168548[0..5]` = {pi, 1.885, 0.6283, -0.6283,
 * -1.885, -pi} radians, i.e. {180, 108, 36, -36, -108, -180} degrees - 5
 * positions exactly 72 degrees apart around a full circle (the +-180
 * degree entries are the same physical spot mod 2*pi). This IS the real
 * rotating carousel: each of up to 5 visible planets sits at its own
 * 72-degree Y-axis rotation slot, and confirming a new world smoothly
 * rotates the shared render slot's transform from its old slot angle to
 * its new one via a real Hermite-eased Mtx44 rotation, not a 2D sprite
 * swap. */
typedef struct CourseSelectState {
    u8 phase;         /* 0x00: dispatch index into the real 10-entry (0-9) substep table lbl_8016850C+0xC (3 leading floats at lbl_80168500/lbl_8016850C-0xC are unrelated pooled constants, not part of the table itself) */
    u8 prevPhase;     /* 0x01: previous phase, latched whenever phase changes */
    u8 phaseEntered;  /* 0x02: reset to 0 on every phase change; MaybeUpdateCourseSelectSelection (substep 7) checks this ==0 to run its own one-time phase-entry setup (allocate the cursor widget, look up + store this world's localized name) */
    u8 pad03[8 - 3];  /* 0x03: unconfirmed */
    f32 pulsePhase;   /* 0x08: advances by elapsedFrames*lbl_8029D3F0 each Update call and wraps at lbl_8029D3F4 - same accumulator shape as CharacterSelectState's own (ruled-out) highlightPulsePhase; NOT read anywhere in Init/Update/Exit/MaybeUpdateCourseSelectSelection, so its real consumer is one of this screen's own 6 not-yet-decompiled substep handlers (lbl_8016850C indices 0-6) - left unconfirmed rather than assumed either way */
    void *cursorWidget; /* 0x0C: an fn_800BB0F4-allocated list/cursor widget handle, opened by MaybeUpdateCourseSelectSelection's phase-entry setup, closed via fn_800BAF34/fn_800BAFC4/fn_800BA768 */
    u8 pad10[0x14 - 0x10]; /* 0x10: unconfirmed */
    u32 helpOverlayHandle; /* 0x14: SAME offset/role as CharacterSelectState's own field - an fn_800BFC14-allocated handle, freed via fn_800BC618 when helpOverlayWanted becomes 0 */
    s32 planetActorCount; /* 0x18: count of successfully-spawned planet actors, incremented once per successful entry in Init's own per-course spawn loop */
    void *field0x1C;  /* 0x1C: scratch actor pointer used transiently while spawning the primary/first planet actor in Init; real persistent meaning past that point unconfirmed */
    void *planetActors[(0x38 - 0x20) / 4]; /* 0x20: one spawned planet-actor pointer per lbl_80262718+0x180 course-template entry (bounded by lbl_80262718's own +0x54 count byte, empirically <=6 here since state->pads immediately follows at 0x38) */
    PadSlot *pads[4]; /* 0x38: SAME offset/shape as CharacterSelectState's own pads[4] - this frame's 4 cached PadSlot pointers, refreshed every catch-up tick */
    u8 pad48[0xA0 - 0x48]; /* 0x48: unconfirmed */
    f32 worldTransitionBlend; /* 0xA0: 0..1-ish progress accumulator (advances by elapsed deltaTime while targetWorldIndex != currentWorldIndex) driving the Hermite-eased Y-axis rotation blend between the old and new world's carousel angle */
    s8 targetWorldIndex;  /* 0xA4: world slot the pad is currently steering toward (wraps 0..4 - 5 visible carousel slots) */
    s8 currentWorldIndex; /* 0xA5: world slot actually displayed/committed; snapped to targetWorldIndex once worldTransitionBlend crosses its threshold */
    u8 pad_a6[0xA8 - 0xA6]; /* 0xA6: unconfirmed */
    u8 worldSlots[5][0x20]; /* 0xA8: per-visible-world record, own +0x10 = course count for that world, own +0x12 + courseIndex*2 (byte pair) = per-course name-table indices read by MaybeUpdateCourseSelectSelection's cursor nav - real full shape beyond these 3 bytes unconfirmed, kept as raw bytes rather than guessed */
    u8 pad148[0x14C - 0x148]; /* 0x148: unconfirmed */
    s8 cursorCourseIndex; /* 0x14C: which course within worldSlots[currentWorldIndex] the pad cursor currently highlights */
    u8 field0x14D;    /* 0x14D: copied from worldSlots[cursorCourseIndex]+0x12 on A-button confirm */
    u8 field0x14E;    /* 0x14E: copied from worldSlots[cursorCourseIndex]+0x13 on A-button confirm */
    u8 field0x14F;    /* 0x14F: cleared to 0 on A-button confirm */
    s32 field0x150; /* 0x150: nonzero -> Update's phase-7 draw step (fn_8004484C) is SKIPPED */
    s32 helpOverlayWanted; /* 0x154: SAME offset/role as CharacterSelectState's own unk154 - nonzero while PAD_BUTTON_X is held (gates the help overlay), reset every substep-7 phase entry */
    u8 pad158[0x160 - 0x158]; /* 0x158: unconfirmed */
    u8 texCacheEntry160[0xC]; /* 0x160: MaybeFlushMessageTextureCacheEntry destination slot #0 (of 6) */
    u8 texCacheEntry16C[0xC]; /* 0x16C: slot #1 - part of the same 6-slot array, but never targeted by Init's own unpack calls */
    u8 texCacheEntry178[0xC]; /* 0x178: slot #2 */
    u8 texCacheEntry184[0xC]; /* 0x184: slot #3 */
    u8 texCacheEntry190[0xC]; /* 0x190: slot #4 - its own +8 field is read back as `texId198` by Update's draw code */
    u8 texCacheEntry19C[0xC]; /* 0x19C: slot #5 - its own +8 field is read back as `texId1A4` by Update's draw code */
    void *dvdAssetEntry; /* 0x1A8: SAME offset/role as CharacterSelectState's own field - LoadDvdAssetEntry's returned decompressed-asset pointer, cached for teardown */
    s32 *frameCopyPendingPtr; /* 0x1AC: nonzero -> Update calls fn_800BEC88() then later Thunk_800BEC64(this) - same "pending frame-copy" shape as HolePreviewState's own field of the same name */
    u8 pad1B0[0x1B4 - 0x1B0]; /* 0x1B0: unconfirmed */
    void *field0x1B4; /* 0x1B4: nonzero -> Update calls MaybeInitTextRenderState() */
    void *msgTexCacheSlot; /* 0x1B8: a GetMessageTexCacheSlot() result cached during Init, read back for its own +8 field into field0x1BC */
    s32 field0x1BC;   /* 0x1BC: a small id (sign-extended halfword) copied from msgTexCacheSlot's own +8 field */
    u8 pad1C0[0x1F0 - 0x1C0]; /* 0x1C0: unconfirmed */
    u8 digitGlyphIndices[8]; /* 0x1F0: per-slot glyph/sub-rect selector (0 = no glyph drawn) consumed by Update's own phase-8 draw loop - draws up to 8 glyphs from a shared texture, each a 16-byte-stride DrawQuadOffsetX variant of the same base rect, 42px apart; real semantic meaning (a digit string? a hole-count readout?) unconfirmed */
    u8 pad1F8[0x1FC - 0x1F8]; /* 0x1F8: unconfirmed */
    struct {
        void *handle; /* freed via GameHeapFree if non-NULL, then cleared - Exit's own per-slot teardown loop */
        u32 unk4;     /* companion word, real meaning unconfirmed - never independently read in Init/Update/Exit */
    } iconSlots[5];   /* 0x1FC: 5 heap-allocated per-planet-icon handles (stride 8), all freed by Exit's own loop */
    s32 field0x224;   /* 0x224: nonzero gates one of Update's draw-phase branches (BindTextTexture/MTRandomSmall/MaybeDrawTiledScrollBackground block) */
    u8 field0x228;    /* 0x228: also read by Init's own per-savedata-flag scan loop; 0 vs nonzero selects 2 different Update code paths */
    u8 field0x229;    /* 0x229: compared against 0/2 to pick fn_8000DA6C's 2nd argument in Update */
    u8 pad22A[0x230 - 0x22A]; /* 0x22A: unconfirmed */
} CourseSelectState;

/* GAME_STATE_COURSE_SELECT (3)'s real init/update/exit - see this header's
 * own struct writeup and include/game/GameState.h's enum entry. Matches
 * CharacterSelectState's own 4-arg Init convention (gameStates/prevState/
 * initFlag/stateIndex - all 4 confirmed unread by this function's own body,
 * same as that sibling). */
void MaybeInitCourseSelectState(void *gameStates, s32 prevState, s32 initFlag, s32 stateIndex);
void MaybeUpdateCourseSelectState(s32 elapsedFrames);
void MaybeExitCourseSelectState(void);

/* Real substep-7 handler (was fn_800451D4) - the confirmed "look up this
 * world's localized name" AND "pad-driven world/course cursor + smoothed
 * carousel rotation" step. See this file's own struct-level comment and
 * this function's own file for the full writeup. Real signature confirmed
 * via disasm: `pad` is state->planetActors-adjacent PadSlot* coincidentally
 * still live in r4 at the substep dispatch call site (same "coincidentally
 * live argument" class as CharacterSelectState's own phase-handler `heldOr`
 * argument), `dt` is a small pooled elapsed-time constant (lbl_8029D3F0),
 * NOT the real elapsedFrames value. */
s32 MaybeUpdateCourseSelectSelection(CourseSelectState *state, PadSlot *pad, f32 dt);

#endif

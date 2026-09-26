#ifndef _GAME_COURSESELECTSTATE
#define _GAME_COURSESELECTSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* Real per-frame state for GAME_STATE_COURSE_SELECT (3) - the "pick a
 * planet" world-select screen, confirmed via a real screenshot (a rotating
 * 3D "Ribbetopia" planet model with its name/description). Allocated
 * (GameHeapAlloc(0x230), zeroed) by MaybeInitCourseSelectState and pointed
 * to by the real global `g_selectScreenState` - the SAME global
 * GAME_STATE_CHARACTER_SELECT's own CharacterSelectState uses (the 2
 * states are never live at once, so they share one allocation slot).
 *
 * CourseSelectState is 0x230 bytes, the EXACT same size as
 * CharacterSelectState, and shares that struct's 0x14 (helpOverlayHandle)
 * and 0x154 (helpOverlayWanted) fields byte-for-byte (confirmed via 3
 * independent call sites each: SetupHubTransitionHintWidget/ReleasePadTriggerPopupRecord alloc/free gated on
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
 * `g_renderSlotHandleTable[2]` record - the SAME field range game/CharacterSelectState.c's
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
    u8 phase;         /* 0x00: dispatch index into lbl_8016850C+0xC (3 leading floats at lbl_80168500/lbl_8016850C-0xC are unrelated pooled constants, not part of the table itself). All 8 of substeps 0-7 are now landed (see MaybeUpdateCourseSelectIdle.c/HintMenu.c/HintSubmenu.c/HintCategoryBrowser.c/TransitionOut.c/PlanetTilt.c/Selection.c); substep 0 (game/MaybeUpdateCourseSelectIdle.c, was fn_800464E8) has a CONFIRMED real `return 0xb` path (ground-truth disasm) - since lbl_8016850C[15] has 2 more real entries past index 12 (fn_80044F3C/fn_80044B74 at table indices 13/14 = phase 10/11), this table is a real 12-entry (phase 0-11) dispatch, not the 10-entry (0-9) previously assumed - phases 10/11 are still unclaimed. */
    u8 prevPhase;     /* 0x01: previous phase, latched whenever phase changes */
    u8 phaseEntered;  /* 0x02: reset to 0 on every phase change; MaybeUpdateCourseSelectSelection (substep 7) checks this ==0 to run its own one-time phase-entry setup (allocate the cursor widget, look up + store this world's localized name) */
    u8 pendingTransitionKind; /* 0x03: read by MaybeUpdateCourseSelectTransitionOut (substep 4) to pick which real GAME_STATE g_nextGameStateIndex becomes once the shared fade-state struct (g_fadeState) finishes fading out: 0->GAME_STATE_LOGO, 1->GAME_STATE_SAVE_SLOT_SELECT, 2->GAME_STATE_SAVE_SCREEN, 4->GAME_STATE_LOADING, 5->GAME_STATE_BOTTLE_CAP (value 3 is a real no-op: skips the whole dispatch that call). UPDATED 2026-09-10: rawdiff confirms value 4 is its own explicit `case 4:`, NOT a generic `default:` catch-all - any value >5 falls out of the switch doing nothing (retail's real compiled binary comparison tree has an explicit `bge <exit>` after the `case 5` test that a true `default:` label could never produce). Only value CONFIRMED set within substeps 0-6 is 4, by MaybeUpdateCourseSelectHintSubmenu (substep 2)'s own "line 1" choice. UPDATED 2026-09-11: found the real external trigger, game/RequestCourseSelectTransitionOut.c (address 0x80045D9C) - sets pendingTransitionKind to its own `kind` parameter (0-5, whichever the caller passes) and forces phase to 4/phaseEntered to 0, genuinely entering this flow from outside substeps 0-7. UPDATED 2026-09-18: TRUE 100%, real caller found - OpForwardTwoValues23 (game/ActorEventHandlerCluster_80027300.c, 0x80027378), a g_actorEventOpcodeTable 2-value forwarder, so the real values 0/1/2/5 actually get passed in practice remain unconfirmed (depends on that opcode's own argSlots at runtime). */
    u8 pad04[8 - 4];  /* 0x04: unconfirmed */
    f32 pulsePhase;   /* 0x08: advances by elapsedFrames*lbl_8029D3F0 each Update call and wraps at lbl_8029D3F4 - same accumulator shape as CharacterSelectState's own (ruled-out) highlightPulsePhase. ALSO independently written/read by MaybeUpdateCourseSelectPlanetTilt (substep 5/6, was fn_800459BC) as a local 0..lbl_8029D3C8 flash/glow timer while state->phase==5 - real intentional dual-purpose field reuse or a coincidental offset collision, not chased further. */
    void *cursorWidget; /* 0x0C: an AllocWidgetRecord-allocated list/cursor widget handle, opened by MaybeUpdateCourseSelectSelection's phase-entry setup, closed via fn_800BAF34/ToggleRecordFlagAndTeardown/fn_800BA768 */
    void *activePopupWidget; /* 0x10: a SECOND, DIFFERENT SetupHubTransitionHintWidget-allocated hint/message-box widget (own real "kind" argument confirmed per-substep: 7 in substep 1, 8 in substep 2, 9 then dynamically 0xA+choice in substep 3 - see game/SetupHubTransitionHintWidget.c's own already-decompiled kind switch for what each kind's box position/line table/language table really is) - polled to completion via AccessBitfieldFlagRecord(widget,&result), closed via ReleasePadTriggerPopupRecord. Distinct from cursorWidget (0x0C, substep 7's own list-cursor) and helpOverlayHandle (0x14, the X-button help overlay) - all 3 widget slots are independent and can be live at different phases. */
    u32 helpOverlayHandle; /* 0x14: SAME offset/role as CharacterSelectState's own field - an SetupHubTransitionHintWidget-allocated handle, freed via ReleasePadTriggerPopupRecord when helpOverlayWanted becomes 0 */
    s32 planetActorCount; /* 0x18: count of successfully-spawned planet actors, incremented once per successful entry in Init's own per-course spawn loop */
    void *field0x1C;  /* 0x1C: scratch actor pointer used transiently while spawning the primary/first planet actor in Init; real persistent meaning past that point unconfirmed */
    void *planetActors[(0x38 - 0x20) / 4]; /* 0x20: one spawned planet-actor pointer per g_resolvedCourseHandle.templates entry (bounded by g_resolvedCourseHandle.courseCount, empirically <=6 here since state->pads immediately follows at 0x38) - see include/game/ResolvedCourseHandle.h */
    PadSlot *pads[4]; /* 0x38: SAME offset/shape as CharacterSelectState's own pads[4] - this frame's 4 cached PadSlot pointers, refreshed every catch-up tick */
    u8 pad48[0x4C - 0x48]; /* 0x48: unconfirmed */
    s32 field0x4C; /* 0x4C: an index into the shared message-texture-cache base (g_renderState+0x1168, via GetTextureCacheSlot) - read (never written) by substep 5/6 (game/MaybeUpdateCourseSelectPlanetTilt.c); a negative value skips that substep's own label-fade-in effect entirely. Real setter not found yet (likely substep 0's own Init-adjacent setup). */
    u8 pad50[0x5C - 0x50]; /* 0x50: unconfirmed */
    f32 orientationBlend; /* 0x5C: substep 5/6's own (game/MaybeUpdateCourseSelectPlanetTilt.c, was fn_800459BC) 0..lbl_8029D384 progress accumulator driving a Hermite-eased QuatSlerp planet-tilt animation - see that file's own writeup. Distinct field from worldTransitionBlend (+0xA0) despite the similar role/shape. */
    u8 pad60[0xA0 - 0x60]; /* 0x60: 4 real 0x10-byte quaternion scratch buffers (+0x60/+0x70 "ambient" from/to, +0x80/+0x90 "render-slot" from/to) confirmed via game/MaybeUpdateCourseSelectPlanetTilt.c's own fn_80142CB4/fn_80143340/QuatSlerp call shapes - kept as one raw block rather than 4 named f32[4] fields since only that one function touches them so far. */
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
    u8 texCacheEntry160[0xC]; /* 0x160: MaybeFlushTextureCacheEntry destination slot #0 (of 6) */
    u8 texCacheEntry16C[0xC]; /* 0x16C: slot #1 - part of the same 6-slot array, but never targeted by Init's own unpack calls */
    u8 texCacheEntry178[0xC]; /* 0x178: slot #2 */
    u8 texCacheEntry184[0xC]; /* 0x184: slot #3 */
    u8 texCacheEntry190[0xC]; /* 0x190: slot #4 - its own +8 field is read back as `texId198` by Update's draw code */
    u8 texCacheEntry19C[0xC]; /* 0x19C: slot #5 - its own +8 field is read back as `texId1A4` by Update's draw code */
    void *dvdAssetEntry; /* 0x1A8: SAME offset/role as CharacterSelectState's own field - LoadDvdAssetEntry's returned decompressed-asset pointer, cached for teardown */
    s32 *frameCopyPendingPtr; /* 0x1AC: nonzero -> Update calls fn_800BEC88(this) then later ForwardToThpPlayerDrawDone(this) - same "pending frame-copy" shape as HolePreviewState's own field of the same name */
    u8 pad1B0[0x1B4 - 0x1B0]; /* 0x1B0: unconfirmed */
    s32 *textWindowPtr; /* 0x1B4: nonzero -> Update calls MaybeInitTextRenderState(textWindowPtr) */
    void *msgTexCacheSlot; /* 0x1B8: a GetTextureCacheSlot() result cached during Init, read back for its own +8 field into field0x1BC */
    s32 field0x1BC;   /* 0x1BC: a small id (sign-extended halfword) copied from msgTexCacheSlot's own +8 field */
    /* 0x1C0-0x1EC: 3 identical 0x10-byte "pulse animation" records (u8
     * phase; pad[3]; f32 timer; f32 threshold; void *actorHandle) -
     * CONFIRMED real shape via substep 0 (game/MaybeUpdateCourseSelectIdle.c,
     * was fn_800464E8/fn_800467F4)'s own ground-truth disasm: only the
     * FIRST (pickerXxx, @0x1C0) and THIRD (blinkXxx, @0x1E0) records are
     * touched by that substep; the middle one (@0x1D0) is initialized
     * identically but never read back by it - real consumer, if any, not
     * found yet. */
    u8 pickerPhase;    /* 0x1C0: substep 0's own local sub-state machine (0/1/4/5) for the stick-driven "planet picker" highlight-ring actor (field0x1CC) - advanced by that substep's own static helper from analog-stick deadzone input. */
    u8 pad1C1[0x1C4 - 0x1C1]; /* 0x1C1: unconfirmed */
    f32 pickerTimer;     /* 0x1C4: counts up by dt while pickerPhase==0/4, compared against pickerThreshold */
    f32 pickerThreshold; /* 0x1C8: randomized (10*rand()+5 or 15*rand()+7.5, per substep 0's own ground-truth disasm) re-arm interval for pickerTimer */
    void *field0x1CC; /* 0x1CC: CONFIRMED set from field0x1C at substep 0's own phase-entry (game/MaybeUpdateCourseSelectIdle.c) - the "planet picker" highlight-ring actor handle, also read by substep 5/6 (game/MaybeUpdateCourseSelectPlanetTilt.c) as a handle argument to fn_800482D4 during its own phase-5 one-time setup. */
    u8 field0x1D0;     /* 0x1D0: set to 0 at substep 0's own phase-entry, same shape as pickerPhase/blinkPhase - real consumer not found yet */
    u8 pad1D1[0x1D4 - 0x1D1]; /* 0x1D1: unconfirmed */
    f32 field0x1D4;    /* 0x1D4: set to 0.0 at substep 0's own phase-entry, same shape as pickerTimer/blinkTimer - real consumer not found yet */
    f32 field0x1D8;    /* 0x1D8: set to 10.0 (lbl_8029D3E8) at substep 0's own phase-entry, same shape as pickerThreshold/blinkThreshold - real consumer not found yet */
    void *field0x1DC;  /* 0x1DC: set from planetActors[0] at substep 0's own phase-entry, same shape as field0x1CC/field0x1EC - real consumer not found yet */
    u8 blinkPhase;     /* 0x1E0: substep 0's own local sub-state machine (0/1/2) driving field0x1EC's own periodic "bob/blink" animation clip (fn_800478EC, random clip index 6-9) */
    u8 pad1E1[0x1E4 - 0x1E1]; /* 0x1E1: unconfirmed */
    f32 blinkTimer;    /* 0x1E4: counts up by dt while blinkPhase==0, compared against blinkThreshold */
    f32 blinkThreshold; /* 0x1E8: randomized (10*rand()+10, per substep 0's own ground-truth disasm) re-arm interval for blinkTimer */
    void *field0x1EC; /* 0x1EC: CONFIRMED set from planetActors[1] at substep 0's own phase-entry (game/MaybeUpdateCourseSelectIdle.c) - a cached actor/UI-element handle whose own +0x10 is a bitflag word (bit 0x40 toggled by substep 5/6's own confirm/cancel transition) and which is passed directly to fn_800478EC. */
    u8 digitGlyphIndices[8]; /* 0x1F0: per-slot glyph/sub-rect selector (0 = no glyph drawn) consumed by Update's own phase-8 draw loop - draws up to 8 glyphs from a shared texture, each a 16-byte-stride DrawQuadOffsetX variant of the same base rect, 42px apart; real semantic meaning (a digit string? a hole-count readout?) unconfirmed */
    u8 pad1F8[0x1FC - 0x1F8]; /* 0x1F8: unconfirmed */
    struct {
        void *handle; /* freed via GameHeapFree if non-NULL, then cleared - Exit's own per-slot teardown loop */
        u32 unk4;     /* companion word, real meaning unconfirmed - never independently read in Init/Update/Exit */
    } iconSlots[5];   /* 0x1FC: 5 heap-allocated per-planet-icon handles (stride 8), all freed by Exit's own loop */
    s32 field0x224;   /* 0x224: nonzero gates one of Update's draw-phase branches (BindTextTexture/MTRandomSmall/DrawTiledScrollBackground block) */
    u8 field0x228;    /* 0x228: also read by Init's own per-savedata-flag scan loop; 0 vs nonzero selects 2 different Update code paths */
    u8 field0x229;    /* 0x229: compared against 0/2 to pick DrawIndexedLevelBox's 2nd argument in Update */
    u8 pad22A[0x230 - 0x22A]; /* 0x22A: unconfirmed */
} CourseSelectState;

/* GAME_STATE_COURSE_SELECT (3)'s real init/update/exit - see this header's
 * own struct writeup and include/game/GameState.h's enum entry. The slot
 * signatures are the uniform per-slot convention resolved in
 * game/GameStates.c (init: void, update: (s32), exit: void); MainLoop's
 * boot/transition dispatch leaves the table base in r3 as an indirect-call
 * pointer-load artifact that no init function reads. */
void MaybeInitCourseSelectState(void);
void MaybeUpdateCourseSelectState(s32 elapsedFrames);
void ExitCourseSelectState(void);

/* Real substep-0 handler (lbl_8016850C[3+0], was fn_800464E8) - the
 * confirmed "idle/browse" phase (see game/MaybeUpdateCourseSelectHintMenu.c's
 * own extern comment, which already names substep 0 this way from the
 * hint-menu family's own return-to-idle dispatch). See this function's own
 * file for the full writeup, including the stick-direction "which planet
 * is the player pointing at" hit-test loop and the pickerPhase/blinkPhase
 * pulse-animation sub-state machines it introduces. Shares
 * MaybeUpdateCourseSelectSelection's own real 3-arg substep signature. */
s32 MaybeUpdateCourseSelectIdle(CourseSelectState *state, PadSlot *pad, f32 dt);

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

/* Real substep 1/2/3 handlers (lbl_8016850C[3+1..3]) - a 3-tier hint/
 * tutorial menu tree reachable from this screen (exact real trigger/on-
 * screen text not identified - only the widget plumbing, dispatch values,
 * and shared state fields are confirmed via ground-truth disasm). See
 * each function's own file for the full writeup. All 3 share
 * MaybeUpdateCourseSelectSelection's own real 3-arg substep signature,
 * even though `pad` goes unused by all 3 (same "real shared function-
 * pointer-table signature" convention as that sibling). */
s32 MaybeUpdateCourseSelectHintMenu(CourseSelectState *state, PadSlot *pad, f32 dt);
s32 MaybeUpdateCourseSelectHintSubmenu(CourseSelectState *state, PadSlot *pad, f32 dt);
s32 MaybeUpdateCourseSelectHintCategoryBrowser(CourseSelectState *state, PadSlot *pad, f32 dt);

/* Real substep-4 handler (lbl_8016850C[3+4]) - the transition-out step
 * this hint-menu family funnels into: fades the shared g_fadeState
 * widget, then jumps to a real GAME_STATE based on
 * state->pendingTransitionKind. See this function's own file for the full
 * writeup. */
s32 MaybeUpdateCourseSelectTransitionOut(CourseSelectState *state, PadSlot *pad, f32 dt);

/* Real substep 5 AND 6 handler (lbl_8016850C[3+5] AND [3+6] both point
 * here) - the confirm ("5") / cancel ("6") planet-tilt animation. See this
 * function's own file for the full writeup, including the real
 * `orientationBlend` field (+0x5C) and quaternion scratch buffers
 * (+0x60/+0x70/+0x80/+0x90) it introduces. */
s32 MaybeUpdateCourseSelectPlanetTilt(CourseSelectState *state, PadSlot *pad, f32 dt);

/* The FUV's switchable objects: bit `id` of the save slot's
 * fuvObjectsShown, render slot g_renderSlotHandleTable[0x32 + id]. */
#define FUV_OBJECT_COUNT 0x22
#define FUV_OBJECT_SLOT_BASE 0x32
#define FUV_OBJECT_HIDDEN 0x40

#endif

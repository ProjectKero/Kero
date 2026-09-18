#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScaleRecord.h"
#include "game/AccumulateOptionalFloat.h"
#include "game/FloatSplitUtil.h"
#include "game/RenderEngine.h"
#include "game/DrawQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/UpdateSlotModeIntegrator.h"
#include "game/fn_8000759C.h"
#include "game/fn_80007B88.h"
#include "game/fn_8000E3A4.h"
#include "game/fn_80062460.h"
#include "game/DrawLevelTickQuad.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/fn_8006DEA4.h"
#include "game/fn_8006E1CC.h"
#include "game/DispatchPlayerSubObjectsByKind.h"
#include "game/CallPerEligiblePlayerSlot.h"
#include "game/DrawChampionActorManagerFrame.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/fn_800BB594.h"
#include "game/fn_800BC8B8.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/DrawChampionAimRibbon.h"
#include "game/DrawChampionTrailMarkerDecal.h"
#include "game/fn_8012F588.h"
#include "game/fn_80140A30.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/DriveRumbleMotor.h"
#include "game/fn_8013F894.h"
#include "game/TickChannelApproachValues.h"

extern PadSlot *g_padStatus;
extern u8 lbl_8016E77C[0x28]; /* Attract Mode's own 10-entry per-state dispatch table, see typedef comment below */
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern s32 lbl_8029C068;
extern f32 g_colorQuantizeScale255[2];

/* 0x800A4FA8 is the SAME already-landed DrawQuadAtCorners this call site's
 * own m2c translation mis-rendered with a spurious 7th float argument (a
 * live-but-unused f-register left over from the preceding screen-rect
 * math, the same "wrong call argument" class this project has hit before)
 * - confirmed via ground-truth disasm at this exact call site: only r3-r8
 * (6 GPRs) are set up before the `bl`. UPDATED 2026-09-05: symbols.txt
 * still had the OLD `fn_800A4FA8` name for this address even though
 * game/DrawQuadAtCorners.c's own rename to the real name had already
 * landed - a real, if purely cosmetic, "relocation differs" false
 * positive on every rawdiff/diff_symbol call against this function until
 * fixed (see kero_sda_base_and_dol_byte_trap-style renamed-symbol-not-
 * updated-in-symbols.txt class of bug). */

extern f32 kRoundDataField0x3CZero;
extern f32 lbl_8029E9F4;   /* 1.0f, matches LevelStateUpdate.c's own lbl_8029C8DC - hoisted into a local (kOne) at function entry below, matching retail's own real prologue float-preload (see this function's own doc comment) */
extern f32 lbl_8029E9FC;   /* per-frame accumulator step for lbl_8029C158, loop-hoisted into a local (accumStep) below */
extern f32 lbl_8029EA6C;   /* "state 6" countdown cap, matches LevelStateUpdate.c's own lbl_8029C90C */
extern f32 lbl_8029EA74;   /* per-level-timer decrement, matches LevelStateUpdate.c's own lbl_8029C9A4 */
extern f32 lbl_8029EA78;   /* fixed per-frame delta-time, matches LevelStateUpdate.c's own lbl_8029C9A0 */
extern f32 lbl_8029EA7C;   /* loop-hoisted into a local (shakeScale) below, feeds the lbl_8029BD84/lbl_8029BD88 "shake"-style pair */
extern f32 lbl_8029EA80;
extern f32 lbl_8029EA84;
extern f32 lbl_8029EA88;
extern f32 lbl_8029EA8C;
extern f32 lbl_8029C158;   /* running elapsed-time accumulator, fed to fn_80140A30 every elapsed frame */
extern f32 lbl_8029BD84;   /* a 2nd copy of the same value stored into lbl_8029BD88 below - real purpose (2 mirrored globals) unconfirmed */
extern f32 lbl_8029BD88;

extern TexturedRect lbl_8016E76C; /* a real TexturedRect (uv rect), matches DrawQuadAtCorners' own confirmed struct */

/* Attract Mode's own 10-entry per-state substate dispatch table
 * (.data:0x8016E77C, size 0x28 = 10 * 4), keyed by g_levelData[0] exactly
 * like Champion mode's own `lbl_80164760+0x14` table - but a SEPARATE,
 * smaller table, and a SIMPLER call shape: confirmed via ground-truth
 * disasm that every entry is called with just `(ctx, activePad, dt)` (2
 * GPRs + 1 float register, activePad NULL when no pad slot is assigned) -
 * NOT champion's 4-arg `(ctx, activePad, table, dt)` shape.
 *
 * RESOLVED 2026-09-05: ground-truth disasm of all 10 real targets
 * (SetupBallisticPowerTurnState/800966BC/80096540/80095BFC/80095B94/80095194/80094F40/
 * 80069BE0/MaybeTryClaimFlaggedSlot2/80094BFC, defined at .data:0x8016E77C
 * in game/sweep_data/sweep_data_8016A5F8.c - see that file's own comment
 * for the real struct-of-function-pointers initializer) answers the
 * standing "does real hole-by-hole scoring hide here" question: NO. This
 * is the SAME generic per-"kind" claim/aim/resolve mini state machine
 * already independently found elsewhere in this codebase (the
 * `lbl_8016E4BC`/`lbl_8016C458` table family, confirmed shared with
 * Champion mode's own per-item dispatch) - slot 8 (the already-landed
 * `MaybeTryClaimFlaggedSlot2`) is the generic "claim this target" step;
 * slot 7 (real name `MaybeUpdateSuddenDeathThrowResult`, was `fn_80069BE0`,
 * by far the largest entry at 0x1494 bytes - see game/
 * MaybeUpdateSuddenDeathThrowResult.c's own top comment for the full
 * writeup) computes a per-throw outcome/proximity code (4-17, read from
 * the active player's own throw-record array, NOT a character selector)
 * and picks one of only 4 shared SFX ids via 2 identical internal jump
 * tables - real per-throw feedback, not a match-level win check. The
 * actual on-screen CAPTION text is not composed there either: its own
 * `fn_80006AA4` callee just re-points the live caption Actor at one of 14
 * pre-existing, pre-composed per-outcome caption Actors
 * (`g_renderSlotHandleTable[code+0x12A]`) - the literal caption strings could not be
 * recovered from static analysis alone (see fn_80006AA4.c's own comment
 * for the full mechanism and why). Slot 9 (0x80094BFC) waits for the
 * throw to land then picks the next per-kind table via the shared
 * `lbl_8016E7A4` row/col remap; slot 4 (0x80095B94) re-invokes
 * `StartNewGameSetup` and on failure sets the real global transition bits
 * (`g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`, `g_nextGameStateIndex = GAME_STATE_LOADING`)
 * to bail back to the loading screen - the mechanism that lets this
 * "preview" scene auto-cycle to another random course with zero player
 * input, reinforcing the "skippable bumper screen" conclusion in
 * include/game/GameState.h's own enum comment rather than undermining it.
 * No per-player win counter, no "first to N" comparison, and no call into
 * the results/scorecard states was found in any of the 10 entries.
 * UPDATED (stale-claim fix): 7 of the other 8 slots (0/SetupBallisticPowerTurnState,
 * 1/SetupAimTurnState, 2/fn_80096540, 3/DispatchAttractModeAimReaction, 4/UpdateAttractModeRetryPhase,
 * 5/UpdateAttractModeDialogPhase, 6/fn_80094F40) already have real, independently
 * decompiled `.c` files with their own detailed per-function writeups
 * (generic per-"kind" aim/throw-setup mechanics, per this table family's
 * shared shape) - only slot 9 (0x80094BFC) is still a genuinely raw,
 * undecompiled `fn_`-addressed gap. None of those 7 have an independently
 * confirmed semantic ROLE distinguishing them from their siblings (which
 * "kind" each represents), so they're kept `fn_`-addressed rather than
 * guessed - out of scope for the question this investigation was
 * answering, matching this table family's existing documented convention.
 *
 * `AttractSubstate` below names `g_levelData[0]`'s own 0-9 slot index per
 * this project's BootStage precedent (include/game/GameBoot.h): the 4
 * slots with an independently confirmed real role (a real function name,
 * or prose behavior confirmed via ground-truth disasm per this comment
 * above) are named; the other 6 (all real, distinct, decompiled-or-not
 * slots) are UNKNOWN_N rather than guessed, per this project's standing
 * rule against inventing plausible-sounding but unverified names. Storage
 * stays plain `u8` (`g_levelData[0]`'s real memory layout, shared with
 * many other unrelated byte fields in the same huge blob) - this enum is
 * for naming the literal slot values compared, not for retyping the
 * storage itself (see include/game/HubTransition.h's own HubPhase
 * precedent for the same convention). */
typedef enum AttractSubstate {
    ATTRACT_SUBSTATE_UNKNOWN_0 = 0,      /* SetupBallisticPowerTurnState - per-turn aim/throw setup, sibling shape to slot 1/StrokePlay's own lbl_8016E4BC[1] (fn_80092000) */
    ATTRACT_SUBSTATE_UNKNOWN_1 = 1,      /* SetupAimTurnState - per-turn aim/throw setup, delegates power-charge logic to fn_80095534 */
    ATTRACT_SUBSTATE_UNKNOWN_2 = 2,      /* fn_80096540 - real purpose not confirmed beyond its own file's writeup */
    ATTRACT_SUBSTATE_UNKNOWN_3 = 3,      /* DispatchAttractModeAimReaction - real purpose not confirmed beyond its own file's writeup */
    ATTRACT_SUBSTATE_RETRY_COURSE = 4,   /* UpdateAttractModeRetryPhase - CONFIRMED: re-invokes StartNewGameSetup, and on failure sets g_gameStateFlags|=0x1000 / g_nextGameStateIndex=GAME_STATE_LOADING to bail back to the loading screen (the auto-cycle-to-another-course mechanism) */
    ATTRACT_SUBSTATE_UNKNOWN_5 = 5,      /* UpdateAttractModeDialogPhase - allocates/positions 2 UI widgets from a per-language table; real role not confirmed */
    ATTRACT_SUBSTATE_UNKNOWN_6 = 6,      /* fn_80094F40 - a render-slot/child-actor sub-state machine; real role not confirmed */
    ATTRACT_SUBSTATE_THROW_RESULT = 7,   /* MaybeUpdateSuddenDeathThrowResult (was fn_80069BE0) - CONFIRMED: computes a per-throw outcome/proximity code and picks a caption/SFX, per this comment above */
    ATTRACT_SUBSTATE_CLAIM = 8,          /* MaybeTryClaimFlaggedSlot2 - CONFIRMED: the generic "claim this target" step shared with the lbl_8016E4BC/lbl_8016C458 table family */
    ATTRACT_SUBSTATE_ADVANCE_KIND = 9    /* fn_80094BFC, still undecompiled - CONFIRMED via ground-truth disasm: waits for the throw to land, then picks the next per-"kind" table via the shared lbl_8016E7A4 row/col remap */
} AttractSubstate;
typedef s32 (*LevelSubStateFnSD)(void *ctx, PadSlot *pad, f32 dt);

/**
 * @note Address: 0x800977A8
 * @note Size: 0x664
 * @note Match: 78.29%
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `update` - real sibling of
 * game/LevelStateUpdate.c's UpdateLevelState (same `g_levelData`
 * blob, same per-elapsed-frame pad-polling/actor-manager-tick/draw
 * structure), but substantially SIMPLER and structurally different in 3
 * confirmed ways:
 *
 * 1) No "message pending" branch at all (no `g_levelData+0x8618` check
 *    anywhere in this function) - `AccumulateLevelTickAndCStickDelta`/`fn_8006E1CC` run
 *    unconditionally every elapsed frame, and the per-state dispatch
 *    always uses the "full" path Champion mode only takes when no
 *    message is pending.
 *
 * 2) The per-state dispatch goes through Attract Mode's OWN, separate,
 *    smaller table (`lbl_8016E77C`, 10 entries, see the typedef comment
 *    above) with a simpler 3-arg call shape - not champion's
 *    `lbl_80164760+0x14` table.
 *
 * 3) A universal "any button exits" check, run for ALL 4 pad slots (not
 *    just the active player) every single elapsed frame, independent of
 *    the per-state dispatch's own return value: if a pad slot is
 *    assigned (`g_levelData+0x2BC/0x2C0/0x2C4/0x2C8` non-NULL) and that
 *    pad's `trg` (newly-pressed-this-frame buttons) has ANY of bits
 *    0x1F70 set (A|B|X|Y|START|Z|R|L - every real button except the
 *    D-pad and C-stick), this IMMEDIATELY sets
 *    `g_nextGameStateIndex = GAME_STATE_LOADING` (0) and
 *    `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`, queuing an unconditional transition
 *    back to the loading/hub screen - confirmed via ground-truth disasm
 *    (4 copies of the identical `lwz`/`cmplwi`/`beq`/`lwz`/`andi. ,0x1f70`
 *    sequence, one per pad slot). Champion mode has nothing resembling
 *    this: its own "reset" check requires the SPECIFIC combo
 *    START+B+X (mask 0x1600) held by the ACTIVE player only, and even
 *    then just sets a flag (`g_resetButtonPressed`) rather than forcing
 *    an immediate state transition. This is the single strongest piece
 *    of evidence that this state is a skippable Attract Mode demo loop,
 *    not real competitive gameplay - see include/game/GameState.h's own
 *    enum comment and game/HubTransition.c's own top comment for the full
 *    writeup this finding feeds into.
 *
 * The live-gameplay tick (actor-manager ticks, per-level timer, "state 6"
 * countdown, shadow-quantization) is otherwise structurally identical to
 * Champion's own (see game/LevelStateUpdate.c's own top comment for the
 * shared mechanics) - `fn_800BB594`/`UpdateActivePadTriggerPopupRecords` are called with pad
 * slot 0's own `trg` directly (confirmed via disasm - NOT an OR across
 * all active players' pads like Champion's own equivalent block).
 *
 * The draw path runs unconditionally every call (no state 8/9 loading/
 * movie sub-dispatch like Champion has): the same trail-quantization
 * block (hand-transcribed `ps_mul` asm island, see
 * kero_ps_math_asm_blocks memory) and the SAME `DrawChampionTrailMarkerDecal`/
 * `DrawChampionAimRibbon` calls, but Champion's entire "draw other players"
 * visibility loop and billboard-camera-invert-matrix block are both
 * ABSENT here - replaced by 2 different, Attract-Mode-only calls
 * (`fn_8000759C`/`fn_80007B88`, both real confirmed `(ctx, actorManager)`
 * shape) and a conditional quad draw (binds a texture via
 * `Thunk_800A52D8`/`BindTextTexture` off a render-slot handle read from
 * `g_renderSlotHandleTable[0x256]` - the SAME 640-entry render-slot-handle array
 * Champion's own code and game/ShopMenuGrid.c already use, just a
 * different fixed index than Champion's own `[7]` "camera target" slot -
 * then draws a screen-space quad at corners derived from
 * `lbl_8029EA80..8029EA8C` and the "shake"-style `lbl_8029BD84`/
 * `lbl_8029BD88` pair). Real struct shape of the render-slot's own
 * pointed-to record (the `+0x14`/`+8`/`+0x2E` fields read here) is NOT
 * independently confirmed - kept as raw offset casts rather than a
 * guessed struct, honestly flagged rather than inventing wrong field
 * names.
 *
 * CONFIRMED 2026-09-10: this quad IS the pulsing "DEMO" watermark the user
 * remembers seeing in-game (see include/game/GameState.h's own updated
 * enum comment for the full behavioral writeup). 3 independent lines of
 * evidence: it has NO Champion-mode equivalent; its pulsing half-size
 * below (`shake`) is computed as `1.0f - shakeScale * fabsf(oscillator)`
 * every frame, exactly the `base + constant*abs(sin(timer))` pulse shape
 * the user independently described BEFORE being told this formula; and its
 * fixed screen position, reconstructed from the real retail float
 * constants (`lbl_8029EA88`=150.0/`lbl_8029EA8C`=370.0 center,
 * `lbl_8029EA80`=32.0/`lbl_8029EA84`=128.0 max pulse half-extents, all 4
 * read directly from orig/GKREB2's DOL), works out to screen X~22-278 and
 * Y~338-402 (assuming 640x480 - roughly the left 3-43% across, 70-84% down)
 * - the user independently confirmed (before being told these numbers)
 * that the watermark sits "on the left side of the screen near the
 * bottom", an exact match. The bound texture's own pixel content still
 * can't be read from static analysis (DVD asset data), so the literal
 * "DEMO" text itself remains unverified pixel-for-pixel, but the draw
 * mechanism/position/pulse match is conclusive enough to treat this as
 * closed rather than a candidate.
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees) - real control flow/field offsets/call
 * shapes above are all confirmed via m2c + ground-truth disasm
 * cross-check, not guessed.
 *
 * UPDATED 2026-09-05, 73.3% -> 77.7% fuzzy_match_percent:
 *   - fixed a real symbols.txt gap: `DrawQuadAtCorners` (game/
 *     DrawQuadAtCorners.c) had been renamed from `fn_800A4FA8` in its own
 *     .c file, but symbols.txt was never updated to match - dtk's own
 *     retail-side disasm kept generating the OLD name for that address,
 *     making every rawdiff/diff_symbol run against THIS function report a
 *     spurious "relocation differs" at that call site even though both
 *     sides genuinely called the same real address. Fixed by renaming the
 *     symbols.txt entry to match (see this file's own extern comment
 *     above for the full history).
 *   - hoisted `lbl_8029E9FC`/`lbl_8029EA7C`/`lbl_8029E9F4` into local
 *     variables (`accumStep`/`shakeScale`/`kOne`) read once at function
 *     entry: ground-truth disasm of retail's own prologue shows all 3
 *     pre-loaded into callee-saved float registers (f28/f29/f30) BEFORE
 *     the per-elapsed-frame loop even starts, not re-read fresh at each
 *     use the way this file's OWN doc comment already flagged 2 of the 3
 *     as "loop-hoisted" - reading the bare globals let MWCC decide for
 *     itself whether to keep them resident, which it wasn't doing.
 *     Confirmed via the relocation-SET-comparison technique (every
 *     symbol retail's disasm references vs every one this compile's own
 *     object references): the 3 constants now appear correctly hoisted
 *     into callee-saved float registers on both sides, just under
 *     different physical register NUMBERS (f31/f30/f29 here vs f28/f29/
 *     f30 in retail) - a remaining register-tiebreak, not a missing
 *     hoist, and retail's prologue still saves one more float register
 *     (f28-adjacent) than this compile does (real size 1636 vs this
 *     compile's 1604 bytes) - a genuine, still-open, small register-
 *     count gap for a future pass.
 */
void MaybeUpdateLevelStateAttractMode(s32 elapsedFrames, void *stateEntry) {
    u8 *ctx = (u8 *) g_levelData;
    LevelSubStateFnSD *table = (LevelSubStateFnSD *) &lbl_8016E77C;
    s32 i;
    f32 accumStep = lbl_8029E9FC;
    f32 shakeScale = lbl_8029EA7C;
    f32 kOne = lbl_8029E9F4;

    for (i = 0; i < elapsedFrames; i++) {
        s8 activeSlot;

        if (i > 0) {
            *(PadSlot **) (ctx + 0x2BC) = UpdatePadSystem(0);
        } else {
            *(PadSlot **) (ctx + 0x2BC) = g_padStatus;
        }
        *(PadSlot **) (ctx + 0x2C0) = UpdatePadSystem(1);
        AccumulateLevelTickAndCStickDelta(0, 1, ctx);
        fn_8006E1CC(0, 1, ctx);
        *(PadSlot **) (ctx + 0x2C4) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x2C8) = UpdatePadSystem(3);

        activeSlot = ((PlayerRecord *) ctx)[ctx[0xE]].padSlotIndex;

        {
            PadSlot *activePad = (activeSlot == -1) ? NULL
                : *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC);
            s32 newState = table[ctx[0]](ctx, activePad, lbl_8029EA78);

            if (newState >= 0 && newState != ctx[0]) {
                ctx[1] = ctx[0];
                ctx[0] = (u8) newState;
                *(s8 *) (ctx + 2) = 0;
                *(f32 *) (ctx + 0x70C) = kRoundDataField0x3CZero;
            }
        }

        UpdateSlotModeIntegrator(ctx + 0x460, lbl_8029EA78);

        if (*(u32 *) (ctx + 4) & 0x40000000) {
            f32 t = *(f32 *) (ctx + 0x384) - lbl_8029EA74;
            *(f32 *) (ctx + 0x384) = t;
            if (t < kRoundDataField0x3CZero) {
                *(f32 *) (ctx + 0x384) = t + kOne;
            }
        }

        if (ctx[0x778] == 6) {
            *(f32 *) (ctx + 0x8604) = *(f32 *) (ctx + 0x8604) + lbl_8029EA78;
            if (*(f32 *) (ctx + 0x8604) >= lbl_8029EA6C) {
                ctx[0x778] = 0;
            }
        }

        TickChampionActorManagerFrame((s32) g_actorManager, lbl_8029EA78);
        TickChannelApproachValues(ctx + 0x808, lbl_8029EA78);

        {
            /* Real disasm: BOTH calls read pad slot 0's own `trg` field
             * directly - NOT an OR across every active player's pad like
             * game/LevelStateUpdate.c's own equivalent block. */
            s32 trg0 = (*(PadSlot **) (ctx + 0x2BC))->trg;
            fn_800BB594(trg0, lbl_8029EA78);
            UpdateActivePadTriggerPopupRecords(trg0, lbl_8029EA78);
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029EA78);
        AccumulateOptionalFloat((f32 *) *(ScaleRecord **) (ctx + 0x85F4), lbl_8029EA78);
        CallPerEligiblePlayerSlot(ctx, (s32) g_actorManager);
        fn_8013F894((void *) lbl_8029C068, lbl_8029EA78);

        lbl_8029C158 = lbl_8029C158 + accumStep;

        /* Real call confirmed via ground-truth disasm (NOT m2c's own
         * mis-rendering, which dropped the 2nd argument entirely and
         * discarded the return value): `fn_80140A30`'s real header
         * (game/fn_80140A30.h) is a confirmed 2-arg, f32-returning
         * function - this call site only computes a fresh value for the
         * 1st argument, leaving whatever value the preceding calls
         * (AdvanceScreenFadeOverlay/AccumulateOptionalFloat/
         * CallPerEligiblePlayerSlot/fn_8013F894) happened to leave in the 2nd float
         * register - real retail behavior, not a bug introduced here, but
         * the exact intended 2nd value is unconfirmed (kept as `dt`, a
         * plausible incidental survivor). The return value feeds a real
         * scalar "shake" computation (`kOne - shakeScale *
         * fabsf(result)`) stored into both `lbl_8029BD88`/`lbl_8029BD84` -
         * confirmed via disasm (`ps_abs`/`fnmsubs` on the scalar return,
         * NOT the paired-single quantize-store class this project usually
         * hand-transcribes as an asm island; plain C reproduces it here).
         * This SAME pair directly drives the pulsing quad drawn near the
         * end of this function (CONFIRMED 2026-09-10 to be the "DEMO"
         * watermark - see this file's own top comment) via
         * `dx = lbl_8029EA80 * lbl_8029BD88;
         * dy = lbl_8029EA84 * lbl_8029BD84;` - i.e. `shake` here is the
         * literal per-frame pulse scale, `base - constant*abs(sin(timer))`
         * shaped, matching the user's own independently-observed pulse
         * formula. Kept the name "shake" (matches the disasm idiom and an
         * older, still-plausible theory that this same pair also feeds a
         * screen-shake effect elsewhere) rather than renaming to a
         * DEMO-specific name pending texture-content confirmation. */
        {
            f32 result = fn_80140A30(lbl_8029C158, lbl_8029EA78);
            f32 shake = kOne - shakeScale * __fabsf(result);
            lbl_8029BD88 = shake;
            lbl_8029BD84 = shake;
        }

        {
            s32 intPart;
            f32 shadow = g_actorManager->field0x00 * *(f32 *) (ctx + 0x2F4);
            *(f32 *) (ctx + 0x860C) = -MaybeSplitFloatToInt(&intPart, shadow);
        }

        {
            /* Universal "any button exits to the loading screen" check -
             * see this function's own top comment. Runs for all 4 pad
             * slots every elapsed frame, independent of the dispatch
             * table's own return value above. */
            s32 slotOffsets[4] = { 0x2BC, 0x2C0, 0x2C4, 0x2C8 };
            s32 k;
            for (k = 0; k < 4; k++) {
                PadSlot *pad = *(PadSlot **) (ctx + slotOffsets[k]);
                if (pad != NULL && (pad->trg & 0x1F70)) {
                    g_nextGameStateIndex = GAME_STATE_LOADING;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
            }
        }
    }

    DriveRumbleMotor((void *) lbl_8029C068, (((((SaveSlotData *) g_currentSaveSlot)->flags) >> 2) & 1));

    if (ctx[0] >= 1 && ctx[0] < 5) {
        PlayerRecord *player = (PlayerRecord *) (ctx + (s32) ctx[0xE] * 0xA0);
        g_actorManager->field0x28 = (s32) player->field0x24;
    } else {
        g_actorManager->field0x28 = 0;
    }

    fn_80062460();
    MaybeResetTextWindows();
    DrawChampionActorManagerFrame((s32) g_actorManager);
    DispatchPlayerSubObjectsByKind(ctx, (s32) g_actorManager);
    fn_80007B88(ctx, (s32) g_actorManager);

    if (*(u32 *) (ctx + 4) & 0x40000000) {
        void *trail = *(void **) (ctx + 0x480);
        f32 t;

        if (trail == NULL) {
            trail = fn_8012F588(4, 0x200, 0x100);
            *(void **) (ctx + 0x480) = trail;
        } else {
            *(s32 *) ((u8 *) trail + 8) = 0;
        }

        if (*(u32 *) (ctx + 4) & 3) {
            t = *(f32 *) (ctx + 0x450);
            if (t < kOne) {
                t = t + lbl_8029EA78;
                if (t > kOne) {
                    t = kOne;
                }
                *(f32 *) (ctx + 0x450) = t;
            }

            if (*(u32 *) (ctx + 4) & 2) {
                *(f32 *) (ctx + 0x440) = kOne;
                *(f32 *) (ctx + 0x444) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x448) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x44C) = kOne;
            } else {
                *(f32 *) (ctx + 0x440) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x444) = kOne;
                *(f32 *) (ctx + 0x448) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x44C) = kOne;
            }
        } else {
            t = *(f32 *) (ctx + 0x450);
            if (t > kRoundDataField0x3CZero) {
                t = t - lbl_8029EA78;
                if (t < kRoundDataField0x3CZero) {
                    t = kRoundDataField0x3CZero;
                }
                *(f32 *) (ctx + 0x450) = t;
            }
        }

        {
            s32 packed;

            if (*(f32 *) (ctx + 0x450) > kRoundDataField0x3CZero) {
                f32 in4[4];
                f32 out4[4];

                in4[0] = kOne;
                in4[1] = kOne;
                in4[2] = kOne;
                in4[3] = kOne;
                LerpScreenFadeOverlay(out4, in4, (f32 *) (ctx + 0x440), t);

                {
                    register f32 ps0, ps1, ps2;
                    register f32 *outVec = out4;
                    register f32 *scale = g_colorQuantizeScale255;
                    register u8 *dst = (u8 *) &packed;
                    asm {
                        psq_l ps2, 0(outVec), 0, 0
                        psq_l ps0, 0(scale), 0, 0
                        psq_l ps1, 8(outVec), 0, 0
                        ps_mul ps2, ps2, ps0
                        ps_mul ps1, ps1, ps0
                        psq_st ps2, 0(dst), 0, 2
                        psq_st ps1, 2(dst), 0, 2
                    }
                }
            } else {
                packed = -1;
            }

            DrawChampionTrailMarkerDecal(trail, ctx + 0x318, ctx + 0x354, ctx + 0x360, packed, kOne);
        }
        DrawChampionAimRibbon(ctx + 0x300, (*(u32 *) (ctx + 4) >> 1) & 1);
    }

    fn_8000759C(ctx, (s32) g_actorManager);
    SetTextRenderState();
    fn_8000E3A4(ctx);
    DrawLevelTickQuad();
    fn_8006DEA4();

    if (ctx[0] == ATTRACT_SUBSTATE_THROW_RESULT) {
        DrawAttractModeThrowMarkerBoard(ctx + 0x808);
    }

    {
        /* CONFIRMED (2026-09-10) to be the pulsing "DEMO" watermark - see
         * this function's own top comment for the position/pulse-formula
         * match. `slotRec`'s own real struct isn't confirmed; raw offset
         * casts flagged honestly rather than guessed field names.
         *
         * NOTE the `entry` computation below takes the ADDRESS of
         * g_actorManager's own shapeTable FIELD (`&...->shapeTable`, i.e.
         * g_actorManager+0x4C itself), NOT that field's stored pointer
         * VALUE - unlike every other g_actorManager->shapeTable consumer
         * in the codebase (which all dereference it first). Preserved
         * exactly as originally written (same real address either way
         * this struct-field conversion produces) rather than "fixed" to
         * the dereferenced form, since it's unconfirmed whether this is a
         * genuine retail quirk or a latent pre-existing bug - flagged
         * honestly for a future pass rather than silently changed. */
        void *slotRec = (void *) g_renderSlotHandleTable[0x958 / 4];

        if (slotRec != NULL) {
            u8 *entry = (u8 *) &g_actorManager->shapeTable + (*(s16 *) ((u8 *) slotRec + 0x14) * 8);
            u8 *sub = *(u8 **) (entry + 8);
            f32 dx, dy;

            Thunk_800A52D8();
            BindTextTexture(*(u16 *) (sub + 0x2E));
            MaybeSetTevPresetB(1);

            dx = lbl_8029EA80 * lbl_8029BD88;
            dy = lbl_8029EA84 * lbl_8029BD84;
            DrawQuadAtCorners(&lbl_8016E76C, 1,
                (s32) (lbl_8029EA88 - dy), (s32) (lbl_8029EA8C - dx),
                (s32) (lbl_8029EA88 + dy), (s32) (lbl_8029EA8C + dx));
        }
    }

    DrawActiveWidgetRecords();
    fn_800BC8B8();

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

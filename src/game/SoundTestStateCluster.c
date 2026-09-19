#include <dolphin/types.h>
#include <stdio.h>
#include "game/MaybeUpdateSoundTestState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/ScreenFadeOverlay.h"

#include "game/FadeState.h"
#include "game/fn_8013F0F0.h"
#include "game/MaybeUpdateSoundTestSelection.h"
#include <dolphin/pad.h>
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/sweep_800CC44C.h"
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeResetActorManager.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/MaybeInitSoundTestState.h"
#include "game/SetVec3.h"
#include "game/ConfigurePadRepeatState.h"

extern volatile BOOL g_frameUpdateSuspended;
extern PadSlot *g_padStatus;
extern s16 g_nextGameStateIndex;
extern s32 g_gameStateFlags;

/* real SFX name-table entry array, 8-byte stride {u16 field0, u16 field1,
 * char *name} - real field0/field1 roles unconfirmed beyond their use here
 * as LoadAndPlayAmbientTrackFromDvd/fn_800CC594 arguments. */
extern u8 lbl_8029BDD8[8];

/* real VOX name table, 4-byte-stride array of string pointers,
 * runtime-indexed by soundTestState->0x1c */
extern char *lbl_80250F88[];

/* per-tick delta fed to AdvanceScreenFadeOverlay, same role as every other
 * landed *State's own copy of this constant (game/GameBoot.c etc) - real
 * value unconfirmed. */
extern f32 lbl_8029F10C;

/* fn_800CC594's own real body (game/InvokeMarkerCallbackE.c) is void -
 * forwards to the still-unimplemented ForwardToInvokeSoundFnWithCriticalSection(a, 0x7F, 0x40) and
 * returns nothing. THIS call site genuinely stores whatever value is left
 * in r3 afterward into the sound-test state's own sound-handle field, same
 * per-call-site divergence class game/InvokeMarkerCallbackD.c's own comment
 * documents for a sibling call - kept as a locally-typed extern rather than
 * changing the shared void declaration used everywhere else. */
extern u32 fn_800CC594(u16 a);

extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/WaitAndFadeSaveScreenTransition.c's own copy of this same extern */

/**
 * @note Address: 0x800C6888
 * @note Size: 0x14C
 * @note Match: 75.54% (fuzzy)
 *
 * Update handler for game state 6 (sound test debug menu). Real 1-arg
 * signature (s32 elapsedFrames) - was void(void), a stale placeholder
 * (dropped a real argument, see this function's own header comment).
 *
 * Forwards straight into MaybeUpdateSoundTestSelection(soundTestState,
 * elapsedFrames) (the menu's own input/selection-scrolling logic, see
 * game/MaybeUpdateSoundTestSelection.c) unconditionally, then - unless
 * frame updates are globally suspended (g_frameUpdateSuspended) - draws
 * the menu chrome
 * (MaybeResetTextWindows/SetTextRenderState/
 * MaybeDrawFullscreenGradientQuad with 2 packed ARGB constants) and, based
 * on soundTestState's own category byte (+0x18: 0=SFX tab, 1=VOX tab),
 * looks up a name string from one of 2 parallel tables (real
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings, confirmed via direct
 * DOL string reads) and draws it via MaybeForwardSimpleEvent1. Finally
 * draws the shared g_screenFadeOverlay/g_fadeState fade overlays
 * (same dirty-byte-gated pattern this project's own already-landed
 * DrawScreenFadeOverlay establishes) and calls
 * RestoreRenderState/FinishFrameCopy.
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm
 * exactly; the 2 name tables' real full extent/element type aren't
 * independently confirmed - not chased further.
 */
void MaybeUpdateSoundTestState(s32 elapsedFrames) {
    extern void *lbl_8029C1A8; /* the sound-test state's own context, see game/SoundTestState.c */
    void *soundTestState = lbl_8029C1A8;

    MaybeUpdateSoundTestSelection(soundTestState, elapsedFrames);

    if (!g_frameUpdateSuspended) {
        MaybeResetTextWindows();
        SetTextRenderState();
        MaybeDrawFullscreenGradientQuad(0x32645AFF, 0x1E5046FF);

        if (*((u8 *) soundTestState + 0x18) == 0) {
            s32 index = *(s16 *) ((u8 *) soundTestState + 0x1a);
            char buf[256];

            SetFontAtlas(0);
            sprintf(buf, "SFX %3d:%s", index, *(char **) (lbl_8029BDD8 + index * 8 + 4));
            MaybeForwardSimpleEvent1(0x1e, 0x32, 0x12, 0x14, 0, buf, 0xFFFFFFFF);
        } else if (*((u8 *) soundTestState + 0x18) == 1) {
            s32 index = *(s16 *) ((u8 *) soundTestState + 0x1c);
            char buf[256];

            SetFontAtlas(0);
            sprintf(buf, "VOX %3d:%s", index, lbl_80250F88[index]);
            MaybeForwardSimpleEvent1(0x1e, 0x32, 0x12, 0x14, 0, buf, 0xFFFFFFFF);
        }
    }

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        fn_8013F0F0(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

/**
 * @note Address: 0x800C69D4
 * @note Size: 0x3EC
 * @note Match: 92.27% (fuzzy)
 *
 * The sound-test debug menu's own input/scroll handler - called once per
 * elapsed frame by MaybeUpdateSoundTestState (game/MaybeUpdateSoundTestState.c)
 * as `MaybeUpdateSoundTestSelection(soundTestState, elapsedFrames)`.
 *
 * Each iteration: re-polls all 4 pad slots into the state's own +0x0/+0x4/
 * +0x8/+0xC cache (pad 0 is read directly from g_padStatus on the very
 * first iteration only, `UpdatePadSystem(0)` on every later one - a real,
 * intentional asymmetry, not a bug). Converts pad 0's raw analog stick
 * tilt (`prevStickX`/`prevStickY`) into 2 independent accelerating scroll
 * counters (+0x10 horizontal, +0x14 vertical), each producing an "overflow"
 * flag (bits 0x1/0x2 for horizontal -/+ , 0x4/0x8 for vertical -/+) once the
 * counter passes a +-0x1F4 threshold (subtracting/adding 0xC8 to keep
 * accelerating rather than resetting to 0) - the same accelerating-cursor
 * idiom used elsewhere in this project's menu code. These overflow flags
 * are OR'd onto a copy of pad 0's own `trg` (newly-pressed-this-frame)
 * bits, so `PAD_BUTTON_A`/`PAD_BUTTON_B`/`PAD_TRIGGER_R` (real hardware
 * bits) and the 4 synthesized scroll bits share one combined flag word.
 *
 * Dispatches on the state's own tab byte (+0x18: 0=SFX, 1=VOX):
 *  - SFX tab: `PAD_BUTTON_A` previews the selected SFX (`LoadAndPlayAmbientTrackFromDvd`/
 *    `fn_800CC594` using the 2 packed fields at
 *    `lbl_8029BDD8[index]`), `PAD_TRIGGER_R` switches to the VOX tab: any
 *    of the 4 scroll-overflow bits instead just RESETS the SFX index
 *    (+0x1A) to 0 - a real asymmetry with the VOX tab below, not a bug.
 *  - VOX tab: `PAD_BUTTON_A` plays the selected VOX line (`fn_800CC4C8`) or
 *    stops playback if the index is 0 (`ForwardToMaybeSetDebugFlagByte0x4`), `PAD_TRIGGER_R`
 *    switches back to the SFX tab; the 4 scroll-overflow bits step the VOX
 *    index (+0x1C) by -1/+1/-10/+10 with wraparound over 77 entries.
 *  - Either tab: `PAD_BUTTON_B` closes any open sound handle
 *    (`AlsoForwardToMaybeSafeCallFn80109248`) and requests a transition back to
 *    `GAME_STATE_COURSE_SELECT`.
 *  - Outside of a `PAD_BUTTON_B` exit, releasing `PAD_BUTTON_A` also closes
 *    any open sound handle (checked against pad 0's real `held`, not the
 *    combined flag word).
 *
 * Every iteration ends with the same `AdvanceScreenFadeOverlay(&g_screenFadeOverlay,
 * lbl_8029F10C)` tick every other landed *State function in this project
 * performs.
 *
 * NonMatching: real logic 100% confirmed (every call/global/branch matches
 * ground-truth disasm instruction-for-instruction, including 2 real bugs
 * found and fixed over m2c's raw guess - fn_800CC594 over-guessed a 2nd
 * argument from a live-but-unused register, but that function is already
 * landed elsewhere (game/InvokeMarkerCallbackE.c) as genuinely single-arg;
 * and the SFX/VOX index fields at +0x1A/+0x1C are u16, not s16 - m2c's s16
 * guess produced a signed `mulhw`-based divide-by-77 and an extra sign-fix
 * sequence that don't match retail's real unsigned `mulhwu`). Remaining
 * ~210 real word diffs are pure -O4 register-number ties scattered
 * throughout (e.g. pad0's own pointer register, the combined flag word's
 * register, and which operand order `add` uses) - tried several source
 * restructurings (per-branch fresh reads instead of cached locals, a real
 * `switch` instead of if/else to match retail's checked-in-value-1-but-
 * laid-out-case-0-first block order) which each closed real gaps, but a
 * project-wide sweep of every remaining register-number swap wasn't
 * completed - not chased further.
 */
void MaybeUpdateSoundTestSelection(void *state, s32 elapsedFrames) {
    s32 i;

    for (i = 0; i < elapsedFrames; i++) {
        PadSlot *pad0;
        s32 flags;
        u32 held;
        s32 horizAccel;
        s32 vertAccel;
        s32 tab;

        if (i > 0) {
            pad0 = UpdatePadSystem(0);
            *(PadSlot **) ((u8 *) state + 0x0) = pad0;
        } else {
            pad0 = g_padStatus;
            *(PadSlot **) ((u8 *) state + 0x0) = pad0;
        }
        *(PadSlot **) ((u8 *) state + 0x4) = UpdatePadSystem(1);
        *(PadSlot **) ((u8 *) state + 0x8) = UpdatePadSystem(2);
        *(PadSlot **) ((u8 *) state + 0xC) = UpdatePadSystem(3);

        pad0 = *(PadSlot **) ((u8 *) state + 0x0);
        flags = (s32) pad0->trg;
        held = pad0->held;

        if ((s8) pad0->prevStickX < -0x1E) {
            if (*(s32 *) ((u8 *) state + 0x10) == 0) {
                flags |= 1;
            }
            *(s32 *) ((u8 *) state + 0x10) =
                (s8) pad0->prevStickX + *(s32 *) ((u8 *) state + 0x10) + 0x1E;
        } else if ((s8) pad0->prevStickX > 0x1E) {
            if (*(s32 *) ((u8 *) state + 0x10) == 0) {
                flags |= 2;
            }
            *(s32 *) ((u8 *) state + 0x10) =
                ((s8) pad0->prevStickX + *(s32 *) ((u8 *) state + 0x10)) - 0x1E;
        } else {
            *(s32 *) ((u8 *) state + 0x10) = 0;
        }

        if ((s8) pad0->prevStickY < -0x1E) {
            if (*(s32 *) ((u8 *) state + 0x14) == 0) {
                flags |= 4;
            }
            *(s32 *) ((u8 *) state + 0x14) =
                (s8) pad0->prevStickY + *(s32 *) ((u8 *) state + 0x14) + 0x1E;
        } else if ((s8) pad0->prevStickY > 0x1E) {
            if (*(s32 *) ((u8 *) state + 0x14) == 0) {
                flags |= 8;
            }
            *(s32 *) ((u8 *) state + 0x14) =
                ((s8) pad0->prevStickY + *(s32 *) ((u8 *) state + 0x14)) - 0x1E;
        } else {
            *(s32 *) ((u8 *) state + 0x14) = 0;
        }

        horizAccel = *(s32 *) ((u8 *) state + 0x10);
        if (horizAccel < -0x1F4) {
            horizAccel += 0xC8;
            flags |= 1;
            *(s32 *) ((u8 *) state + 0x10) = horizAccel;
        } else if (horizAccel > 0x1F4) {
            horizAccel -= 0xC8;
            flags |= 2;
            *(s32 *) ((u8 *) state + 0x10) = horizAccel;
        }

        vertAccel = *(s32 *) ((u8 *) state + 0x14);
        if (vertAccel < -0x1F4) {
            vertAccel += 0xC8;
            flags |= 4;
            *(s32 *) ((u8 *) state + 0x14) = vertAccel;
        } else if (vertAccel > 0x1F4) {
            vertAccel -= 0xC8;
            flags |= 8;
            *(s32 *) ((u8 *) state + 0x14) = vertAccel;
        }

        if (flags & PAD_BUTTON_B) {
            if (*(u32 *) ((u8 *) state + 0x20) != 0) {
                AlsoForwardToMaybeSafeCallFn80109248();
                *(u32 *) ((u8 *) state + 0x20) = 0;
            }
            *(u8 *) ((u8 *) state + 0x18) = 0xFF;
            g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        } else {
            if (!(held & PAD_BUTTON_A) && *(u32 *) ((u8 *) state + 0x20) != 0) {
                AlsoForwardToMaybeSafeCallFn80109248();
                *(u32 *) ((u8 *) state + 0x20) = 0;
            }

            tab = *(u8 *) ((u8 *) state + 0x18);
            switch (tab) {
            case 0:
                if (flags & PAD_BUTTON_A) {
                    u16 index = *(u16 *) ((u8 *) state + 0x1A);
                    u16 field0 = *(u16 *) (lbl_8029BDD8 + index * 8 + 0);
                    u16 field1 = *(u16 *) (lbl_8029BDD8 + index * 8 + 2);

                    LoadAndPlayAmbientTrackFromDvd((s32) (field1 >> 8), (s32) field0);
                    index = *(u16 *) ((u8 *) state + 0x1A);
                    field1 = *(u16 *) (lbl_8029BDD8 + index * 8 + 2);
                    *(u32 *) ((u8 *) state + 0x20) = fn_800CC594(field1);
                } else if (flags & PAD_TRIGGER_R) {
                    *(u8 *) ((u8 *) state + 0x18) = 1;
                } else {
                    if (flags & 1) {
                        *(u16 *) ((u8 *) state + 0x1A) = 0;
                    }
                    if (flags & 2) {
                        *(u16 *) ((u8 *) state + 0x1A) = 0;
                    }
                    if (flags & 8) {
                        *(u16 *) ((u8 *) state + 0x1A) = 0;
                    }
                    if (flags & 4) {
                        *(u16 *) ((u8 *) state + 0x1A) = 0;
                    }
                }
                break;

            case 1:
                if (flags & PAD_BUTTON_A) {
                    u16 index = *(u16 *) ((u8 *) state + 0x1C);

                    if (index != 0) {
                        fn_800CC4C8(index - 1);
                    } else {
                        ForwardToMaybeSetDebugFlagByte0x4();
                    }
                } else if (flags & PAD_TRIGGER_R) {
                    *(u8 *) ((u8 *) state + 0x18) = 0;
                } else {
                    if (flags & 1) {
                        u16 index = *(u16 *) ((u8 *) state + 0x1C);
                        *(u16 *) ((u8 *) state + 0x1C) = (index + 0x4C) % 77;
                    }
                    if (flags & 2) {
                        u16 index = *(u16 *) ((u8 *) state + 0x1C);
                        *(u16 *) ((u8 *) state + 0x1C) = (index + 1) % 77;
                    }
                    if (flags & 8) {
                        u16 index = *(u16 *) ((u8 *) state + 0x1C);
                        *(u16 *) ((u8 *) state + 0x1C) = (index + 0x43) % 77;
                    }
                    if (flags & 4) {
                        u16 index = *(u16 *) ((u8 *) state + 0x1C);
                        *(u16 *) ((u8 *) state + 0x1C) = (index + 0xA) % 77;
                    }
                }
                break;
            }
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029F10C);
    }
}

/**
 * @note Address: 0x800C6DC0
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 6 (sound test debug menu, confirmed via
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings): silences ambient
 * sound channel 0, calls ForwardToMaybeSetDebugFlagByte0x4 (already landed, game/
 * LevelExitDebugFlagAndSoundThunks.c), clears pad-slot 1's flags, resets
 * the actor manager, then frees and clears this state's own context
 * (lbl_8029C1A8, allocated by MaybeInitSoundTestState below).
 */
void MaybeExitSoundTestState(void) {
    extern void *lbl_8029C1A8;

    SetAmbientSoundChannel(0, 0);

    ForwardToMaybeSetDebugFlagByte0x4();

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A8);

    lbl_8029C1A8 = 0;

}

/**
 * @note Address: 0x800C6E0C
 * @note Size: 0x15C
 * @note Match: 92.18% (fuzzy)
 *
 * Init handler for game state 6 (sound test debug menu) - allocates and
 * zeroes this state's own 0x24-byte context (GameHeapAlloc, stored to
 * lbl_8029C1A8, freed by MaybeExitSoundTestState above), resets the actor
 * manager/font atlases (same shared per-state-entry cleanup every other
 * landed Init*State function in this project does), then sets up a
 * substructure fetched from `g_actorManager+0xc` (real 0xC-0x2C field
 * layout confirmed via disasm as a hand-inlined 3x3 identity-matrix-shaped
 * float fill, real struct/field names unconfirmed) via SetVec3 (now a
 * real, landed Vec3 setter - see game/SetVec3.c) and
 * still-undecompiled ConfigurePadRepeatState, and finally sets up the shared
 * g_screenFadeOverlay fade-in via the newly-landed
 * SetScreenFadeOverlayThresholds (kind=1, thresholds {0,0,0,1}->
 * {0,0,0,0} - opaque-black-to-transparent, same real pooled constants
 * confirmed via direct DOL float read) and
 * SetScreenFadeOverlayEasingType(overlay, 1).
 *
 * NonMatching: every confirmed-named callee/global matches disasm exactly;
 * ConfigurePadRepeatState's own real role is unconfirmed (kept opaque, same class of
 * gap this project already accepts elsewhere for adjacent texture/
 * render-setup clusters) - not chased further.
 */
void MaybeInitSoundTestState(void) {
    extern void *lbl_8029C1A8;
    void *ctx = GameHeapAlloc(0x24);
    void *sub;

    memset(ctx, 0, 0x24);
    lbl_8029C1A8 = ctx;

    MaybeResetActorManager(g_actorManager);
    ResetFontAtlases();

    sub = g_actorManager->primaryWidget;
    *(u8 *) ((u8 *) sub + 0x2f0) = 0;
    SetVec3((f32 *) sub, 0.0f, -1.4f, 0.5f);

    *(f32 *) ((u8 *) sub + 0xc) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x14) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x18) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x1c) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x20) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x24) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x28) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x2c) = 1.0f;
    ConfigurePadRepeatState(1, 0xf, 8, 4);

    {
        Color4f colorStart __attribute__((aligned(16))) = {0.0f, 0.0f, 0.0f, 1.0f};
        Color4f colorEnd __attribute__((aligned(16))) = {0.0f, 0.0f, 0.0f, 0.0f};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart, &colorEnd, 1.0f, -1.4f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

    g_fadeState.phase = 0;
}

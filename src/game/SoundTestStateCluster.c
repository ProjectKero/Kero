#include <dolphin/types.h>
#include "main.h"
#include <stdio.h>
#include "game/UpdateSoundTestState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawMultilineText.h"
#include "game/ScreenFadeOverlay.h"

#include "game/FadeState.h"
#include "game/UpdateSoundTestSelection.h"
#include "game/SoundTestState.h"
#include <dolphin/pad.h>
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/sweep_800CC44C.h"
#include "game/Scene.h"
#include <string.h>
#include "m2c_macros.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/ResetScene.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/InitSoundTestState.h"
#include "game/SetVec3.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/Color4f.h"


/* real SFX name-table entry array, 8-byte stride {u16 field0, u16 field1,
 * char *name} - real field0/field1 roles unconfirmed beyond their use here
 * as LoadAndPlayAmbientTrackFromDvd/PlaySfx arguments. */

/* real VOX name table, 4-byte-stride array of string pointers,
 * runtime-indexed by soundTestState->0x1c */

/* per-tick delta fed to AdvanceScreenFadeOverlay, same role as every other
 * landed *State's own copy of this constant (game/GameBoot.c etc) - real
 * value unconfirmed. */

#include "game/InvokeMarkerCallbackE.h"

#include "game/SetScreenFadeOverlayEasingType.h"


/* The Sound Test's track names, by track. */
char *g_soundTestTrackNames[78] = {
    "(tranquility)",
    "track01",
    "track02",
    "track03",
    "track04",
    "track05",
    "track06",
    "track07",
    "track08",
    "track09",
    "track10",
    "track11",
    "track12",
    "track13",
    "track14",
    "butin_only_1",
    "butin_only_2",
    "jyujyu_a_only",
    "jyujyu_b_only",
    "614",
    "615",
    "616",
    "617",
    "ogs-011",
    "ogs-021",
    "ogs-032",
    "ogs-042",
    "ogs-052",
    "ogs-062",
    "ogs-072",
    "ogs-082",
    "ogs-091",
    "ogs-102",
    "ogs-112",
    "ogs-122",
    "ogs-132",
    "ogs-142",
    "ogs-151",
    "ogs-161",
    "ogs-172",
    "ogs-182",
    "ogs-192",
    "ogs-202",
    "ogs-212",
    "ptb-01",
    "ptb-05",
    "ptb-06",
    "talk",
    "tnb-01",
    "basuket-ufo-01",
    "basuket-ufo-02",
    "basuket-ufo-03",
    "basuket-ufo-04",
    "basuket-ufo-05",
    "nurupon-10",
    "nurupon-11",
    "nurupon-12",
    "nurupon-17",
    "nurupon-222",
    "nurupon-242",
    "dhb-04",
    "gzk_01",
    "prb-01",
    "01pa_talk",
    "02hi_talk",
    "07ob1_talk",
    "19_bo_talk",
    "ouc_01_01",
    "ouc_01_02",
    "ouc_01_03",
    "ouc_01_04",
    "ouc_02_01",
    "ouc_02_02",
    "ouc_02_03",
    "ouc_02_04",
    "ouc_02_05",
    "ouc_02_06",
    NULL,
};

/* A Sound Test sound effect: the bank to load and the effect to play. */
typedef struct SoundTestSfx {
    u16 bank;
    u16 sfx;
    char *name;
} SoundTestSfx;

/* The Sound Test's effects (retail ships an empty list). */
SoundTestSfx g_soundTestSfx[1] = {
    { 0, 0, "" },
};

/**
 * @note Address: 0x800C6888
 * @note Size: 0x14C
 * @note Match: 77.05% (fuzzy)
 *
 * Update handler for game state 6 (sound test debug menu). Real 1-arg
 * signature (s32 elapsedFrames) - was void(void), a stale placeholder
 * (dropped a real argument, see this function's own header comment).
 *
 * Forwards straight into UpdateSoundTestSelection(soundTestState,
 * elapsedFrames) (the menu's own input/selection-scrolling logic, see
 * game/UpdateSoundTestSelection.c) unconditionally, then - unless
 * frame updates are globally suspended (g_frameUpdateSuspended) - draws
 * the menu chrome
 * (ResetRenderState/SetTextRenderState/
 * DrawFullscreenGradientQuad with 2 packed ARGB constants) and, based
 * on soundTestState's own category byte (+0x18: 0=SFX tab, 1=VOX tab),
 * looks up a name string from one of 2 parallel tables (real
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings, confirmed via direct
 * DOL string reads) and draws it via DrawMultilineText. Finally
 * draws the shared g_screenFadeOverlay/g_fadeState fade overlays
 * (same dirty-byte-gated pattern this project's own already-landed
 * DrawScreenFadeOverlay establishes) and calls
 * RestoreRenderState/FinishFrameCopy.
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm
 * exactly; the 2 name tables' real full extent/element type aren't
 * independently confirmed - not chased further.
 */
void UpdateSoundTestState(s32 elapsedFrames) {
    SoundTestState *soundTestState = g_soundTestState;

    UpdateSoundTestSelection(soundTestState, elapsedFrames);

    if (!g_frameUpdateSuspended) {
        ResetRenderState();
        SetTextRenderState();
        DrawFullscreenGradientQuad(0x32645AFF, 0x1E5046FF);

        if (*((u8 *) soundTestState + 0x18) == 0) {
            s32 index = *(s16 *) ((u8 *) soundTestState + 0x1a);
            char buf[256];

            SetFontAtlas(0);
            sprintf(buf, "SFX %3d:%s", index, g_soundTestSfx[index].name);
            DrawMultilineText(0x1e, 0x32, 0x12, 0x14, 0, buf, 0xFFFFFFFF);
        } else if (*((u8 *) soundTestState + 0x18) == 1) {
            s32 index = *(s16 *) ((u8 *) soundTestState + 0x1c);
            char buf[256];

            SetFontAtlas(0);
            sprintf(buf, "VOX %3d:%s", index, g_soundTestTrackNames[index]);
            DrawMultilineText(0x1e, 0x32, 0x12, 0x14, 0, buf, 0xFFFFFFFF);
        }
    }

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

/**
 * @note Address: 0x800C69D4
 * @note Size: 0x3EC
 * @note Match: 92.59% (fuzzy)
 *
 * The sound-test debug menu's own input/scroll handler - called once per
 * elapsed frame by UpdateSoundTestState (game/UpdateSoundTestState.c)
 * as `UpdateSoundTestSelection(soundTestState, elapsedFrames)`.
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
 *    `PlaySfx` using the 2 packed fields at
 *    `g_soundTestSfx[index]`), `PAD_TRIGGER_R` switches to the VOX tab: any
 *    of the 4 scroll-overflow bits instead just RESETS the SFX index
 *    (+0x1A) to 0 - a real asymmetry with the VOX tab below, not a bug.
 *  - VOX tab: `PAD_BUTTON_A` plays the selected VOX line (`fn_800CC4C8`) or
 *    stops playback if the index is 0 (`ForwardToSetDebugFlagByte0x4`), `PAD_TRIGGER_R`
 *    switches back to the SFX tab; the 4 scroll-overflow bits step the VOX
 *    index (+0x1C) by -1/+1/-10/+10 with wraparound over 77 entries.
 *  - Either tab: `PAD_BUTTON_B` closes any open sound handle
 *    (`AlsoForwardToSndFXKeyOff`) and requests a transition back to
 *    `GAME_STATE_WORLD_HUB`.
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
 * found and fixed over m2c's raw guess - PlaySfx over-guessed a 2nd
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
void UpdateSoundTestSelection(SoundTestState *state, s32 elapsedFrames) {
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
            state->pads[0] = pad0;
        } else {
            pad0 = g_padStatus;
            state->pads[0] = pad0;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        pad0 = state->pads[0];
        flags = (s32) pad0->trg;
        held = pad0->held;

        if ((s8) pad0->prevStickX < -0x1E) {
            if (state->horizAccel == 0) {
                flags |= 1;
            }
            state->horizAccel =
                (s8) pad0->prevStickX + state->horizAccel + 0x1E;
        } else if ((s8) pad0->prevStickX > 0x1E) {
            if (state->horizAccel == 0) {
                flags |= 2;
            }
            state->horizAccel =
                ((s8) pad0->prevStickX + state->horizAccel) - 0x1E;
        } else {
            state->horizAccel = 0;
        }

        if ((s8) pad0->prevStickY < -0x1E) {
            if (state->vertAccel == 0) {
                flags |= 4;
            }
            state->vertAccel =
                (s8) pad0->prevStickY + state->vertAccel + 0x1E;
        } else if ((s8) pad0->prevStickY > 0x1E) {
            if (state->vertAccel == 0) {
                flags |= 8;
            }
            state->vertAccel =
                ((s8) pad0->prevStickY + state->vertAccel) - 0x1E;
        } else {
            state->vertAccel = 0;
        }

        horizAccel = state->horizAccel;
        if (horizAccel < -0x1F4) {
            horizAccel += 0xC8;
            flags |= 1;
            state->horizAccel = horizAccel;
        } else if (horizAccel > 0x1F4) {
            horizAccel -= 0xC8;
            flags |= 2;
            state->horizAccel = horizAccel;
        }

        vertAccel = state->vertAccel;
        if (vertAccel < -0x1F4) {
            vertAccel += 0xC8;
            flags |= 4;
            state->vertAccel = vertAccel;
        } else if (vertAccel > 0x1F4) {
            vertAccel -= 0xC8;
            flags |= 8;
            state->vertAccel = vertAccel;
        }

        if (flags & PAD_BUTTON_B) {
            if (state->sfxHandle != 0) {
                AlsoForwardToSndFXKeyOff(state->sfxHandle);
                state->sfxHandle = 0;
            }
            state->tab = 0xFF;
            g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        } else {
            if (!(held & PAD_BUTTON_A) && state->sfxHandle != 0) {
                AlsoForwardToSndFXKeyOff(state->sfxHandle);
                state->sfxHandle = 0;
            }

            tab = state->tab;
            switch (tab) {
            case 0:
                if (flags & PAD_BUTTON_A) {
                    u16 index = state->sfxIndex;

                    LoadAndPlayAmbientTrackFromDvd(g_soundTestSfx[index].sfx >> 8, g_soundTestSfx[index].bank);
                    index = state->sfxIndex;
                    state->sfxHandle = PlaySfx(g_soundTestSfx[index].sfx);
                } else if (flags & PAD_TRIGGER_R) {
                    state->tab = 1;
                } else {
                    if (flags & 1) {
                        state->sfxIndex = 0;
                    }
                    if (flags & 2) {
                        state->sfxIndex = 0;
                    }
                    if (flags & 8) {
                        state->sfxIndex = 0;
                    }
                    if (flags & 4) {
                        state->sfxIndex = 0;
                    }
                }
                break;

            case 1:
                if (flags & PAD_BUTTON_A) {
                    u16 index = state->voxIndex;

                    if (index != 0) {
                        fn_800CC4C8(index - 1);
                    } else {
                        ForwardToSetDebugFlagByte0x4();
                    }
                } else if (flags & PAD_TRIGGER_R) {
                    state->tab = 0;
                } else {
                    if (flags & 1) {
                        u16 index = state->voxIndex;
                        state->voxIndex = (index + 0x4C) % 77;
                    }
                    if (flags & 2) {
                        u16 index = state->voxIndex;
                        state->voxIndex = (index + 1) % 77;
                    }
                    if (flags & 8) {
                        u16 index = state->voxIndex;
                        state->voxIndex = (index + 0x43) % 77;
                    }
                    if (flags & 4) {
                        u16 index = state->voxIndex;
                        state->voxIndex = (index + 0xA) % 77;
                    }
                }
                break;
            }
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
    }
}

/**
 * @note Address: 0x800C6DC0
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 6 (sound test debug menu, confirmed via
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings): silences ambient
 * sound channel 0, calls ForwardToSetDebugFlagByte0x4 (already landed, game/
 * LevelExitDebugFlagAndSoundThunks.c), clears pad-slot 1's flags, resets
 * the scene, then frees and clears this state's own context
 * (g_soundTestState, allocated by InitSoundTestState below).
 */
void ExitSoundTestState(void) {
    SetAmbientSoundChannel(0, 0);

    ForwardToSetDebugFlagByte0x4();

    ClearPadSlotFlags(1U);

    ResetScene(g_scene);

    Z_Free(g_soundTestState);

    g_soundTestState = NULL;

}

/**
 * @note Address: 0x800C6E0C
 * @note Size: 0x15C
 * @note Match: 97.99% (fuzzy)
 *
 * Init handler for game state 6 (sound test debug menu) - allocates and
 * zeroes this state's own 0x24-byte context (Z_Malloc, stored to
 * g_soundTestState, freed by ExitSoundTestState above), resets the actor
 * manager/font atlases (same shared per-state-entry cleanup every other
 * landed Init*State function in this project does), then sets up a
 * substructure fetched from `g_scene+0xc` (real 0xC-0x2C field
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
void InitSoundTestState(void) {
    Scene *scene = g_scene;
    SoundTestState *ctx = Z_Malloc(sizeof(SoundTestState));
    SceneView *view;

    memset(ctx, 0, sizeof(SoundTestState));
    g_soundTestState = ctx;

    ResetScene(scene);
    ResetFontAtlases();

    view = scene->activeView;
    view->status = 0;
    SetVec3(&view->camera.eye.x, 0.0f, 0.5f, -1.4f);

    view->camera.right.x = 1.0f;
    view->camera.right.y = 0.0f;
    view->camera.right.z = 0.0f;
    view->camera.up.x = 0.0f;
    view->camera.up.y = 1.0f;
    view->camera.up.z = 0.0f;
    view->camera.forward.x = 0.0f;
    view->camera.forward.y = 0.0f;
    view->camera.forward.z = 1.0f;
    ConfigurePadRepeatState(1, 0xf, 8, 4);

    {
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, -1.4f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

    g_fadeState.phase = 0;
}

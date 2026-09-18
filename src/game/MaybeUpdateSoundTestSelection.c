#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/sweep_800CC44C.h"

extern PadSlot *g_padStatus;
extern s16 g_nextGameStateIndex;
extern s32 g_gameStateFlags;
#include "game/MaybeUpdateSoundTestSelection.h"
extern u8 lbl_8029BDD8[8]; /* real SFX name-table entry array, 8-byte stride
                            * {u16 field0, u16 field1, char *name} - see
                            * game/MaybeUpdateSoundTestState.c's own copy of
                            * this same extern (real field0/field1 roles
                            * unconfirmed beyond their use here as
                            * LoadAndPlayAmbientTrackFromDvd/fn_800CC594 arguments). */
extern f32 lbl_8029F10C; /* per-tick delta fed to AdvanceScreenFadeOverlay, same
                           * role as every other landed *State's own copy of
                           * this constant (game/GameBoot.c etc) - real value
                           * unconfirmed. */

/* fn_800CC594's own real body (game/InvokeMarkerCallbackE.c) is void -
 * forwards to the still-unimplemented ForwardToInvokeSoundFnWithCriticalSection(a, 0x7F, 0x40) and
 * returns nothing. THIS call site genuinely stores whatever value is left
 * in r3 afterward into the sound-test state's own sound-handle field, same
 * per-call-site divergence class game/InvokeMarkerCallbackD.c's own comment
 * documents for a sibling call - kept as a locally-typed extern rather than
 * changing the shared void declaration used everywhere else. */
extern u32 fn_800CC594(u16 a);

/**
 * @note Address: 0x800C69D4
 * @note Size: 0x3EC
 * @note Match: 92.27%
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

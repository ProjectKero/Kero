#include <dolphin/types.h>
#include <string.h>
#include <dolphin/pad.h>
#include "game/GameSettings.h"
#include "game/OptionsMenu.h"
#include "game/GameState.h"
#include "game/PlayUISound.h"
#include "game/MaybeSetBgmVolume.h"
#include "game/MaybeSetSeVolume.h"
#include "game/HubTransition.h"

extern f32 g_menuCursorScaleMax;   /* shared "highlighted" animation target, see game/LanguageSelectMenu.c's own comment */
extern f32 g_menuCursorScaleMin;   /* shared "dimmed" animation target */
extern f32 g_menuHighlightScaleSpeed; /* shared highlight-scale animation speed multiplier - CONFIRMED = 2.0 via direct DOL byte read at .sdata2:0x8029CC00 (struct.unpack('>f', ...) on build/orig_main.dol), and the 2nd call site (game/MainMenuState.c) uses it identically (step = elapsedSeconds * this)) */

/* MaybePlayUISound's real 1-arg signature (a sound-id-keyed UI SFX trigger) is
 * already confirmed elsewhere in the project (game/OpForwardActorInitValue12.c).
 * MaybeSetSeVolume/MaybeSetBgmVolume (per-value SE/BGM volume setters, matching this
 * function's own bgmVolume/seVolume row handlers) and ForwardZeroArgToSetSoundModeByte (a
 * stereo/mono mode setter) are not yet independently landed - declared
 * locally here with the exact 1-arg shape retail's own disasm shows at
 * every call site in this function. ForwardZeroArgToSetSoundModeByte itself is already
 * confirmed (game/StereoMonoModeThunk.c, byte-exact) to take NO real
 * argument - its callers' own r3 setup is dead, the same K&R-dead-argument
 * shape as GameBoot.c's FlushTextRingSegment1/2 calls (see that file's own
 * comment) - reproduced here as a real 1-arg call to match retail's bytes
 * (ForwardZeroArgToSetSoundModeByte itself is now landed, game/StereoMonoModeThunk.c)
 * at this call site instead of the header's real void(void) signature. */
extern void ForwardZeroArgToSetSoundModeByte(s32 unused);

/**
 * @note Address: 0x80023A8C
 * @note Size: 0x780
 * @note Match: 72.16% (fuzzy)
 *
 * Real Options-menu update handler - see this function's own declaration
 * in game/OptionsMenu.h for the full reachability/identification writeup.
 * NOT byte-matched yet (NonMatching) - ported from a clean m2c decompile
 * with 2 real fixes applied past its raw guess: MaybePlayUISound is called with
 * exactly 1 argument at every site (m2c guessed a stray 2nd `&g_gameSettings`
 * arg at the 0x179 call site and dropped the argument entirely at the
 * switch's own trailing call site - both from the same dead/leftover-
 * register class of bug this project has hit before, e.g.
 * game/DrawEngineFlush.c's fn_8013069C).
 */
s32 MaybeUpdateSoundOptionsMenu(OptionsMenuState *menuState, PadSlot *pad, f32 elapsedSeconds) {
    s32 rowDelta;
    s32 newCursor;
    s32 playSound;
    s32 i;
    f32 step;
    u16 soundMode;

    rowDelta = 0;

    if (menuState->initialized == 0) {
        menuState->xHeld = 0;
        menuState->rowScale[0] = g_menuCursorScaleMax;
        menuState->rowScale[1] = g_menuCursorScaleMin;
        menuState->rowScale[2] = g_menuCursorScaleMin;
        menuState->rowScale[3] = g_menuCursorScaleMin;
        menuState->rowScale[4] = g_menuCursorScaleMin;
        menuState->stereoMono = (u8) (g_gameSettings.soundModeOffset & 1);
        menuState->toggle28 = (u8) ((g_gameSettings.soundModeOffset >> 2) & 1);
        menuState->bgmVolume = g_gameSettings.bgmVolume;
        menuState->seVolume = g_gameSettings.seVolume;
        menuState->controllerType = g_gameSettings.controllerType;

        memset(&menuState->stereoMonoScale, 0, 0x24);
        menuState->stereoMonoScale[1 - menuState->stereoMono] = g_menuCursorScaleMax;
        menuState->toggle28Scale[1 - menuState->toggle28] = g_menuCursorScaleMax;
        menuState->controllerTypeScale[menuState->controllerType] = g_menuCursorScaleMax;

        menuState->cursor = 0;
        menuState->blinkPhase = 0;
        menuState->blinkTimer = 0;
        menuState->initialized = 1;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* back: re-sync the live audio engine to the still-saved settings
         * (discarding any in-progress row edits, which only ever touched
         * menuState's own copy), then leave - resuming Hole Preview
         * directly if that's genuinely where we came from. */
        ForwardZeroArgToSetSoundModeByte((g_gameSettings.soundModeOffset & 1) ^ 1);
        MaybeSetBgmVolume(g_gameSettings.bgmVolume);
        MaybeSetSeVolume(g_gameSettings.seVolume);
        MaybePlayUISound(0x17B);
        if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
            g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return -1;
        }
        return HUB_PHASE_MAIN_MENU;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm: commit every edited row into the real settings blob. */
        soundMode = g_gameSettings.soundModeOffset & ~1;
        if (menuState->stereoMono != 0) {
            soundMode |= 1;
        }
        g_gameSettings.soundModeOffset = soundMode;
        soundMode &= ~4;
        if (menuState->toggle28 != 0) {
            soundMode |= 4;
        }
        g_gameSettings.soundModeOffset = soundMode;
        g_gameSettings.bgmVolume = menuState->bgmVolume;
        g_gameSettings.seVolume = menuState->seVolume;
        g_gameSettings.controllerType = menuState->controllerType;
        MaybePlayUISound(0x179);
        return HUB_PHASE_MAIN_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        rowDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        rowDelta += 1;
    }

    if (rowDelta != 0) {
        newCursor = rowDelta + menuState->cursor;
        if (newCursor >= 0 && newCursor < 5) {
            menuState->blinkPhase = 1;
            menuState->blinkTimer = 0x14;
            menuState->cursor = (u8) newCursor;
            MaybePlayUISound(0x177);
        }
    } else {
        if (pad->trg & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            rowDelta -= 1;
        }
        if (pad->trg & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            rowDelta += 1;
        }

        if (rowDelta != 0) {
            playSound = -1;
            switch (menuState->cursor) {
            case 0:
                if (rowDelta < 0) {
                    if (menuState->stereoMono == 0) {
                        menuState->stereoMono = 1;
                        ForwardZeroArgToSetSoundModeByte(0);
                        playSound = 0x184;
                    }
                } else if (menuState->stereoMono == 1) {
                    menuState->stereoMono = 0;
                    ForwardZeroArgToSetSoundModeByte(1);
                    playSound = 0x184;
                }
                break;
            case 1:
                if (rowDelta < 0) {
                    if (menuState->bgmVolume != 0) {
                        menuState->bgmVolume -= 1;
                        MaybeSetBgmVolume(menuState->bgmVolume);
                        playSound = 0x184;
                    }
                } else if (menuState->bgmVolume < 3) {
                    menuState->bgmVolume += 1;
                    MaybeSetBgmVolume(menuState->bgmVolume);
                    playSound = 0x184;
                }
                break;
            case 2:
                if (rowDelta < 0) {
                    if (menuState->seVolume != 0) {
                        menuState->seVolume -= 1;
                        MaybeSetSeVolume(menuState->seVolume);
                        playSound = 0x184;
                    }
                } else if (menuState->seVolume < 3) {
                    menuState->seVolume += 1;
                    MaybeSetSeVolume(menuState->seVolume);
                    playSound = 0x184;
                }
                break;
            case 3:
                if (rowDelta < 0) {
                    if (menuState->toggle28 != 1) {
                        playSound = 0x184;
                        menuState->toggle28 = 1;
                    }
                } else if (menuState->toggle28 == 1) {
                    playSound = 0x184;
                    menuState->toggle28 = 0;
                }
                break;
            case 4:
                if (rowDelta < 0) {
                    if (menuState->controllerType != 0) {
                        playSound = 0x184;
                        menuState->controllerType -= 1;
                    }
                } else if (menuState->controllerType < 2) {
                    playSound = 0x184;
                    menuState->controllerType += 1;
                }
                break;
            }
            if (playSound >= 0) {
                MaybePlayUISound(playSound);
            }
        }
    }

    step = elapsedSeconds * g_menuHighlightScaleSpeed;

    for (i = 0; i < 5; i++) {
        if (menuState->cursor == i) {
            if (menuState->rowScale[i] < g_menuCursorScaleMax) {
                menuState->rowScale[i] += step;
                if (menuState->rowScale[i] > g_menuCursorScaleMax) {
                    menuState->rowScale[i] = g_menuCursorScaleMax;
                }
            }
        } else if (menuState->rowScale[i] > g_menuCursorScaleMin) {
            menuState->rowScale[i] -= step;
            if (menuState->rowScale[i] < g_menuCursorScaleMin) {
                menuState->rowScale[i] = g_menuCursorScaleMin;
            }
        }
    }

    /* Stereo/Mono row's own 2-button highlight animation. */
    if (menuState->stereoMono == 1) {
        if (menuState->stereoMonoScale[0] < g_menuCursorScaleMax) {
            menuState->stereoMonoScale[0] += step;
            if (menuState->stereoMonoScale[0] > g_menuCursorScaleMax) {
                menuState->stereoMonoScale[0] = g_menuCursorScaleMax;
            }
        }
    } else if (menuState->stereoMonoScale[0] > g_menuCursorScaleMin) {
        menuState->stereoMonoScale[0] -= step;
        if (menuState->stereoMonoScale[0] < g_menuCursorScaleMin) {
            menuState->stereoMonoScale[0] = g_menuCursorScaleMin;
        }
    }
    if (menuState->stereoMono == 0) {
        if (menuState->stereoMonoScale[1] < g_menuCursorScaleMax) {
            menuState->stereoMonoScale[1] += step;
            if (menuState->stereoMonoScale[1] > g_menuCursorScaleMax) {
                menuState->stereoMonoScale[1] = g_menuCursorScaleMax;
            }
        }
    } else if (menuState->stereoMonoScale[1] > g_menuCursorScaleMin) {
        menuState->stereoMonoScale[1] -= step;
        if (menuState->stereoMonoScale[1] < g_menuCursorScaleMin) {
            menuState->stereoMonoScale[1] = g_menuCursorScaleMin;
        }
    }

    /* row 3's own 2-button highlight animation. */
    if (menuState->toggle28 == 1) {
        if (menuState->toggle28Scale[0] < g_menuCursorScaleMax) {
            menuState->toggle28Scale[0] += step;
            if (menuState->toggle28Scale[0] > g_menuCursorScaleMax) {
                menuState->toggle28Scale[0] = g_menuCursorScaleMax;
            }
        }
    } else if (menuState->toggle28Scale[0] > g_menuCursorScaleMin) {
        menuState->toggle28Scale[0] -= step;
        if (menuState->toggle28Scale[0] < g_menuCursorScaleMin) {
            menuState->toggle28Scale[0] = g_menuCursorScaleMin;
        }
    }
    if (menuState->toggle28 == 0) {
        if (menuState->toggle28Scale[1] < g_menuCursorScaleMax) {
            menuState->toggle28Scale[1] += step;
            if (menuState->toggle28Scale[1] > g_menuCursorScaleMax) {
                menuState->toggle28Scale[1] = g_menuCursorScaleMax;
            }
        }
    } else if (menuState->toggle28Scale[1] > g_menuCursorScaleMin) {
        menuState->toggle28Scale[1] -= step;
        if (menuState->toggle28Scale[1] < g_menuCursorScaleMin) {
            menuState->toggle28Scale[1] = g_menuCursorScaleMin;
        }
    }

    /* Controller Type row's own 3-button highlight animation. */
    for (i = 0; i < 3; i++) {
        if (menuState->controllerType == i) {
            if (menuState->controllerTypeScale[i] < g_menuCursorScaleMax) {
                menuState->controllerTypeScale[i] += step;
                if (menuState->controllerTypeScale[i] > g_menuCursorScaleMax) {
                    menuState->controllerTypeScale[i] = g_menuCursorScaleMax;
                }
            }
        } else if (menuState->controllerTypeScale[i] > g_menuCursorScaleMin) {
            menuState->controllerTypeScale[i] -= step;
            if (menuState->controllerTypeScale[i] < g_menuCursorScaleMin) {
                menuState->controllerTypeScale[i] = g_menuCursorScaleMin;
            }
        }
    }

    if (menuState->blinkTimer != 0) {
        menuState->blinkTimer -= 1;
        if (menuState->blinkTimer == 0) {
            menuState->blinkPhase += 1;
            if (menuState->blinkPhase > 2) {
                menuState->blinkPhase = 0;
            } else {
                menuState->blinkTimer = 0xF;
            }
        }
    }

    return -1;
}

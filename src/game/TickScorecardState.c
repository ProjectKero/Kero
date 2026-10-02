#include <dolphin/types.h>
#include <stdlib.h>
#include "game/FadeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/LevelTransitionParams.h"
#include "game/PlayUISound.h"
#include "game/SaveSlotState.h"
#include "game/ScorecardContext.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SortLevelTransitionPlayers.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/TickScorecardState.h"
#include "game/WorldHubCourse.h"

extern const f32 lbl_8029E1A0;
extern const f32 lbl_8029E1B8;
extern const f32 lbl_8029E1D8;
extern const f32 lbl_8029E1DC;
extern const f32 lbl_8029E1E0;
extern const f32 lbl_8029E1E4;
extern const f32 lbl_8029E1E8;
extern const f32 lbl_8029E1EC;
extern const f32 lbl_8029E1F0;
extern const f32 lbl_8029E1F4;
extern const f32 lbl_8029E1F8;
extern const f32 lbl_8029E1FC;
extern const f32 lbl_8029E200;
extern const f32 lbl_8029E204;
extern const f32 lbl_8029E208;
extern const f32 lbl_8029E20C;
extern const f32 lbl_8029E210;
extern const f32 lbl_8029E214;
extern const f32 lbl_8029E218;
extern const f32 lbl_8029E21C;
extern const f32 lbl_8029E220;
extern const f32 lbl_8029E224;
extern const f32 lbl_8029E228;
extern const f32 lbl_8029E22C;
extern const f32 lbl_8029E230;

/**
 * @note Address: 0x80075838
 * @note Size: 0x738
 * @note Match: 99.63% (fuzzy)
 *
 * Runs `elapsedFrames` ticks of the scorecard screen (game state 9). Each tick
 * reads the four pads (any button pressed counts, and the screen moves on by
 * itself once `timer` has run out), then steps the intro by `state`. 1 sets
 * the first three sprites' targets by the view (the Match Play card, a head to
 * head, or the ranking by player count) and 2 sets how they ease. 3 pops each
 * player's row in with a sound, 4 and 5 the totals' sprites, and 6 waits for
 * the button: the save slot's hole count goes up and, from the exit reason
 * and the scores, the screen leaves for the next hole of the course, for the
 * end of the round (pending stage 0x20 + the course's world) or for the front
 * end. Every sprite's tweens and the screen fades are then ticked by 1/30 s.
 * `rects` is passed by the caller but never read.
 *
 * NonMatching: register numbering only.
 */
void TickScorecardState(ScorecardContext *ctx, s32 elapsedFrames, TexturedRect *rects) {
    s32 frame;

    for (frame = 0; frame < elapsedFrames; frame++) {
        u32 pressed = 0;
        s32 i;

        if (frame > 0) {
            ctx->pads[0] = UpdatePadSystem(0);
        } else {
            ctx->pads[0] = g_padStatus;
        }
        ctx->pads[1] = UpdatePadSystem(1);
        ctx->pads[2] = UpdatePadSystem(2);
        ctx->pads[3] = UpdatePadSystem(3);
        if (ctx->pads[0] != NULL) {
            pressed = ctx->pads[0]->trg;
        }
        if (ctx->pads[1] != NULL) {
            pressed |= ctx->pads[1]->trg;
        }
        if (ctx->pads[2] != NULL) {
            pressed |= ctx->pads[2]->trg;
        }
        if (ctx->pads[3] != NULL) {
            pressed |= ctx->pads[3]->trg;
        }
        if (ctx->timer > lbl_8029E1D8) {
            ctx->timer = ctx->timer - lbl_8029E1DC;
        } else {
            pressed |= 0x100;
        }
        ctx->scroll++;
        switch (ctx->state) {
        case 0:
            break;
        case 1:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                if (ctx->viewMode != 0) {
                    s32 headY;

                    ctx->sprites[6].y.target = lbl_8029E1E0;
                    ctx->sprites[5].y.target = lbl_8029E1E0;
                    headY = 0x52;
                    if (ctx->viewMode == 2) {
                        headY = 0x54;
                    }
                    ctx->sprites[4].y.target = (f32) headY;
                } else {
                    switch (ctx->playerCount) {
                    case 4:
                        ctx->sprites[6].y.target = lbl_8029E1E4;
                        ctx->sprites[5].y.target = lbl_8029E1E4;
                        ctx->sprites[4].y.target = lbl_8029E1E8;
                        break;
                    case 3:
                        ctx->sprites[6].y.target = lbl_8029E1EC;
                        ctx->sprites[5].y.target = lbl_8029E1EC;
                        ctx->sprites[4].y.target = lbl_8029E1F0;
                        break;
                    default:
                        ctx->sprites[6].y.target = lbl_8029E1B8;
                        ctx->sprites[5].y.target = lbl_8029E1B8;
                        ctx->sprites[4].y.target = lbl_8029E1F4;
                        break;
                    }
                }
                ctx->sprites[4].size.target = lbl_8029E1F8;
                ctx->sprites[4].y.rate = lbl_8029E1FC;
                ctx->sprites[4].size.rate = lbl_8029E200;
                if (ctx->viewMode == 2) {
                    ctx->sprites[5].x.target = lbl_8029E1A0;
                    ctx->sprites[6].x.target = lbl_8029E204;
                } else {
                    ctx->sprites[5].x.target = lbl_8029E208;
                    ctx->sprites[6].x.target = lbl_8029E20C;
                }
                ctx->state = 2;
                ctx->delay = 3;
            }
            break;
        case 2:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                ctx->sprites[4].size.target = lbl_8029E210;
                ctx->sprites[4].y.rate = lbl_8029E200;
                ctx->sprites[4].size.rate = lbl_8029E214;
                ctx->sprites[5].y.rate = lbl_8029E218;
                ctx->sprites[5].x.rate = lbl_8029E218;
                ctx->sprites[5].size.rate = lbl_8029E214;
                ctx->sprites[6].y.rate = lbl_8029E21C;
                ctx->sprites[6].x.rate = lbl_8029E21C;
                ctx->sprites[6].size.rate = lbl_8029E21C;
                ctx->sprites[6].size.target = lbl_8029E210;
                ctx->sprites[5].size.target = lbl_8029E210;
                if (ctx->viewMode != 0) {
                    ctx->state = 4;
                    ctx->delay = 0xF;
                } else {
                    ctx->state = 3;
                    ctx->delay = 0xC;
                    ctx->rowsShown = 0;
                }
            }
            break;
        case 3:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                ScorecardSprite *row = &ctx->sprites[ctx->rowsShown];

                row->x.current = lbl_8029E220;
                row->x.target = lbl_8029E224;
                row->x.rate = lbl_8029E218;
                row->size.current = lbl_8029E1D8;
                row->size.target = lbl_8029E210;
                row->size.rate = lbl_8029E214;
                switch (ctx->playerCount) {
                case 4:
                    row->y.current = row->y.target = (f32) (ctx->rowsShown * 0x54 + 0x85);
                    break;
                case 3:
                    row->y.current = row->y.target = (f32) (ctx->rowsShown * 0x58 + 0xAD);
                    break;
                default:
                    row->y.current = row->y.target = (f32) (ctx->rowsShown * 0x58 + 0xD4);
                    break;
                }
                PlayUISound(0x183);
                ctx->rowsShown++;
                if (ctx->rowsShown >= ctx->playerCount) {
                    ctx->state = 6;
                } else {
                    ctx->delay = 4;
                }
            }
            break;
        case 4:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                f32 rowY;

                ctx->sprites[7].x.current = lbl_8029E220;
                ctx->sprites[7].x.target = lbl_8029E228;
                ctx->sprites[7].x.rate = lbl_8029E218;
                ctx->sprites[7].size.current = lbl_8029E1D8;
                ctx->sprites[7].size.target = lbl_8029E210;
                ctx->sprites[7].size.rate = lbl_8029E214;
                if (ctx->viewMode == 2) {
                    rowY = lbl_8029E22C;
                } else {
                    rowY = lbl_8029E230;
                }
                ctx->sprites[7].y.current = ctx->sprites[7].y.target = rowY;
                ctx->state = 5;
                ctx->delay = 0xA;
            }
            break;
        case 5:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                ctx->sprites[8].size.current = lbl_8029E1D8;
                ctx->sprites[8].size.target = lbl_8029E210;
                ctx->sprites[8].size.rate = lbl_8029E200;
                ctx->state = 6;
            }
            break;
        case 6:
            if (pressed & 0x100) {
                s32 outcome = 0;
                u8 hole;

                ctx->state = 0;
                hole = g_currentSaveSlot->courseHole + 1;
                g_currentSaveSlot->courseHole = hole;
                if (hole >= 4) {
                    if (g_levelTransitionParams.exitReason == 4) {
                        if ((u32) g_levelTransitionParams.players[0].score != (u32) g_levelTransitionParams.players[1].score) {
                            outcome = 1;
                        } else {
                            g_levelTransitionParams.exitReason = 5;
                            g_currentSaveSlot->courseHole = 0;
                        }
                    } else {
                        outcome = 1;
                    }
                } else {
                    u32 reason = g_levelTransitionParams.exitReason;

                    if (reason == 6) {
                        outcome = 2;
                    } else if (reason == 7) {
                        outcome = 3;
                    } else if (reason == 5) {
                        if ((u32) g_levelTransitionParams.players[0].score != (u32) g_levelTransitionParams.players[1].score) {
                            outcome = 1;
                        }
                    } else if (reason == 4) {
                        s32 lead = g_levelTransitionParams.players[0].score - g_levelTransitionParams.players[1].score;

                        if (abs(lead) > 4 - g_currentSaveSlot->courseHole) {
                            outcome = 1;
                        }
                    }
                }
                switch (outcome) {
                case 0:
                    SortLevelTransitionPlayers();
                    g_levelTransitionParams.courseIndex = g_activeCourse->holes[g_currentSaveSlot->courseHole].stage;
                    g_pendingStageIndex = g_levelTransitionParams.courseIndex;
                    break;
                case 1:
                    g_pendingStageIndex = g_activeCourse->world + 0x20;
                    if (g_levelTransitionParams.exitReason == 1) {
                        g_levelTransitionParams.field3 = g_activeCourse->number;
                    } else {
                        g_levelTransitionParams.field3 = 0;
                    }
                    break;
                case 2:
                    g_pendingStageIndex = 0;
                    break;
                case 3:
                    g_pendingStageIndex = 0x20;
                    g_levelTransitionParams.field3 = 0;
                    break;
                default:
                    g_pendingStageIndex = 0;
                    break;
                }
                g_nextGameStateIndex = 1;
                g_gameStateFlags |= 0x1000;
            }
            break;
        }
        for (i = 0; i < 9; i++) {
            TickApproachIntegratorWidget(&ctx->sprites[i].x);
            TickApproachIntegratorWidget(&ctx->sprites[i].y);
            TickApproachIntegratorWidget(&ctx->sprites[i].size);
        }
        if (g_screenFadeOverlay.kind != 0) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E1DC);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, lbl_8029E1DC);
        }
    }
}

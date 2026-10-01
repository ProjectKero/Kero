#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/FadeState.h"
#include "game/LanguagePreviewStrings.h"
#include "game/LevelTransitionParams.h"
#include "game/PadTriggerPopup.h"
#include "game/PlayUISound.h"
#include "game/ResultsPhases.h"
#include "game/ResultsScreenContext.h"
#include "game/SharedConstants.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/TextLinePair.h"
#include "game/GetLanguage.h"
#include "game/PoolNodeList.h"
#include "game/DrawResultsPromptPopup.h"
#include "game/fn_8006FA00.h"

/* Writes the decimal digits of `value`, least significant first, then a 0xFF terminator. */
static inline void WriteScoreDigits(u8 *digits, s32 value) {
    do {
        *digits++ = value % 10;
        value = value / 10;
    } while (value > 0);
    *digits = 0xFF;
}

/* Stops the looping tally sound. */
static inline void StopResultsSfxEmitter(ResultsScreenContext *ctx) {
    ReleasePoolNode(*(void **) ((u8 *) ctx->sfxEmitter + 0xC), ctx->sfxEmitter);
    ctx->sfxEmitter = NULL;
}

/**
 * @note Address: 0x80070068
 * @note Size: 0x2D8
 * @note Match: 94.05% (fuzzy)
 *
 * Results phase 6: the screen's prompt. Step 0 hides every character's
 * extras (character 0 gets the draw-flag bits, the others a reset basis) and
 * moves on; steps 2 and 3 open a two-item popup (one text pair per step
 * parity, in the current language) and clear the winner; steps 4 and 5 time
 * the prompt, swallow the pad while the help popup is up (held bit 0x400),
 * and store the answered item in `winner` before moving to step 6. Once past
 * step 2 with a winner chosen, it flags the screen as finished (flags bit 8).
 */
s32 UpdateResultsPopupPhase(void *ctx_, PadSlot *pad, f32 dt) {
    ResultsScreenContext *ctx = (ResultsScreenContext *) ctx_;
    s32 i; /* the loop index below, and where the popup answer lands */
    s32 step = ctx->phaseEntered;

    if (step < 4) {
        switch (step) {
        case 1:
            break;
        case 0: {
            ctx->popupActive = 0;
            for (i = 0; i < ctx->characterCount; i++) {
                u8 *part = (u8 *) ctx->characterParts[i][0];

                switch (i) {
                case 0:
                    *(u32 *) (part + 0x10) |= 0x20000000 | 0x40;
                    break;
                default:
                case 5:
                    *(f32 *) (part + 0x44) = lbl_8029DFD0;
                    *(f32 *) (part + 0x48) = kFloatZero;
                    *(f32 *) (part + 0x4C) = kFloatZero;
                    *(f32 *) (part + 0x50) = kFloatZero;
                    *(f32 *) (part + 0x54) = lbl_8029DFD0;
                    *(f32 *) (part + 0x58) = kFloatZero;
                    *(f32 *) (part + 0x5C) = kFloatZero;
                    *(f32 *) (part + 0x60) = kFloatZero;
                    *(f32 *) (part + 0x64) = lbl_8029DFD0;
                    break;
                }
            }
            ctx->phaseEntered = ctx->phaseEntered + 1;
            break;
        }
        default:
            ctx->popup = AllocPadTriggerPopupRecord();
            if (ctx->popup != NULL) {
                if (!(ctx->phaseEntered & 1)) {
                    AddPadTriggerPopupItem(ctx->popup, 0, ((TextLinePair *) lbl_8016A354[GetLanguage()])->line0, 8);
                    AddPadTriggerPopupItem(ctx->popup, 1, ((TextLinePair *) lbl_8016A354[GetLanguage()])->line1, 0);
                } else {
                    AddPadTriggerPopupItem(ctx->popup, 0, ((TextLinePair *) lbl_8016A36C[GetLanguage()])->line0, 8);
                    AddPadTriggerPopupItem(ctx->popup, 1, ((TextLinePair *) lbl_8016A36C[GetLanguage()])->line1, 0);
                }
                ctx->popup->flags &= ~5;
                ctx->popup->flags |= 0x4000;
                InitPadTriggerPopupRecord(ctx->popup, DrawResultsPromptPopup, 0x10, 0);
                ctx->popup->openness = lbl_8029DFD0;
            }
            ctx->timer = kFloatZero;
            ctx->phaseEntered = ctx->phaseEntered + 2;
            ctx->winner = -2;
            break;
        }
    } else if (step != 6 && step < 6) {
        if (pad->held & 0x400) {
            ctx->popupActive = 1;
        } else {
            ctx->popupActive = 0;
            ctx->timer = ctx->timer + dt;
            if (ctx->timer >= lbl_8029DFF8) {
                ctx->timer = ctx->timer - lbl_8029DFF8;
            }
            if (GetPadTriggerPopupResult(ctx->popup, &i) != 0) {
                ctx->winner = (s16) i;
                ctx->phaseEntered = 6;
                ReleasePadTriggerPopupRecord(ctx->popup);
                ctx->popup = NULL;
            }
        }
    }
    if (ctx->phaseEntered > 2 && ctx->unk13D4Hi >= 0) {
        ctx->flags |= 8;
    }
    return -1;
}

/**
 * @note Address: 0x80070340
 * @note Size: 0x400
 * @note Match: 98.36% (fuzzy)
 *
 * Results phase 5: the score tally. Step 0 hands every other player's time to
 * the winner (capped at 999999), turns each player's time into the digits to
 * roll to (keeping the old ones to roll from), credits the winner's score
 * record and the money counter, starts the tally sound and moves on. Every
 * frame the digits roll from their old to their new value over lbl_8029E000
 * seconds, a blank target (0xFF) rolling to 0xA first, and the sound stops
 * when they settle.
 */
s32 UpdateResultsTallyPhase(void *ctx_, PadSlot *pad, f32 dt) {
    ResultsScreenContext *ctx = (ResultsScreenContext *) ctx_;
    s32 p;
    f32 progress;

    if (ctx->phaseEntered == 0) {
        s32 winner;

        ctx->timer = kFloatZero;
        winner = fn_8006FA00();
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            if (p != winner) {
                g_levelTransitionParams.time[winner] += g_levelTransitionParams.time[p];
                g_levelTransitionParams.time[p] = 0;
            }
        }
        if ((u32) g_levelTransitionParams.time[winner] > 999999U) {
            g_levelTransitionParams.time[winner] = 999999;
        }
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            if (g_levelTransitionParams.players[p].id == (s8) g_levelTransitionParams.rank[winner]) {
                g_levelTransitionParams.players[p].score = g_levelTransitionParams.time[winner];
                ctx->moneyCounter = g_levelTransitionParams.players[p].score;
            } else {
                g_levelTransitionParams.players[p].score = 0;
            }
            memcpy(ctx->prevBonusDigits[p], ctx->bonusDigits[p], 6);
            memset(ctx->bonusDigits[p], 0xFF, 6);
            WriteScoreDigits(ctx->bonusDigits[p], g_levelTransitionParams.time[p]);
        }
        ctx->moneyClamped = ctx->moneyCounter;
        ctx->moneyStart = ctx->moneyCounter;
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            s32 d;

            for (d = 0; d < 6; d++) {
                ctx->tally[p][d].roll = kFloatZero;
                ctx->tally[p][d].to = ctx->bonusDigits[p][d];
                ctx->tally[p][d].from = ctx->prevBonusDigits[p][d];
            }
        }
        PlayUISound(0x189);
        ctx->sfxEmitter = SpawnSfxEmitterActor(0x18F, ctx->characterParts[0][0], lbl_8029DFFC);
        ctx->phaseEntered = ctx->phaseEntered + 1;
    }

    ctx->timer = ctx->timer + dt;
    if (ctx->timer >= lbl_8029E000) {
        ctx->timer = lbl_8029E000;
    }
    progress = ctx->timer / lbl_8029E000;
    for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
        s32 d;

        for (d = 0; d < 6; d++) {
            ScoreDigit *digit = &ctx->tally[p][d];

            if (digit->from != digit->to) {
                s32 target = (s8) digit->to;
                s32 steps;
                f32 rolled;
                s32 whole;

                if ((s8) digit->to < 0) {
                    target = 0xA;
                }
                steps = target - (s8) digit->from;
                if (steps < 0) {
                    steps += 10;
                }
                rolled = progress * (f32) steps;
                whole = (s32) rolled;
                digit->roll = rolled - (f32) whole;
                {
                    s32 cur = whole + (s8) digit->from;

                    if (target < 0xA) {
                        if (cur > 9) {
                            cur -= 10;
                        }
                        digit->cur = cur;
                        cur = cur + 1;
                        if (cur > 9) {
                            cur -= 10;
                        }
                        digit->next = cur;
                    } else {
                        if (cur > 9) {
                            cur = -1;
                        }
                        digit->cur = cur;
                        cur = cur + 1;
                        if (cur > 9) {
                            cur = -1;
                        }
                        digit->next = cur;
                    }
                }
            }
        }
    }
    if (ctx->sfxEmitter != NULL && ctx->timer >= lbl_8029E000) {
        PlayUISound(0x18B);
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070740
 * @note Size: 0x238
 * @note Match: 96.15% (fuzzy)
 *
 * Results phase 4: rolls each player's score-bonus digits from their old to
 * their new values (the same roll as the tally, with a plain 0-9 wrap), over
 * lbl_8029E000 seconds. Step 0 loads the targets and starts the tally sound;
 * the sound stops when the roll finishes.
 */
s32 UpdateResultsDigitRollPhase(void *ctx_, PadSlot *pad, f32 dt) {
    ResultsScreenContext *ctx = (ResultsScreenContext *) ctx_;
    s32 p;
    f32 progress;

    if (ctx->phaseEntered == 0) {
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            s32 d;

            for (d = 0; d < 6; d++) {
                ctx->tally[p][d].roll = kFloatZero;
                ctx->tally[p][d].to = ctx->bonusDigits[p][d];
            }
        }
        ctx->sfxEmitter = SpawnSfxEmitterActor(0x18F, ctx->characterParts[0][0], lbl_8029DFFC);
        ctx->timer = kFloatZero;
        ctx->phaseEntered = ctx->phaseEntered + 1;
    }

    ctx->timer = ctx->timer + dt;
    if (ctx->timer >= lbl_8029E000) {
        ctx->timer = lbl_8029E000;
    }
    progress = ctx->timer / lbl_8029E000;
    for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
        s32 d;

        for (d = 0; d < 6; d++) {
            ScoreDigit *digit = &ctx->tally[p][d];

            if (digit->from != digit->to) {
                s32 steps = (s8) digit->to - (s8) digit->from;
                f32 rolled;
                s32 whole;
                s32 cur;
                s32 next;

                if (steps < 0) {
                    steps += 10;
                }
                rolled = progress * (f32) steps;
                whole = (s32) rolled;
                digit->roll = rolled - (f32) whole;
                if (whole == 0) {
                    cur = digit->from;
                } else {
                    cur = whole + (s8) digit->from;
                    if (cur > 9) {
                        cur -= 10;
                    }
                }
                digit->cur = cur;
                next = cur + 1;
                if (next > 9) {
                    next -= 10;
                }
                digit->next = next;
            }
        }
    }
    if (ctx->sfxEmitter != NULL && ctx->timer >= lbl_8029E000) {
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070978
 * @note Size: 0x3F0
 * @note Match: 87.14% (fuzzy)
 *
 * Results phase 3: reveals each player's time one digit column at a time,
 * every half second (kFloatHalf), each column rolling up from blank to its
 * digit. Step 0 clears the digit state, writes every player's time as digits,
 * starts the tally sound and leaves the screen flagged as busy (flags bit 2,
 * not bit 1); bit 1 is set again once the last column is shown, when the
 * sound stops.
 */
s32 UpdateResultsDigitRevealPhase(void *ctx_, PadSlot *pad, f32 dt) {
    ResultsScreenContext *ctx = (ResultsScreenContext *) ctx_;
    s32 p;

    if (ctx->phaseEntered == 0) {
        ctx->flags = (ctx->flags & ~1) | 2;
        ctx->timer = kFloatZero;
        ctx->rollColumn = 0;
        memset(ctx->prevBonusDigits, 0xFF, sizeof(ctx->prevBonusDigits));
        memset(ctx->bonusDigits, 0xFF, sizeof(ctx->bonusDigits));
        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            s32 d;

            WriteScoreDigits(ctx->bonusDigits[p], g_levelTransitionParams.time[p]);
            ctx->prevBonusDigits[p][0] = ctx->bonusDigits[p][0];
            for (d = 0; d < 6; d++) {
                ctx->tally[p][d].roll = kFloatZero;
                ctx->tally[p][d].cur = 0xFF;
                ctx->tally[p][d].next = 0xFF;
                ctx->tally[p][d].from = ctx->bonusDigits[p][d];
                ctx->tally[p][d].to = ctx->bonusDigits[p][d];
            }
        }
        ctx->sfxEmitter = SpawnSfxEmitterActor(0x18F, ctx->characterParts[0][0], lbl_8029DFFC);
        ctx->phaseEntered = ctx->phaseEntered + 1;
    }

    ctx->timer = ctx->timer + dt;
    if (ctx->timer >= kFloatHalf) {
        ctx->timer = ctx->timer - kFloatHalf;
        if (ctx->rollColumn < 6) {
            s32 blank;

            for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
                ScoreDigit *digit = &ctx->tally[p][ctx->rollColumn];

                digit->roll = kFloatZero;
                digit->cur = digit->from;
            }
            ctx->rollColumn = ctx->rollColumn + 1;
            for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
                ctx->prevBonusDigits[p][ctx->rollColumn] = ctx->bonusDigits[p][ctx->rollColumn];
            }
            blank = 0;
            for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
                if (ctx->bonusDigits[p][ctx->rollColumn] == 0xFF) {
                    blank++;
                } else {
                    break;
                }
            }
            if (blank >= g_levelTransitionParams.playerCount) {
                ctx->flags |= 1;
            }
        } else {
            ctx->flags |= 1;
        }
    }
    if (ctx->rollColumn < 6) {
        f32 sweep = lbl_8029E004 * (ctx->timer / kFloatHalf);

        for (p = 0; p < g_levelTransitionParams.playerCount; p++) {
            ScoreDigit *digit = &ctx->tally[p][ctx->rollColumn];

            if (digit->from != 0xFF) {
                s32 whole = (s32) sweep;

                digit->roll = sweep - (f32) whole;
                digit->cur = digit->from + whole;
                if (digit->cur > 9) {
                    digit->cur -= 10;
                }
                digit->next = digit->cur + 1;
                if (digit->next > 9) {
                    digit->next -= 10;
                }
            }
        }
    }
    if (ctx->sfxEmitter != NULL && (ctx->flags & 1)) {
        StopResultsSfxEmitter(ctx);
    }
    return -1;
}

/**
 * @note Address: 0x80070D68
 * @note Size: 0xD4
 * @note Match: 100.00% (fuzzy)
 *
 * Results phase 2: fades the screen out and leaves the results state: back to
 * the front end after exit reasons 2, 4 and 5, to the world hub otherwise.
 */
s32 UpdateResultsFadeOutPhase(void *ctx_, PadSlot *pad, f32 dt) {
    ResultsScreenContext *ctx = (ResultsScreenContext *) ctx_;

    if (ctx->phaseEntered == 0) {
        ctx->phaseEntered = 1;
        InitFadeState(&g_fadeState, 2, lbl_8029E000, kFloatZero, kFloatZero, lbl_8029E008);
        SetFadeStateEasing(&g_fadeState, 1);
    }
    if (g_fadeState.elapsed >= g_fadeState.duration) {
        switch (g_levelTransitionParams.exitReason) {
        case 2:
        case 4:
        case 5:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_FRONT_END;
            break;
        default:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            break;
        }
    }
    return -1;
}

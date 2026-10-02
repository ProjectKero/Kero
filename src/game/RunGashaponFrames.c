#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GashaponState.h"
#include "game/BuildRotationMatrices.h"
#include "game/MTRandom.h"
#include "game/Mtx33ToMtx44Alt.h"
#include "game/Mtx44ToMtx33.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/PlayUISound.h"
#include "game/RenderSlotAnim.h"
#include "game/SaveSlotState.h"
#include "game/Scene.h"
#include "game/ScreenFadeOverlay.h"
#include "game/TickChampionSceneFrame.h"
#include "game/UnlockBottleCap.h"
#include "game/fn_8006E3DC.h"
#include "game/fn_80073070.h"
#include "game/RunGashaponFrames.h"

extern const f32 lbl_8029E030;
extern const f32 lbl_8029E034;
extern const f32 lbl_8029E038;
extern const f32 lbl_8029E03C;
extern const f32 lbl_8029E040;
extern const f32 lbl_8029E044;
extern const f32 lbl_8029E048;
extern const f32 lbl_8029E04C;
extern const f32 lbl_8029E050;
extern const f32 lbl_8029E054;
extern const f32 lbl_8029E058;
extern const f32 lbl_8029E05C;
extern const f32 lbl_8029E060;
extern const f32 lbl_8029E064;
extern const f32 lbl_8029E068;
extern const f32 lbl_8029E06C;
extern const f32 lbl_8029E070;
extern const f32 lbl_8029E074;
extern const f32 lbl_8029E078;
extern const f32 lbl_8029E07C;
extern const f32 lbl_8029E080;
extern const f32 lbl_8029E084;
extern const f32 lbl_8029E088;
extern const f32 lbl_8029E08C;

/* True once the machine animation has finished (the top bit of the first word
 * of the machine extra data). */
#define GASHAPON_ANIM_DONE(state) (*(u32 *) (state)->machine->extraData & 0x80000000)

/**
 * @note Address: 0x80071E98
 * @note Size: 0x7F8
 * @note Match: 97.33% (fuzzy)
 *
 * The Gashapon screen update, run `frames` times. Each step refreshes the four
 * pads and runs the machine for the current phase: wait for A (B leaves, and
 * with less than 2000 money it is refused), tilt the machine with the stick,
 * take the money, turn the crank, drop a random capsule from the machine and
 * bounce it out and up to the prize popup, which then eases to its corner
 * until A is pressed. Every step also scrolls the background and advances the
 * machine animation, the scene and the screen fade by 1/30 s.
 *
 * NonMatching: callee-saved register numbering (retail keeps the actor table
 * base and the save data in different registers), and the phase switch table
 * is still part of sweep_data_8016C628.c.
 */
void RunGashaponFrames(void *state_, s32 frames) {
    GashaponState *state = (GashaponState *) state_;
    SaveSlotData *save = g_currentSaveSlot;
    f32 one = lbl_8029E088;
    f32 scrollStep = lbl_8029E08C;
    s32 step;

    for (step = 0; step < frames; step++) {
        if (step > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        switch (state->phase) {
        case GASHAPON_PHASE_IDLE: {
            PadSlot *pad = state->pads[0];

            if (pad->trg & 0x200) {
                PlayUISound(0x17B);
                g_nextGameStateIndex = 3;
                g_gameStateFlags |= 0x1000;
                state->phase = GASHAPON_PHASE_LEAVE;
            } else if ((u32) g_currentSaveSlot->money < 0x7D0U) {
                state->phase = GASHAPON_PHASE_NO_MONEY;
            } else if (pad->trg & 0x100) {
                PlayUISound(0x42);
                state->phase = GASHAPON_PHASE_PAY;
            } else if (pad->prevSubstickX < -0x1E || pad->prevSubstickX > 0x1E || pad->prevSubstickY < -0x1E || pad->prevSubstickY > 0x1E) {
                state->phase = GASHAPON_PHASE_TILT;
            }
            break;
        }
        case GASHAPON_PHASE_TILT: {
            PadSlot *pad = state->pads[0];

            if (pad->prevSubstickX >= -0x1E && pad->prevSubstickX <= 0x1E && pad->prevSubstickY >= -0x1E && pad->prevSubstickY <= 0x1E) {
                if (GASHAPON_ANIM_DONE(state)) {
                    state->phase = GASHAPON_PHASE_IDLE;
                }
            } else if (GASHAPON_ANIM_DONE(state)) {
                SwitchAnimChannel(state->machine, 1);
                PlayUISound(0x44);
            }
            break;
        }
        case GASHAPON_PHASE_NO_MONEY:
            if (state->pads[0]->trg & 0x300) {
                PlayUISound(0x17B);
                g_nextGameStateIndex = 3;
                g_gameStateFlags |= 0x1000;
                state->phase = GASHAPON_PHASE_LEAVE;
            }
            break;
        case GASHAPON_PHASE_PAY:
            if (GASHAPON_ANIM_DONE(state)) {
                g_currentSaveSlot->money = g_currentSaveSlot->money - 0x7D0;
                state->timer = lbl_8029E030;
                state->phase = GASHAPON_PHASE_TURN;
                PlayUISound(0x43);
            }
            break;
        case GASHAPON_PHASE_TURN:
            if (state->timer > lbl_8029E034) {
                state->timer = state->timer - lbl_8029E038;
            } else if (GASHAPON_ANIM_DONE(state)) {
                SwitchAnimChannel(state->machine, 2);
                state->timer = lbl_8029E030;
                state->phase = GASHAPON_PHASE_DROP;
            }
            break;
        case GASHAPON_PHASE_DROP:
            if (state->timer > lbl_8029E034) {
                state->timer = state->timer - lbl_8029E038;
            } else {
                Actor *capsule = g_actorTable[19];
                AlignedMtx44 identity;
                ShapeRecord *capsuleShape;
                u32 pick;

                capsule->flags &= 0xDFFFFFBF;
                capsuleShape = g_scene->shapeTable->entries[capsule->param2].shape;
                pick = MTRandom();
                capsuleShape->firstPrimitive.textureId = g_scene->shapeTable->entries[g_actorTable[20 + pick % 6]->param2].shape->firstPrimitive.textureId;
                state->capsuleShown = 1;
                state->popupX = lbl_8029E03C;
                state->popupY = lbl_8029E040;
                state->unk20 = lbl_8029E044;
                state->popupScale = lbl_8029E044;
                state->capsuleSpeed = lbl_8029E034;
                Mtx44Identity(identity.m);
                Mtx44ToMtx33(identity.m, &capsule->rot[0]);
                capsule->pos.x = state->machine->pos.x;
                capsule->pos.y = lbl_8029E048 + state->machine->pos.y;
                capsule->pos.z = state->machine->pos.z - lbl_8029E04C;
                capsule->scale.z = lbl_8029E050;
                capsule->scale.y = lbl_8029E050;
                capsule->scale.x = lbl_8029E050;
                state->prize = fn_80073070(save, state->machine);
                state->phase = GASHAPON_PHASE_FALL;
            }
            break;
        case GASHAPON_PHASE_FALL: {
            f32 floor;

            state->capsuleSpeed = state->capsuleSpeed - lbl_8029E054;
            g_actorTable[19]->pos.y = g_actorTable[19]->pos.y + state->capsuleSpeed;
            floor = lbl_8029E058 + state->machine->pos.y;
            if (g_actorTable[19]->pos.y <= floor) {
                g_actorTable[19]->pos.y = floor;
                state->capsuleSpeed = lbl_8029E050 * -state->capsuleSpeed;
                state->phase = GASHAPON_PHASE_BOUNCE;
            }
            break;
        }
        case GASHAPON_PHASE_BOUNCE: {
            Actor *capsule = g_actorTable[19];
            AlignedMtx44 rot33;
            AlignedMtx44 turn;
            AlignedMtx44 both;

            Mtx33ToMtx44Alt(rot33.m, &capsule->rot[0]);
            RotYXZToMtx44(turn.m, lbl_8029E05C, lbl_8029E034, lbl_8029E034);
            ConcatMtx44(both.m, rot33.m, turn.m);
            Mtx44ToMtx33(both.m, &capsule->rot[0]);
            state->capsuleSpeed = state->capsuleSpeed - lbl_8029E054;
            capsule->pos.y = capsule->pos.y + state->capsuleSpeed;
            capsule->pos.z = capsule->pos.z - lbl_8029E060;
            if (capsule->pos.y <= state->machine->pos.y) {
                capsule->pos.y = state->machine->pos.y;
                state->timer = lbl_8029E064;
                state->phase = GASHAPON_PHASE_OPEN;
                g_actorTable[19]->flags |= 0x20000040;
            }
            break;
        }
        case GASHAPON_PHASE_OPEN: {
            Actor *capsule = g_actorTable[19];
            AlignedMtx44 rot33;
            AlignedMtx44 turn;
            AlignedMtx44 both;

            Mtx33ToMtx44Alt(rot33.m, &capsule->rot[0]);
            RotYXZToMtx44(turn.m, lbl_8029E05C, lbl_8029E034, lbl_8029E034);
            ConcatMtx44(both.m, rot33.m, turn.m);
            Mtx44ToMtx33(both.m, &capsule->rot[0]);
            state->popupY = state->popupY + lbl_8029E068;
            state->popupScale = state->popupScale + lbl_8029E06C;
            state->timer = state->timer - lbl_8029E038;
            if (state->timer <= lbl_8029E034) {
                AlignedMtx44 identity;

                Mtx44Identity(identity.m);
                Mtx44ToMtx33(identity.m, &capsule->rot[0]);
                state->popupX = lbl_8029E070;
                state->popupY = lbl_8029E074;
                state->unk20 = lbl_8029E078;
                state->capsuleShown = 0;
                state->popupGoalX = lbl_8029E07C;
                state->popupGoalY = lbl_8029E080;
                state->popupScale = lbl_8029E084;
                state->phase = GASHAPON_PHASE_PRIZE;
                PlayUISound(0x45);
                if (g_currentSaveSlot->prizeCount < 0x32U) {
                    g_currentSaveSlot->prizeCount = g_currentSaveSlot->prizeCount + 1;
                    if (g_currentSaveSlot->prizeCount >= 0x32U) {
                        UnlockBottleCap(0x30);
                    }
                }
            }
            break;
        }
        case GASHAPON_PHASE_PRIZE:
            if (state->prize < 0x11U && fn_8006E3DC(save, state->prize) >= 0x63) {
                PlayUISound(0x17C);
                state->phase = GASHAPON_PHASE_FULL;
            } else if (state->pads[0]->trg & 0x300) {
                PlayUISound(0x179);
                switch (state->prize) {
                case 18:
                    save->keyProgress[1] = 1;
                    break;
                case 19:
                    save->keyProgress[2] = 1;
                    break;
                default:
                    ((u8 *) save)[state->prize + 0x1E] = ((u8 *) save)[state->prize + 0x1E] + 1;
                    break;
                }
                state->phase = GASHAPON_PHASE_IDLE;
            } else {
                state->popupX = lbl_8029E084 * (state->popupGoalX - state->popupX) + state->popupX;
                state->popupY = lbl_8029E084 * (state->popupGoalY - state->popupY) + state->popupY;
                state->popupScale = lbl_8029E084 * (lbl_8029E088 - state->popupScale) + state->popupScale;
            }
            break;
        case GASHAPON_PHASE_FULL:
            if (state->pads[0]->trg & 0x300) {
                PlayUISound(0x181);
                state->phase = GASHAPON_PHASE_IDLE;
            } else {
                state->popupX = lbl_8029E084 * (state->popupGoalX - state->popupX) + state->popupX;
                state->popupY = lbl_8029E084 * (state->popupGoalY - state->popupY) + state->popupY;
                state->popupScale = lbl_8029E084 * (lbl_8029E088 - state->popupScale) + state->popupScale;
            }
            break;
        default:
            if (GASHAPON_ANIM_DONE(state)) {
                state->phase = GASHAPON_PHASE_IDLE;
            }
            break;
        }

        state->scroll = state->scroll + scrollStep;
        while (state->scroll > one) {
            state->scroll = state->scroll - one;
        }
        AdvanceAnimTimerAndEvaluate(state->machine, lbl_8029E038);
        TickChampionSceneFrame(g_scene, lbl_8029E038);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E038);
    }
}

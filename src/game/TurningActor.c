#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/RenderSlotFlags.h"
#include "game/RotateVectors.h"
#include "game/StartTurningActor.h"

/* This unit is part of one translation unit with the functions after it
 * (fn_8007CD00 and the gimmick spawners), which share its .sdata2 constants,
 * so it stays NonMatching until they are landed and fused too. */

/* A turning node's extra data. */
typedef struct TurningActorState {
    u8 pad00[0x20];
    u8 mode;          /* 0x20: 1 turning, 2 stopped */
    u8 pad21[3];
    f32 elapsed;      /* 0x24: seconds turning */
    Vec savedBasis[3]; /* 0x28: the orientation to turn from */
    Vec savedPos;     /* 0x4C */
} TurningActorState;

/* The turn lasts this many seconds, and ends a quarter turn round. */
extern const f32 lbl_8029E398;
extern const f32 lbl_8029E39C; /* 20.0f: extra float PlaySfxAtPositionB takes */
extern const f32 lbl_8029E3A0;
extern const f32 lbl_8029E378; /* 0.0f */

/* Puts `node` back to the orientation and position it saved and stops its turn. */
static inline void RestoreSavedTransform(CollisionNode *node) {
    if (node != NULL) {
        TurningActorState *state = (TurningActorState *) node->extraData;

        node->basisRow0 = state->savedBasis[0];
        node->basisRow1 = state->savedBasis[1];
        node->basisRow2 = state->savedBasis[2];
        node->pos = state->savedPos;
        state->elapsed = lbl_8029E378;
        state->mode = 0;
    }
}

/**
 * @note Address: 0x8007CA00
 * @note Size: 0xBC
 *
 * The per-frame update of a turning node: while its mode is 1 the elapsed
 * time grows by the frame time; at two seconds the mode becomes 2 and a sound
 * plays; before that the node's three basis vectors are the saved ones
 * rotated about the first saved vector by the eased fraction of a
 * quarter turn.
 */
void UpdateTurningActor(Scene *scene, CollisionNode *node) {
    TurningActorState *state = (TurningActorState *) node->extraData;

    switch (state->mode) {
    case 0:
        break;
    case 1:
        state->elapsed += scene->frameDt;
        if (state->elapsed >= lbl_8029E398) {
            state->mode = 2;
            PlaySfxAtPositionB(0x10F, &node->pos, lbl_8029E39C);
            return;
        }
        {
            Mtx44 turn;

            AxisAngleToMtx44(turn, &state->savedBasis[0], lbl_8029E3A0 * EvaluateEasingCurve(0, state->elapsed, lbl_8029E398));
            RotateVectors(turn, &node->basisRow0, &state->savedBasis[0], 3);
        }
        break;
    case 2:
        break;
    }
}

/**
 * @note Address: 0x8007CABC
 * @note Size: 0xB4
 *
 * Restores the saved orientation and position, starts `node` turning
 * (mode 1) and plays its sound. Does nothing for NULL.
 */
void StartTurningActor(CollisionNode *node) {
    if (node != NULL) {
        TurningActorState *state = (TurningActorState *) node->extraData;

        RestoreSavedTransform(node);
        state->mode = 1;
        PlaySfxAtPositionB(0x10E, &node->pos, lbl_8029E39C);
    }
}

/**
 * @note Address: 0x8007CB70
 * @note Size: 0x80
 *
 * Puts `node` back to the orientation and position it saved and stops
 * its turn (mode 0). Does nothing for NULL. StartTurningActor inlines it.
 */
void ResetTurningActor(CollisionNode *node) {
    RestoreSavedTransform(node);
}

/**
 * @note Address: 0x8007CBF0
 * @note Size: 0x110
 *
 * Gives `node` the extra data of a turning node (code 0x32), saves its
 * orientation and position in it, and resets it to them (which also clears
 * the elapsed time and the mode).
 */
void InitTurningActor(CollisionNode *node) {
    TurningActorState *state;

    InitCtxSubtypeAndAllocExtraData(node, 0x32);
    state = (TurningActorState *) node->extraData;
    state->savedBasis[0] = node->basisRow0;
    state->savedBasis[1] = node->basisRow1;
    state->savedBasis[2] = node->basisRow2;
    state->savedPos = node->pos;
    RestoreSavedTransform(node);
}

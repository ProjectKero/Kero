#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DvdAssetPaths.h"
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/ModelAsset.h"
#include "game/SaveSlotState.h"
#include "game/Scene.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/SharedConstants.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/SpawnAttachedGimmickModels.h"
#include "game/AimPlayerAtTarget.h"
#include "game/fn_800ABFE0.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/SpawnLevelPlayer.h"

/* A character's 7 stat words, copied into the player's record. */
typedef struct CharacterStats {
    u32 words[7];
} CharacterStats;

/* Typed views of two tables sweep data still defines as raw words: the frog
 * models by preset (sweep_data_80167448.c) and the stats by character kind
 * (sweep_data_80168768.c). */
extern ModelAsset lbl_80167700[15];
extern CharacterStats lbl_80168BE8[20];

extern const f32 lbl_8029C8C4; /* 0.1f */
extern const f32 lbl_8029C910; /* 0.35f */

/* Flags every spawned model gets (the catapult lacks 0x20000000). */
#define SPAWNED_MODEL_FLAGS (0x28020000 | 0x40)

/* The player-record fields this fills, relative to its base at
 * ctx + 0x14 + playerIndex * 0xA0. */
#define REC_KIND(rec)           (*(u8 *) ((rec) + 0x03))
#define REC_CHARACTER(rec)      (*(Actor **) ((rec) + 0x04))
#define REC_FROG(rec)           (*(Actor **) ((rec) + 0x10))
#define REC_CATAPULT(rec)       (*(Actor **) ((rec) + 0x14))
#define REC_FROGS(rec)          ((Actor **) ((rec) + 0x18))
#define REC_STATS(rec)          (*(CharacterStats *) ((rec) + 0x24))
#define REC_PRESET(rec)         (*(PlayerKindPreset *) ((rec) + 0x40))

/* Spawns the save slot's companion frog `preset` (one more than its preset
 * index; 0 = none) into `slot`. */
static inline void SpawnCompanionFrog(Actor **slot, s32 preset) {
    Actor *actor;

    if (preset > 0) {
        actor = fn_800ABFE0(g_scene, &lbl_80167700[preset - 1].msfPath, lbl_80167700[preset - 1].name);
        if (actor != NULL) {
            *slot = actor;
            actor->flags |= SPAWNED_MODEL_FLAGS;
            actor->subtype = 2;
            *(s16 *) ((u8 *) actor->extraData + 0x78) = preset - 1;
            *(f32 *) ((u8 *) actor->extraData + 0x80) = lbl_8029C8C4;
            lbl_80168990[preset - 1].unk27 = 3;
        }
    }
}

/**
 * @note Address: 0x80008058
 * @note Size: 0x554
 *
 * Sets up player `playerIndex` of a golf level from its transition-params
 * entry: copies the character's stats and the frog preset into the
 * player's record along with the entry's throw codes, pad slot, control
 * scheme and score, and resets the per-hole state. Then spawns the
 * character model (with its attached gimmick parts; kinds 9 and 10 hide
 * some animation channels), the frog, and for character 0 in modes 0, 1
 * and 3 the save slot's two companion frogs, and finally the catapult, all
 * at the level's start position and snapped to the ground.
 *
 * NonMatching: register numbering only.
 */
void SpawnLevelPlayer(void *ctx_, s32 playerIndex, LevelTransitionPlayerRecord *entry) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = ctx + playerIndex * 0xA0 + 0x14;
    Actor *actor;

    REC_KIND(rec) = entry->id;
    REC_STATS(rec) = lbl_80168BE8[entry->id];
    REC_PRESET(rec) = lbl_80168990[entry->field2];
    REC_PRESET(rec).unk27 = 3;
    *(s8 *) (rec + 0x7D) = entry->field8;
    *(s32 *) (rec + 0x68) = entry->score;
    *(u8 *) (rec + 0x84) = entry->fieldA;
    if (*(s8 *) (rec + 0x7D) == -1) {
        g_levelTransitionParams.flags |= 1;
    }
    *(u8 *) (rec + 0x71) = entry->throwOutcomeCode[0];
    *(u8 *) (rec + 0x72) = entry->throwOutcomeCode[1];
    *(u8 *) (rec + 0x73) = entry->throwOutcomeCode[2];
    *(u8 *) (rec + 0x74) = entry->throwOutcomeCode[3];
    *(u8 *) (rec + 0x75) = entry->throwOutcomeCode[4];
    *(u8 *) (rec + 0x76) = 0;
    *(u8 *) (rec + 0x77) = 0;
    *(f32 *) (rec + 0x94) = lbl_8029C8D8;
    *(f32 *) (rec + 0x90) = lbl_8029C8D8;
    *(s16 *) (rec + 0x9C) = 0;
    *(s16 *) (rec + 0x9A) = 0;
    *(s16 *) (rec + 0x98) = 0;
    *(s32 *) (rec + 0x88) = -1;
    *(s32 *) (rec + 0x8C) = -1;
    *(u8 *) (rec + 0x7F) = 100;

    if ((REC_CHARACTER(rec) = fn_800ABFE0(g_scene, &g_gimmickModels[entry->id].msfPath, g_gimmickModels[entry->id].name)) != NULL) {
        actor = REC_CHARACTER(rec);
        actor->pos = *(Vec *) (ctx + 0x2D0);
        actor->flags |= SPAWNED_MODEL_FLAGS;
        actor->subtype = 1;
        *(f32 *) ((u8 *) actor->extraData + 0x18) = lbl_8029C8CC;
        *(s16 *) ((u8 *) actor->extraData + 0x78) = entry->id;
        *(f32 *) ((u8 *) actor->extraData + 0x80) = lbl_8029C910;
        *(s16 *) ((u8 *) actor->extraData + 0xE6) = playerIndex;
        SnapActorToGroundHeight(actor);
        *(Actor **) (rec + 0xC) = NULL;
        *(Actor **) (rec + 0x8) = NULL;
        SpawnAttachedGimmickModels((GimmickPartOwner *) rec, entry->id);
        switch (entry->id) {
        case 9:
            SetAnimChannelNodeFlag(REC_CHARACTER(rec), 6, FALSE);
            break;
        case 10:
            SetAnimChannelNodeFlag(REC_CHARACTER(rec), 6, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0x8), 6, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0xC), 6, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0x8), 5, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0xC), 5, FALSE);
            break;
        }
    }

    if ((REC_FROG(rec) = fn_800ABFE0(g_scene, &lbl_80167700[entry->field2].msfPath, lbl_80167700[entry->field2].name)) != NULL) {
        actor = REC_FROG(rec);
        actor->pos = *(Vec *) (ctx + 0x2D0);
        actor->flags |= SPAWNED_MODEL_FLAGS;
        actor->subtype = 2;
        *(f32 *) ((u8 *) actor->extraData + 0x18) = REC_PRESET(rec).params[0];
        if (ctx[0x85F0] >= 0x18 && ctx[0x85F0] < 0x1D) {
            *(f32 *) ((u8 *) actor->extraData + 0x18) *= lbl_8029C8C8;
        }
        *(s16 *) ((u8 *) actor->extraData + 0x78) = entry->field2;
        *(f32 *) ((u8 *) actor->extraData + 0x80) = lbl_8029C8C4;
        SnapActorToGroundHeight(actor);
    }

    REC_FROGS(rec)[0] = NULL;
    REC_FROGS(rec)[1] = NULL;
    REC_FROGS(rec)[2] = NULL;
    if ((ctx[0x85F1] == 0 || ctx[0x85F1] == 1 || ctx[0x85F1] == 3) && entry->id == 0) {
        REC_FROGS(rec)[0] = REC_FROG(rec);
        SpawnCompanionFrog(&REC_FROGS(rec)[1], g_currentSaveSlot->companionPresets[0]);
        SpawnCompanionFrog(&REC_FROGS(rec)[2], g_currentSaveSlot->companionPresets[1]);
    }

    if ((REC_CATAPULT(rec) = fn_800ABFE0(g_scene, &g_catapultMsfPath, lbl_80143670)) != NULL) {
        actor = REC_CATAPULT(rec);
        actor->pos = *(Vec *) (ctx + 0x2D0);
        actor->flags |= 0x08020000 | 0x40;
        actor->subtype = 0xC;
        *(f32 *) ((u8 *) actor->extraData + 0x18) = lbl_8029C8C0;
        *(s16 *) ((u8 *) actor->extraData + 0x78) = entry->unk9;
        *(f32 *) ((u8 *) actor->extraData + 0x80) = lbl_8029C8C0;
        SnapActorToGroundHeight(actor);
    }

    AimPlayerAtTarget(ctx, playerIndex);
}

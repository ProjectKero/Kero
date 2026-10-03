#ifndef GAME_MODELASSET_H
#define GAME_MODELASSET_H

#include <dolphin/types.h>

/* A model file and the render-slot key it is registered under;
 * SpawnSceneModel(mgr, &asset->msfPath, asset->name) spawns it. */
typedef struct ModelAsset {
    char *msfPath;
    char *name;
} ModelAsset;

/* The frog model of each preset. */
extern ModelAsset g_playerModelPresets[15];

typedef struct ScaledModelAsset {
    char *msfPath;
    char *name;
    f32 scale;
} ScaledModelAsset;

/* Course select: the planet models, by course kind. */
extern ScaledModelAsset g_courseSelectModels[6];
/* Course gimmick models ("g_<name>.msf"). */
extern ModelAsset g_gimmickModels[23];

/* Character models ("a_<code>.msf"), selected through g_characterModelParts. */
extern ModelAsset g_characterModels[23];
/* Course entity models, by entity kind - 1. */
extern ModelAsset g_courseEntityModels[16];

#endif

#ifndef GAME_ASSETTABLES_H
#define GAME_ASSETTABLES_H

#include <dolphin/types.h>
#include "game/FrogKind.h"
#include "game/SongBank.h"

/* The game's asset tables (game/AssetTables.c): the files each game state,
 * course, model, sound bank, music track, movie and demo loads. */

/* A model file and the render-slot key it is registered under;
 * SpawnSceneModel(mgr, &asset->msfPath, asset->name) spawns it. */
typedef struct ModelAsset {
    char *msfPath;
    char *name;
} ModelAsset;

/* A model file and the collision radius its actor gets (ModelExtraData.collisionRadius). */
typedef struct ModelAssetWithRadius {
    char *msfPath;
    char *name;
    f32 radius;
} ModelAssetWithRadius;

/* A sound-effect bank: its id and its "xxx.sfx" file. The v*.sfx entries
 * are per-character voice banks. */
typedef struct SfxBankEntry {
    s32 id;
    char *path;
} SfxBankEntry;

/* One music track. `flags` is passed to RequestMusicStreamStart: bit 0 ->
 * rateFlagLow, bit 1 -> rateSelect. */
typedef struct MusicTrackEntry {
    s32 flags;
    char *filename;
} MusicTrackEntry;

/* DVD asset path (format string) per game state or course; NULL where a
 * slot is unused. States pass &g_stateAssetTable[i] to LoadStateScene, and
 * OpLoadStage only allows a slot that is non-NULL. */
extern char *g_stateAssetTable[52];

/* DVD asset path slots. Loaders take the slot's address; a %s is replaced
 * with the language suffix. */
extern char *g_commTexCatPath;
extern char *g_gameTexCatPath;
extern char *g_titleCatPath;
extern char *g_modeSelCatPath;
extern char *g_mapSelCatPath;
extern char *g_awardTexCatPath;
extern char *g_loadTexCatPath;
extern char *g_saveTexCatPath;

/* The Champion course intro's texture catalogue for each planet
 * ("g_intro%s.cat" and on; [5] is NULL), chosen by InitLevelState from the
 * course index, and [6] "n_intro%s.cat", the loading screen's. */
extern char *g_courseIntroCatPaths[7];

/* One catalog path per planet variant. */
extern char *g_planetVariantCatalogPaths[5];

/* Course select: the planet models, by course kind. */
extern ModelAssetWithRadius g_courseSelectModels[6];
/* On-course character models ("g_<code>.msf"): [0] to [19] by Character id,
 * then the extra parts (20 g_tanb, 21 g_tanr, 22 g_poch). */
extern ModelAsset g_courseCharacterModels[23];
/* Character models ("a_<code>.msf"), selected through g_characterModelParts. */
extern ModelAsset g_characterModels[23];
/* The frog model of each preset. */
extern ModelAsset g_playerModelPresets[FROG_KIND_COUNT];
/* Course entity models, by entity kind - 1. The level loader's debug message
 * calls this table monsters[] and the kind "who". */
extern ModelAsset g_courseEntityModels[16];

extern char *g_catapultMsfPath;
extern char *g_gashpongMsfPath;
extern char *g_handMsfPath;
extern char *g_songsPackPath;

extern SfxBankEntry g_sfxBanks[24];
extern SongBankSourceEntry g_songBankSources[16];
extern MusicTrackEntry g_musicTracks[76];
/* The movie files, by movie index. */
extern char *g_moviePaths[32];
/* The demo archives ("demo0.cat" and on), one per stage, with a terminating NULL. */
extern char *g_demoCatPaths[24];
/* The buttons as the course scripts see them (GetMappedPressedButtonValue and its siblings):
 * g_scriptButtonMasks[i] is the script bit of pad bit i. */
#define SCRIPT_BUTTON_B 0x0010
#define SCRIPT_BUTTON_UNUSED_20 0x0020 /* from pad bit 7, which no pad sets */
#define SCRIPT_BUTTON_A 0x0040
#define SCRIPT_BUTTON_X 0x0080
#define SCRIPT_BUTTON_L 0x0004
#define SCRIPT_BUTTON_R 0x0008
#define SCRIPT_BUTTON_Z 0x0200
#define SCRIPT_BUTTON_Y 0x0800
#define SCRIPT_BUTTON_UP 0x1000
#define SCRIPT_BUTTON_RIGHT 0x2000
#define SCRIPT_BUTTON_DOWN 0x4000
#define SCRIPT_BUTTON_LEFT 0x8000
extern u16 g_scriptButtonMasks[12];

#endif

#ifndef GAME_DVDASSETPATHS_H
#define GAME_DVDASSETPATHS_H

#include <dolphin/types.h>

/* DVD asset path slots (.sdata 0x8029BC50-0x8029BC7C). Loaders take the
 * slot's address; a %s is replaced with the language suffix. */
extern char *g_commTexCatPath;
extern char *g_gameTexCatPath;
extern char *g_titleCatPath;
extern char *g_modeSelCatPath;
extern char *g_mapSelCatPath;
extern char *g_awardTexCatPath;
extern char *g_loadTexCatPath;
extern char *g_saveTexCatPath;
extern char *g_catapultMsfPath;
extern char *g_gashpongMsfPath;
extern char *g_handMsfPath;
extern char *g_songsPackPath;

/* The Champion course intro's texture catalogue for each planet
 * ("g_intro%s.cat" and on; [5] is NULL), chosen by InitLevelState from the
 * course index, and [6] "n_intro%s.cat", the loading screen's. */
extern char *g_courseIntroCatPaths[7];

/* The demo archives ("demo0.cat" and on), one per stage, with a terminating NULL. */
extern char *g_demoCatPaths[24];

#endif

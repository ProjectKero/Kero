#ifndef _GAME_FORMATLANGSUFFIXEDFILENAME
#define _GAME_FORMATLANGSUFFIXEDFILENAME

#include <dolphin/types.h>

extern char g_langFileSuffixes[6][4]; /* the filename suffix of each language; the storage is in game/GameStates.c */
void FormatLangSuffixedFilename(char *dst, const char *fmt);

#endif

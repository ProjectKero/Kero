#ifndef GAME_COPYPLAYERCUSTOMIZATION_H
#define GAME_COPYPLAYERCUSTOMIZATION_H

#include <dolphin/types.h>

struct ThrowResultScreen;

/* `screen` is not read; every caller passes its level's throw result screen. */
void CopyPlayerCustomization(struct ThrowResultScreen *screen);

#endif

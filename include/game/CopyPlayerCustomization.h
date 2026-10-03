#ifndef GAME_COPYPLAYERCUSTOMIZATION_H
#define GAME_COPYPLAYERCUSTOMIZATION_H

#include <dolphin/types.h>

/* `ctx` is not read; every caller passes its record at +0x808. */
void CopyPlayerCustomization(void *ctx);

#endif

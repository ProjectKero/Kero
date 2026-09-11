#ifndef DOLPHIN_DVD_MAYBESHOWERRORSCREEN
#define DOLPHIN_DVD_MAYBESHOWERRORSCREEN

#include <dolphin/types.h>
#include "dolphin/gx/GXTypes.h"

void MaybeShowErrorScreen(GXColor *bg, GXColor *fg, const char *msg, u32 bgValue);

#endif

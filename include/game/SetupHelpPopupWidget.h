#ifndef _GAME_SETUPHELPPOPUPWIDGET
#define _GAME_SETUPHELPPOPUPWIDGET

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/TextureCacheEntry.h"

PadTriggerPopupRecord *SetupHelpPopupWidget(u32 flags, s32 focusIndex, TextureCacheEntry *resourceSlot);

/* Hint text: per-language tables of line arrays, and flat line arrays. */
extern char **lbl_80169DC8[6];
extern char **lbl_80169DE0[6];
extern char **lbl_80169DF8[6];
extern char **lbl_80169E10[6];
extern char **lbl_80169E28[6];
extern char **lbl_80169E40[6];
extern char **lbl_80169E58[6];
extern char *lbl_80169F98[6];
extern char *lbl_80169FB0[6];
extern char *lbl_80169D30[4];
extern char *lbl_80169D40[10];
extern char *lbl_80169D68[10];
extern char *lbl_80169D90[6];
extern char *lbl_80169DA8[8];

#endif

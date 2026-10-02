#ifndef GAME_VSARENATABLES_H
#define GAME_VSARENATABLES_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* The VS arena screens' UI data, in game/sweep_data/sweep_data_8024B138.c.
 *
 * lbl_802502B0 (0x50 bytes) holds small byte tables: a character -> default
 * frog lookup (offset 0, 20 bytes, seeds a player's frog cursor when they
 * confirm a character), a previous character -> next default character lookup
 * (offset 0x14, 20 bytes, seeds the next player's character cursor) and the
 * GET READY screen's pickable counts per item type (offset 0x28, 0x11 bytes).
 * The code reaches the rect tables that follow it as byte offsets from this
 * symbol, as retail does: lbl_80250300 (s16 {x,y} icon positions) at +0x50,
 * the portrait rects at +0xA8, lbl_802506E8 (the entry tab's rects) at +0x438
 * and lbl_802509C8 (the shop tab's rects, whose last four words are the y of
 * each player row) at +0x718. */
extern u8 lbl_802502B0[0x50];
extern TexturedRect lbl_80250358[0x39];
extern TexturedRect lbl_802506E8[0x2E];
extern TexturedRect lbl_802509C8[0x3B];

#define ENTRY_RECTS ((TexturedRect *) (lbl_802502B0 + 0x438))
#define SHOP_RECTS ((TexturedRect *) (lbl_802502B0 + 0x718))
#define PORTRAIT_RECTS ((TexturedRect *) (lbl_802502B0 + 0xA8))

#endif

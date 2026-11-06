/* Port overlay: Aurora's CARDInit takes the game and maker codes. */
#ifndef KERO_PORT_CARD_H
#define KERO_PORT_CARD_H
#include_next <dolphin/card.h>
#define CARDInit() CARDInit("GKRE", "B2")
#endif

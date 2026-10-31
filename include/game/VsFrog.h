#ifndef GAME_VSFROG_H
#define GAME_VSFROG_H

/* A bit of VsArenaSetupState.availableFrogMask (and VsSetupWizard.unlockedFrogs): the frogs a Vs player
 * can pick. Bits 0-3 are the starting frogs; the others are named for what unlocks them. */
typedef enum VsFrog {
    VS_FROG_TIPPI = 4,         /* either Princess Tippi Bottle Cap */
    VS_FROG_LUNK = 5,          /* either Lunk cap */
    VS_FROG_PAPPY = 6,         /* the Pappy or Pepe, Pappy & Papoo cap */
    VS_FROG_WADDLELOT = 7,     /* either Sir Waddlelot cap */
    VS_FROG_SPARKY_WHOOSH = 8, /* either Sparky & Whoosh cap */
    VS_FROG_KOSMO = 9,         /* either Kosmo cap */
    VS_FROG_GUMBAH_GOO = 10,   /* the Gumbah-Goo cap */
    VS_FROG_SECRET_1 = 12,     /* UNLOCK_MASK_SECRET_1 */
    VS_FROG_KING = 13          /* UNLOCK_MASK_KING */
} VsFrog;

#endif

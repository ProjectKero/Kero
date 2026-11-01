#ifndef GAME_FROGKIND_H
#define GAME_FROGKIND_H

/* A frog's kind, ModelExtraData.modelKind of the player's frog: its index in g_playerModelPresets and in the
 * frog roster (g_frogRosterTable*, whose English names these are), with its model file ("f_<code>.msf") and
 * what the roster says of it. */
typedef enum FrogKind {
    FROG_KIND_SKITTER = 0,      /* "puri": Scooter's frog */
    FROG_KIND_SEBASTIAN = 1,    /* "bask": a wicker frog, Picwick's */
    FROG_KIND_SLUGGER = 2,      /* "refe": Sluggy's frog, which hates water */
    FROG_KIND_POUNCER = 3,      /* "pand": born in China, loves bamboo leaves */
    FROG_KIND_DIPSY = 4,        /* "hime": swims laps around you */
    FROG_KIND_LIL_LUNK = 5,     /* "iwao": handles lava */
    FROG_KIND_BINKY = 6,        /* "tane": small, good in the water */
    FROG_KIND_WADSWORTH = 7,    /* "penr": mechanical, loves oil and electricity */
    FROG_KIND_SHAKEY = 8,       /* "poch": a ghost, lava does not affect it */
    FROG_KIND_ATOM = 9,         /* "adam": has antennas */
    FROG_KIND_FLIPPY = 10,      /* "boss": a capsule frog */
    FROG_KIND_FLY_GUY = 11,     /* "supr": a super frog; keeps its strokeIndex as its energy (see FrogEnergy) */
    FROG_KIND_SCRAPPY = 12,     /* "kusa": a creepy looking frog; always normal energy */
    FROG_KIND_KING_CROAKY = 13, /* "king": the king of frogs */
    FROG_KIND_PIG_STY = 14,     /* "booc": not a pig, not Oinka */
    FROG_KIND_COUNT = 15
} FrogKind;

#endif

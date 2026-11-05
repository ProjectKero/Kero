#ifndef GAME_FROGKIND_H
#define GAME_FROGKIND_H

/* A frog's kind, ModelExtraData.modelKind of the player's frog: its index in g_playerModelPresets and in the
 * frog roster (g_activeFrogRosterTable, whose English names these are), with its model file ("f_<code>.msf") and
 * what the roster says of it. */
typedef enum FrogKind {
    FROG_KIND_SKITTER = 0,      /* "puri": Scooter's default frog */
    FROG_KIND_SEBASTIAN = 1,    /* "bask": Picwick's default frog, made of wicker */
    FROG_KIND_SLUGGER = 2,      /* "refe": Sluggy's default frog, which hates water */
    FROG_KIND_POUNCER = 3,      /* "pand": Pan-Pan's default frog */
    FROG_KIND_DIPSY = 4,        /* "hime": Princess Tippi's default frog; dives */
    FROG_KIND_LIL_LUNK = 5,     /* "iwao": Lunk's default frog; crosses lava */
    FROG_KIND_BINKY = 6,        /* "tane": Pappy's default frog (Pepe, Pappy and Papoo) */
    FROG_KIND_WADSWORTH = 7,    /* "penr": Sir Waddlelot's default frog; dives */
    FROG_KIND_SHAKEY = 8,       /* "poch": Sparky and Whoosh's default frog; crosses lava */
    FROG_KIND_ATOM = 9,         /* "adam": Kosmo's default frog */
    FROG_KIND_FLIPPY = 10,      /* "boss": Gumbah-Goo's default frog, a capsule */
    FROG_KIND_FLY_GUY = 11,     /* "supr": nobody's; dives, lava-proof, launch x1.1; the first story's ending grants Scrappy instead; nothing here grants this one */
    FROG_KIND_SCRAPPY = 12,     /* "kusa": nobody's; lava-proof, cannot dive; granted (growth 1) by the ship script right after the first story's ending movie */
    FROG_KIND_KING_CROAKY = 13, /* "king": King Hippity-Hop's default frog; dives; the second story's ending unlocks it for Vs only (UNLOCK_MASK_KING) */
    FROG_KIND_PIG_STY = 14,     /* "booc": Captain Oinka's default frog; no dive, no lava; the second story's ending unlocks King Croaky instead; nothing here grants this one */
    FROG_KIND_COUNT = 15
} FrogKind;

#endif

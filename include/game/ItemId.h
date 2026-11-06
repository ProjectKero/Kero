#ifndef GAME_ITEMID_H
#define GAME_ITEMID_H

/* A stocked item: its 1-based place in g_activeStockedItemTable (a PlayerState.stockedItems entry holds the id
 * itself, 0 for none) and what LevelData.activeItem and UseStockedItem's `kind` take. Entries 19 and 20 of the
 * table are frogs (Sebastian, Slugger), not items. */
typedef enum ItemId {
    ITEM_NONE = 0,
    ITEM_FROG_FUEL = 1,     /* two steps more energetic, at most to FROG_ENERGY_MAX */
    ITEM_POWER_FUEL = 2,    /* four steps more energetic */
    ITEM_BETA_RIBBOTIN = 3, /* a tired frog (FROG_ENERGY_TIRED or worse) is back to normal */
    ITEM_JUMP_PUMP = 4,     /* the shot is 1.3 times as fast */
    ITEM_WING = 5,          /* a tighter curve (saves sideAccel) */
    ITEM_FLYDAR = 6,        /* flies are eaten from further away */
    ITEM_FROG_GUARD = 7,
    ITEM_SLO_MO_MAKER = 8,  /* slows the power gauge */
    ITEM_SUPER_SPRING = 9,  /* hops further after landing */
    ITEM_INSTA_ICE = 10,    /* lava can be swum in: no lava bounce */
    ITEM_FLY_BYE = 11,      /* no flies are eaten */
    ITEM_FROCKET = 12,      /* the shot is 1.3 times as fast, and the frog is dizzy afterward */
    ITEM_SCUBA_FROG = 13,   /* dives in rivers and lakes */
    ITEM_DE_BOUNCER = 14,   /* hops less after landing */
    ITEM_POWER_STAR = 15,   /* invincible: while it is active, OpSetFrogEnergy ignores any change that would leave the frog more tired */
    ITEM_ROCK = 16,         /* too heavy to be pushed by the wind, and does not slip on slippery ground */
    ITEM_LUCKY_PLAQUE = 17,
    ITEM_BIG_10_BANG = 18
} ItemId;

#endif

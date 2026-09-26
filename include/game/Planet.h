#ifndef GAME_PLANET_H
#define GAME_PLANET_H

#include <dolphin/types.h>

/* The five planets (worlds), in the order the per-planet asset tables use.
 * Course index = 8 + planet * 4 + hole. */
typedef enum Planet {
    PLANET_RIBBETOPIA = 0, /* "green" */
    PLANET_LAVATRON = 1,   /* "fire" */
    PLANET_TECHTRON = 2,   /* "city" */
    PLANET_FROSTICLE = 3,  /* "ice" */
    PLANET_HYPNOTRON = 4,  /* "space" */
    PLANET_COUNT = 5
} Planet;

#endif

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

/* The selected course (LevelData.courseIndex): four holes on each planet from 8 on,
 * then two special courses. */
#define COURSE_FIRST 8
#define COURSES_PER_PLANET 4
typedef enum CourseIndex {
    COURSE_RIBBETOPIA_1 = 8, COURSE_RIBBETOPIA_2, COURSE_RIBBETOPIA_3, COURSE_RIBBETOPIA_4,
    COURSE_LAVATRON_1, COURSE_LAVATRON_2, COURSE_LAVATRON_3, COURSE_LAVATRON_4,
    COURSE_TECHTRON_1, COURSE_TECHTRON_2, COURSE_TECHTRON_3, COURSE_TECHTRON_4,
    COURSE_FROSTICLE_1, COURSE_FROSTICLE_2, COURSE_FROSTICLE_3, COURSE_FROSTICLE_4,
    COURSE_HYPNOTRON_1, COURSE_HYPNOTRON_2, COURSE_HYPNOTRON_3, COURSE_HYPNOTRON_4,
    COURSE_SPECIAL = 28,  /* no entry in the main asset table; counts as a Hypnotron course for planet lookups */
    COURSE_TUTORIAL = 29  /* the tutorial; counts as a Ribbetopia course for planet lookups */
} CourseIndex;

#endif

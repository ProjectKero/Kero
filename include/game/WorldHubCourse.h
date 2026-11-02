#ifndef _GAME_WORLDHUBCOURSE
#define _GAME_WORLDHUBCOURSE

#include <dolphin/types.h>

/* One hole of a course: the stage played and its rules (g_holeModePairs
 * index, giving LevelTransitionParams.mode0/mode1). */
typedef struct WorldHubCourseHole {
    u8 stage;
    u8 mode;
} WorldHubCourseHole;

/* One Champion mode course: g_worldHubCourses, or g_generatedCourse. */
typedef struct WorldHubCourse {
    u8 characterId;      /* 0x0: the rival played (g_characterNameTable index) */
    s8 introMovie;       /* 0x1: g_moviePaths index of the rival's intro cutscene,
                          * played on the rival's first course; -1 on the rest */
    u8 requiredProgress; /* 0x2: listed once the save slot's progress (+0x3A) reaches this */
    u8 world : 3;        /* 0x3: carousel planet it is listed under */
    u8 number : 5;       /* 0x3: its position in this table */
    WorldHubCourseHole holes[4]; /* 0x4 */
} WorldHubCourse;

#define WORLD_HUB_COURSE_COUNT 23

/* A g_worldHubCourses index: the planet and the rival of the course. SaveSlotData.clearedCourses
 * holds one bit per course, and the first and second stories end with the last course cleared on
 * HUB_COURSE_HYPNOTRON_GUMBAH_GOO and HUB_COURSE_RIBBETOPIA_SPARKY_WHOOSH_2. */
typedef enum WorldHubCourseId {
    HUB_COURSE_RIBBETOPIA_PAN_PAN_1 = 0,
    HUB_COURSE_FROSTICLE_TIPPI_1 = 1,
    HUB_COURSE_LAVATRON_LUNK_1 = 2,
    HUB_COURSE_RIBBETOPIA_PAPPY = 3,
    HUB_COURSE_TECHTRON_WADDLELOT_1 = 4,
    HUB_COURSE_HYPNOTRON_PAN_PAN_2 = 5,
    HUB_COURSE_FROSTICLE_SPARKY_WHOOSH_1 = 6,
    HUB_COURSE_LAVATRON_PEPE_PAPPY_PAPOO = 7,
    HUB_COURSE_RIBBETOPIA_LUNK_2 = 8,
    HUB_COURSE_HYPNOTRON_KOSMO_1 = 9,
    HUB_COURSE_TECHTRON_TIPPI_2 = 10,
    HUB_COURSE_FROSTICLE_WADDLELOT_2 = 11,
    HUB_COURSE_LAVATRON_SPARKY_WHOOSH_2 = 12,
    HUB_COURSE_TECHTRON_KOSMO_2 = 13,
    HUB_COURSE_HYPNOTRON_GUMBAH_GOO = 14,
    HUB_COURSE_LAVATRON_PAN_PAN_2 = 15,
    HUB_COURSE_FROSTICLE_PEPE_PAPPY_PAPOO = 16,
    HUB_COURSE_HYPNOTRON_WADDLELOT_2 = 17,
    HUB_COURSE_TECHTRON_GUMBAH_GOO = 18,
    HUB_COURSE_LAVATRON_KOSMO_2 = 19,
    HUB_COURSE_HYPNOTRON_TIPPI_2 = 20,
    HUB_COURSE_FROSTICLE_LUNK_2 = 21,
    HUB_COURSE_RIBBETOPIA_SPARKY_WHOOSH_2 = 22
} WorldHubCourseId;

extern WorldHubCourse g_worldHubCourses[WORLD_HUB_COURSE_COUNT];

/* A course of four random holes on one world, built by the world hub and
 * by character select. */
extern WorldHubCourse g_generatedCourse;

/* The course being played, or NULL. */
extern WorldHubCourse *g_activeCourse;

#endif

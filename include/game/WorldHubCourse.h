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

extern WorldHubCourse g_worldHubCourses[WORLD_HUB_COURSE_COUNT];

/* A course of four random holes on one world, built by the world hub and
 * by character select. */
extern WorldHubCourse g_generatedCourse;

/* The course being played, or NULL. */
extern WorldHubCourse *g_activeCourse;

void SetupChampionCourseHole(WorldHubCourse *course, s32 hole, s32 score);

#endif

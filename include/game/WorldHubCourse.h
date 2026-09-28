#ifndef _GAME_WORLDHUBCOURSE
#define _GAME_WORLDHUBCOURSE

#include <dolphin/types.h>

/* One course of the world hub's course list (g_worldHubCourses). */
typedef struct WorldHubCourse {
    u8 characterId;      /* 0x0: the rival listed for it (g_characterNameTable index) */
    u8 unk1;             /* 0x1: characterId on a rival's first course, 0xFF on the rest */
    u8 requiredProgress; /* 0x2: listed once the save slot's progress (+0x3A) reaches this */
    u8 world : 3;        /* 0x3: carousel planet it is listed under */
    u8 number : 5;       /* 0x3: its position in this table */
    u8 unk4[8];
} WorldHubCourse;

#define WORLD_HUB_COURSE_COUNT 23

extern WorldHubCourse g_worldHubCourses[WORLD_HUB_COURSE_COUNT];

#endif

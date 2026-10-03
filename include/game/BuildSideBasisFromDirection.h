#ifndef GAME_BUILDSIDEBASISFROMDIRECTION_H
#define GAME_BUILDSIDEBASISFROMDIRECTION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Three unit vectors that form a basis around a direction. */
typedef struct DirectionBasis {
    union {
        struct {
            Vec right; /* +0x00: the Y axis crossed with `dir` */
            Vec up;    /* +0x0C: `dir` crossed with `right` */
            Vec dir;   /* +0x18 */
        };
        Mtx33 rows;    /* the three axes as rows */
    };
} DirectionBasis;

/* Sets `basis->dir` to `dir` normalised and builds right and up from it. */
void BuildSideBasisFromDirection(DirectionBasis *basis, Vec *dir);

#endif

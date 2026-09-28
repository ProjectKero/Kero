#include <dolphin/types.h>
#include <string.h>
#include "game/Movie.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x800BF040
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * Allocates a closed movie with its own player, drawn full screen.
 */
Movie *CreateMovie(void) {
    Movie *movie = GameHeapAlloc(sizeof(Movie));

    if (movie != NULL) {
        memset(movie, 0, sizeof(Movie));
        movie->state = MOVIE_CLOSED;
        movie->player = ThpPlayerInit(1);
        movie->width = 640;
        movie->height = 480;
    }
    return movie;
}

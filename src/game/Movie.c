#include <dolphin/types.h>
#include "game/Movie.h"
#include "game/GameHeap.h"
#include "game/RenderPipelineState.h"

/**
 * @note Address: 0x800BEC50
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 */
void SetMovieDrawRect(Movie *movie, s32 x, s32 y, s32 width, s32 height) {
    movie->x = x;
    movie->y = y;
    movie->width = width;
    movie->height = height;
}

/**
 * @note Address: 0x800BEC64
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Called once the frame's GX work is done, to recycle the texture sets the
 * frame drew.
 */
void MovieDrawDone(Movie *movie) {
    ThpPlayerDrawDone(movie->player);
}

/**
 * @note Address: 0x800BEC88
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 */
void DrawMovieFrame(Movie *movie) {
    movie->frame = ThpPlayerDrawCurrentFrame(movie->player, &g_renderState.renderMode, movie->x, movie->y,
                                             movie->width, movie->height);
}

/**
 * @note Address: 0x800BECD8
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * While the movie is playing, follows the player: back to MOVIE_PREPARED
 * when it is preparing again, MOVIE_ENDED once it has played to the end,
 * paused or failed. Callers poll this once per frame and tear the movie
 * down as soon as it stops reporting MOVIE_PLAYING.
 */
void UpdateMovieState(Movie *movie) {
    if (movie->state != MOVIE_PLAYING) {
        return;
    }

    switch (movie->player->state) {
    case THP_PLAYER_PREPARE:
        movie->state = MOVIE_PREPARED;
        break;
    case THP_PLAYER_PLAYED:
    case THP_PLAYER_PAUSE:
    case THP_PLAYER_ERROR:
        movie->state = MOVIE_ENDED;
        break;
    }
}

/**
 * @note Address: 0x800BED28
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Stops and closes the movie file and frees the player's work memory. The
 * player itself stays allocated for the next OpenMovie.
 */
void CloseMovie(Movie *movie) {
    switch (movie->player->state) {
    case THP_PLAYER_PREPARE:
    case THP_PLAYER_PLAY:
    case THP_PLAYER_PLAYED:
    case THP_PLAYER_PAUSE:
    case THP_PLAYER_ERROR:
        ThpPlayerStop(movie->player);
    case THP_PLAYER_STOP:
        ThpPlayerClose(movie->player);
        break;
    }
    if (movie->buffer != NULL) {
        GameHeapFree(movie->buffer);
        movie->buffer = NULL;
    }
    movie->state = MOVIE_CLOSED;
}

/**
 * @note Address: 0x800BED98
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 */
void PlayMovie(Movie *movie) {
    if (ThpPlayerPlay(movie->player)) {
        movie->state = MOVIE_PLAYING;
    }
}

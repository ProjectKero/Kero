#include <dolphin/types.h>
#include <string.h>
#include "game/Movie.h"
#include "game/DvdReadMode.h"
#include "game/GameStates.h"
#include "doom/z_zone.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/main.h"

/**
 * @note Address: 0x800BF040
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * Allocates a closed movie with its own player, drawn full screen.
 */
Movie *CreateMovie(void) {
    Movie *movie = Z_Malloc(sizeof(Movie));

    if (movie != NULL) {
        memset(movie, 0, sizeof(Movie));
        movie->state = MOVIE_CLOSED;
        movie->player = THPPlayerInit(1);
        movie->width = 640;
        movie->height = 480;
    }
    return movie;
}

/**
 * @note Address: 0x800BEF70
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * Retail really closes the movie twice before quitting the player.
 */
void DestroyMovie(Movie *movie) {
    if (movie != NULL) {
        CloseMovie(movie);
        CloseMovie(movie);
        THPPlayerQuit(movie->player);
        Z_Free(movie);
        OnMovieDestroyed();
    }
}

/**
 * @note Address: 0x800BEDD8
 * @note Size: 0x198
 *
 * Opens the THP movie at `path` on `movie`'s player (closing the one
 * already open), allocates the player's buffer, picks the audio track (at
 * random when there are several), and prepares playback, looping if
 * `loop`. Returns FALSE if the player is missing or any step fails.
 */
BOOL OpenMovie(Movie *movie, char **path, BOOL onMemory, BOOL loop) {
    THPAudioInfo *audioInfo;

    if (movie->player != NULL) {
        if (movie->player->open) {
            CloseMovie(movie);
        }
        g_useAsyncDvdRead = TRUE;
        if (!THPPlayerOpen(movie->player, path, onMemory)) {
            return FALSE;
        }
        g_useAsyncDvdRead = FALSE;
        movie->onMemory = onMemory;
        audioInfo = THPPlayerGetAudioInfo(movie->player);
        movie->buffer = Z_Malloc(THPPlayerCalcNeedMemory(movie->player));
        if (movie->buffer == NULL) {
            return FALSE;
        }
        THPPlayerSetBuffer(movie->player, movie->buffer);
        if (audioInfo->sndNumTracks > 1) {
            movie->audioTrack = MTRandomSmall() % audioInfo->sndNumTracks;
        } else {
            movie->audioTrack = 0;
        }
        if (!THPPlayerPrepare(movie->player, 0, loop != FALSE, movie->audioTrack)) {
            return FALSE;
        }
        OnMoviePrepared();
        movie->state = MOVIE_PREPARED;
        movie->frame = 0;
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x800BED98
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 */
void PlayMovie(Movie *movie) {
    if (THPPlayerPlay(movie->player)) {
        movie->state = MOVIE_PLAYING;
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
        THPPlayerStop(movie->player);
    case THP_PLAYER_STOP:
        THPPlayerClose(movie->player);
        break;
    }
    if (movie->buffer != NULL) {
        Z_Free(movie->buffer);
        movie->buffer = NULL;
    }
    movie->state = MOVIE_CLOSED;
}

/**
 * @note Address: 0x800BECD8
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * While the movie is playing, follows the player: back to MOVIE_PREPARED
 * when it is preparing again, MOVIE_ENDED once it has played to the end,
 * paused or failed. Callers poll this once per frame and tear the movie
 * down as soon as it stops reporting MOVIE_PLAYING. `dt` (the frame time
 * every caller passes) is unused.
 */
void UpdateMovieState(Movie *movie, f32 dt) {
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
 * @note Address: 0x800BEC88
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 */
void DrawMovieFrame(Movie *movie) {
    movie->frame = THPPlayerDrawCurrentFrame(movie->player, &g_renderState.renderMode, movie->x, movie->y,
                                             movie->width, movie->height);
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
    THPPlayerDrawDone(movie->player);
}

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

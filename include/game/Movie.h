#ifndef _GAME_MOVIE
#define _GAME_MOVIE

#include <dolphin/types.h>
#include "thp/THPPlayer.h"

/* A THP movie: the game's wrapper around one THPPlayer. The front end, the
 * world hub, the hole preview, the JP title state and the save screens use it to
 * play the movie/NN_xx.thp files, and time their subtitles from `frame`.
 * Lifecycle: CreateMovie, SetMovieDrawRect, OpenMovie, PlayMovie; then
 * UpdateMovieState each tick and DrawMovieFrame/MovieDrawDone each frame
 * until it stops reporting MOVIE_PLAYING; then CloseMovie and DestroyMovie. */

/* Movie.state */
typedef enum MovieState {
    MOVIE_CLOSED = 0,   /* CloseMovie */
    MOVIE_PREPARED = 1, /* OpenMovie, or the player dropped back to preparing */
    MOVIE_PLAYING = 2,  /* PlayMovie */
    MOVIE_ENDED = 4,    /* the player played to the end, paused or failed */
} MovieState;

typedef struct Movie {
    u32 state;          /* +0x00: MovieState */
    s32 audioTrack;     /* +0x04: chosen at random by OpenMovie */
    s32 frame;          /* +0x08: last frame drawn, -1 if none */
    THPPlayer *player;  /* +0x0C */
    u8 *buffer;         /* +0x10: the player's work memory, sized by THPPlayerCalcNeedMemory */
    BOOL onMemory;      /* +0x14: OpenMovie's onMemory */
    s32 unk18;          /* +0x18 */
    s32 x;              /* +0x1C */
    s32 y;              /* +0x20 */
    s32 width;          /* +0x24 */
    s32 height;         /* +0x28 */
} Movie;

void SetMovieDrawRect(Movie *movie, s32 x, s32 y, s32 width, s32 height);
void MovieDrawDone(Movie *movie);
void DrawMovieFrame(Movie *movie);
/* `movie`'s state, as the callers polling it read it. */
static inline MovieState GetMovieState(Movie *movie) {
    return movie->state;
}

void UpdateMovieState(Movie *movie, f32 dt);
void CloseMovie(Movie *movie);
void PlayMovie(Movie *movie);
/* Opens the movie file `desc` names (closing any movie still open),
 * allocates the player's work memory and prepares playback from frame 0 on
 * a randomly chosen audio track, leaving the movie MOVIE_PREPARED. */
BOOL OpenMovie(Movie *movie, char **path, BOOL onMemory, BOOL loop);

/* The movie files, by movie index. */
extern char *g_moviePaths[32];
/* Closes the movie, quits its player and frees it. */
void DestroyMovie(Movie *movie);
Movie *CreateMovie(void);

#endif

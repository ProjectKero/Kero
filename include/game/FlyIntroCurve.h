#include "game/CameraMatrices.h"
#include "game/CurveChannel.h"
#include "game/CurveKey.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include <dolphin/types.h>
/* The camera fly-over of a level's intro curve, shared by the Champion, Stroke Play and Attract
 * modes. Each of those files included its own copy at this point; it is a header with a file-local
 * function so that every mode's object keeps its own copy at the same place in its code, and so
 * is included where the function is first needed, not at the top of the file.
 * Needs the level, curve and matrix headers the including file already has. */

/* Puts the camera at frame 30 * phaseTime of the level's intro curve
 * (introCurve); nonzero once that frame is past the curve's last key. */
static s32 FlyIntroCurve(LevelData *level, SceneView *view) {
    s32 *table;
    CurveChannel channel;
    f32 out[6];
    Mtx44 mtx;
    f32 frame;

    table = level->introCurve;
    frame = level->phaseTime;
    frame = 30.0f * frame;

    /* table: a word count (11 words per key), then the keys:
     * position, then Z/X/Y rotation */
    channel.keyCount = (u32) (s16) *table / 11;
    channel.keys = (CurveKey *) (table + 1);
    channel.lastFrame = channel.keys[channel.keyCount - 1].frame;

    EvaluateCurveChannel(&channel, 6, out, frame);

    view->camera.eye.x = out[0];
    view->camera.eye.y = out[1];
    view->camera.eye.z = out[2];

    RotZXYToMtx44(mtx, out[3], out[4], out[5]);

    view->camera.right = *(Vec *) mtx[0];
    view->camera.up = *(Vec *) mtx[1];
    view->camera.forward = *(Vec *) mtx[2];
    return (s32) frame > channel.lastFrame;
}

#ifndef _GAME_STARTSCENEVIEWOVERHEAD
#define _GAME_STARTSCENEVIEWOVERHEAD

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct SceneView;

void StartSceneViewOverhead(struct SceneView *view, Vec *pos, Vec *heading, f32 height);

#endif

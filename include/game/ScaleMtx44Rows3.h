#ifndef GAME_SCALEMTX44ROWS3_H
#define GAME_SCALEMTX44ROWS3_H

#include <dolphin/types.h>

void ScaleMtx44Rows3(void *outMtx, void *scale);
void ScaleMtx44ByAxisVec(void *outMtx, void *invScale);

#endif

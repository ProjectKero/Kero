#ifndef GAME_FREETYPE3ACTOREXTRADATARESOURCES_H
#define GAME_FREETYPE3ACTOREXTRADATARESOURCES_H

#include <dolphin/types.h>

struct Actor;

void FreeCodedActorExtraDataResources(struct Actor *node);
void AllocSpawnRangesFromTemplate(void *node, void *tmpl);

#endif

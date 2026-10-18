#ifndef GAME_FREETYPE3ACTOREXTRADATARESOURCES_H
#define GAME_FREETYPE3ACTOREXTRADATARESOURCES_H

#include <dolphin/types.h>

struct SpawnRangeTemplate;

struct Actor;

void FreeCodedActorExtraDataResources(struct Actor *node);
void AllocSpawnRangesFromTemplate(void *node, struct SpawnRangeTemplate *tmpl);

#endif

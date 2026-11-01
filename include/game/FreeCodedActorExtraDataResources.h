#ifndef GAME_FREECODEDACTOREXTRADATARESOURCES_H
#define GAME_FREECODEDACTOREXTRADATARESOURCES_H

#include <dolphin/types.h>

struct SpawnRangeTemplate;

struct Actor;

void FreeCodedActorExtraDataResources(struct Actor *node);
void AllocSpawnRangesFromTemplate(struct Actor *node, struct SpawnRangeTemplate *tmpl);

#endif

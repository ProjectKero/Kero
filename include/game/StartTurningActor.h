#ifndef GAME_STARTTURNINGACTOR_H
#define GAME_STARTTURNINGACTOR_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/Scene.h"

/* Puts `node` back to the orientation and position it saved, starts it
 * turning (state 1) and plays its sound. Does nothing for NULL. */
void StartTurningActor(CollisionNode *node);

/* Puts `node` back to the orientation and position it saved and stops its
 * turn (mode 0). Does nothing for NULL. */
void ResetTurningActor(CollisionNode *node);

/* Gives `node` the extra data of a turning node (code 0x32) and saves its
 * orientation and position in it, then resets it to them. */
void InitTurningActor(CollisionNode *node);

/* The per-frame update of a turning node: while turning, the saved
 * orientation is rotated by an eased quarter turn over two seconds; at the
 * end it stops (state 2) and plays another sound. */
void UpdateTurningActor(Scene *scene, CollisionNode *node);

#endif

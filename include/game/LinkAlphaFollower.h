#ifndef GAME_LINKALPHAFOLLOWER_H
#define GAME_LINKALPHAFOLLOWER_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* Makes `follower` a follower of `owner`: it takes the owner's position and is
 * drawn with the owner's alpha (ApplyOwnerAlphaToDrawList), and the owner keeps
 * it at +0xC0 of its extra data. A follower with no extra data gets it
 * (code 0x3F). Does nothing if either is NULL. */
void LinkAlphaFollower(CollisionNode *owner, CollisionNode *follower);

#endif

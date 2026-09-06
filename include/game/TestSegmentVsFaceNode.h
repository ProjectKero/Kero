#ifndef _GAME_TESTSEGMENTVSFACENODE
#define _GAME_TESTSEGMENTVSFACENODE

#include <dolphin/types.h>

/* Tests a segment vs a CollisionNode's own face/polygon shape-record
 * list - see game/TestSegmentVsFaceNode.c's own doc comment. */
s32 TestSegmentVsFaceNode(void *record, void *node, void *entry);

#endif

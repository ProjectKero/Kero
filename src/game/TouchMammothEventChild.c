#include <dolphin/types.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/TouchMammothEventChild.h"
#include "game/MammothEvent.h"
#include <dolphin/mtx.h>

/**
 * @note Address: 0x8003E3D4
 * @note Size: 0x68
 *
 * Called like DispatchActorHit, with the node a mover hit, the mover and the
 * mover's position; only the node is read. Finds the node's first child of
 * type ACTOR_TYPE_ANIM_BLEND and, when that child is a Mammoth event (subtype
 * 0xA), marks it touched and returns 1. Otherwise returns 0. `target` is
 * not null-checked.
 */
s32 TouchMammothEventChild(Actor *target, Actor *mover, Vec *moverPos) {
    Actor *node = target->child;
    while (node != NULL) {
        if (node->type == ACTOR_TYPE_ANIM_BLEND) {
            break;
        }
        node = node->next;
    }
    if (node == NULL) {
        return 0;
    }
    switch (node->subtype) {
    case 0xA:
        return MarkMammothEventTouched(node);
    }

    return 0;
}

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/GameState.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/Scene.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/fn_80036C98.h"
#include "game/fn_80134C74.h"

extern const f32 lbl_8029D088;
extern const f32 lbl_8029D09C;
extern const f32 lbl_8029D0A4;
extern const f32 lbl_8029D128;
extern const f32 lbl_8029D12C;
extern const f32 lbl_8029D130;
extern const f32 lbl_8029D134;
extern const f32 lbl_8029D138;
extern const f32 lbl_8029D13C;

/**
 * @note Address: 0x80036C98
 * @note Size: 0x164
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_80036E50, a state entry of the actor whose extraData holds
 * a pair of linked actors (+0x80, +0x84): raises the level's player by a
 * fixed amount above `actor`, starts the actor's event 0xD from the index
 * in extraData+0xA8, moves the 0x40 flag from the first linked actor to
 * `actor`, releases the second and queues eight history entries on it (the
 * time values are constants, the ids come from extraData+0x8C..0xA2),
 * zeroes its +0xC8 word and sets its short field 0x28 to 1. Real struct
 * names are unconfirmed - kept as raw offsets, like the neighbouring
 * functions. The leading parameter is dead (as in fn_80036E50).
 */
void fn_80036C98(s32 unused, Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;
    Actor *player;
    Actor *first;
    u8 *secondExtra;
    Actor *second;

    player = *(Actor **) ((u8 *) g_levelData + 0x294);
    player->pos.y = lbl_8029D128 + actor->pos.y;
    extra[0x1C] = 0x10;
    *(f32 *) (extra + 0x3C) = lbl_8029D12C;
    fn_80134C74(g_scene->eventRecords, *(s32 *) (extra + 0xA8), actor, (void *) 0xD);
    first = *(Actor **) (extra + 0x80);
    second = *(Actor **) (extra + 0x84);
    secondExtra = (u8 *) second->extraData;
    first->flags &= ~0x40;
    actor->flags |= 0x40;
    fn_8002F588(second);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x8C), 3, lbl_8029D130);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x9E), 3, lbl_8029D0A4);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x9E), 3, lbl_8029D134);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA0), 3, lbl_8029D0A4);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA2), 3, lbl_8029D138);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA0), 3, lbl_8029D13C);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA0), 3, lbl_8029D09C);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x8C), 3, lbl_8029D088);
    *(s32 *) (secondExtra + 0xC8) = 0;
    SetActorExtraDataShortField0x28(second, 1);
}

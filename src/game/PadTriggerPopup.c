#include <dolphin/types.h>
#include <string.h>
#include "game/PadTriggerPopup.h"
#include "game/GameHeap.h"
#include "game/GameState.h"
#include "game/ResourceSlotTable.h"
#include "game/PlayUISound.h"
#include "game/TextureCacheEntry.h"

extern const f32 lbl_8029EDE0; /* 1.0f */
extern const f32 lbl_8029EDE4; /* 0.0f */
extern const f32 lbl_8029EDFC; /* 2.0f */

/* The popup draw functions, indexed by a record's kind: DrawPadTriggerPopup and
 * Nop_800BB8B4. */
extern void (*lbl_8029BDC0[2])(PadTriggerPopupRecord *record, s32 texture, f32 openness);

/**
 * @note Address: 0x800BC10C
 * @note Size: 0x3C
 *
 * Reports the confirmed item's id (or -1 if cancelled) once the popup has
 * been answered and isn't closing.
 */
BOOL GetPadTriggerPopupResult(PadTriggerPopupRecord *record, s32 *result) {
    u16 flags;

    if (record != NULL) {
        flags = record->flags;
        if (flags & 2) {
            return FALSE;
        }
        if (flags & 0x8000) {
            *result = record->result;
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x800BC148
 * @note Size: 0x10
 */
void SetPadTriggerPopupSlidePos(PadTriggerPopupRecord *record, s16 x, s16 y, s16 z) {
    record->slidePos.x = x;
    record->slidePos.y = y;
    record->slidePos.z = z;
}

/**
 * @note Address: 0x800BC158
 * @note Size: 0x10
 */
void SetPadTriggerPopupPos(PadTriggerPopupRecord *record, s16 x, s16 y, s16 z) {
    record->pos.x = x;
    record->pos.y = y;
    record->pos.z = z;
}

/**
 * @note Address: 0x800BC168
 * @note Size: 0x2E8
 *
 * One frame of a popup: opens or closes it (clearing the opening bits once
 * fully open, and setting flags bit 0x10 once fully closed), then, once it
 * is fully open and unanswered, moves the highlight to the next or
 * previous enabled item and handles cancel (0x200, if cancellable) and
 * confirm (0x100), playing the matching UI sound. Input is only taken
 * while neither flags bit 0x8000 (answered) nor 0x1000 is set; retail's
 * `beq; b` there is a switch on those bits.
 */
void UpdatePadTriggerPopupRecord(PadTriggerPopupRecord *record, s32 buttons, f32 dt) {
    s32 sound;
    u16 flags;
    u8 count;
    PadTriggerPopupItem *entry;
    s32 index;
    s32 i;

    sound = -1;
    flags = record->flags;
    if (flags & 5) {
        record->openness = (lbl_8029EDFC * (record->openRate * dt)) + record->openness;
        if (record->openness >= lbl_8029EDE0) {
            record->flags &= ~5;
            record->openness = lbl_8029EDE0;
        }
    } else if (flags & 0xA) {
        record->openness = record->openness - (lbl_8029EDFC * (record->openRate * dt));
        if (record->openness < lbl_8029EDE4) {
            record->flags &= ~0xA;
            record->flags |= 0x10;
            record->openness = lbl_8029EDE4;
        }
    }

    record->elapsed += dt;

    if (record->flags2 & 8) {
        if (record->callback(record, 2, buttons) != 0) {
            return;
        }
    }

    {
        count = record->itemCount;
        entry = record->items;
        index = 0;
        for (i = count; i > 0; i--) {
            if (entry->flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                break;
            }
            entry++;
            index++;
        }

        if (index < record->itemCount && !(record->openness < lbl_8029EDE0)) {
            switch (record->flags & 0x9000) {
            case 0:
                if (buttons & 0x220004) {
                    s32 next = index + 1;

                    while (next < record->itemCount
                           && (record->items[next].flags & (PAD_TRIGGER_POPUP_ITEM_DISABLED | PAD_TRIGGER_POPUP_ITEM_HIDDEN))) {
                        next++;
                    }
                    if (next < record->itemCount) {
                        sound = 0x177;
                        entry->flags &= ~PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
                        record->items[next].flags |= PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
                    }
                } else if (buttons & 0x110008) {
                    s32 prev = index - 1;

                    while (prev >= 0
                           && (record->items[prev].flags & (PAD_TRIGGER_POPUP_ITEM_DISABLED | PAD_TRIGGER_POPUP_ITEM_HIDDEN))) {
                        prev--;
                    }
                    if (prev >= 0) {
                        sound = 0x177;
                        entry->flags &= ~PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
                        record->items[prev].flags |= PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
                    }
                }

                if (buttons & 0x200) {
                    if (record->flags & 0x2000) {
                        sound = 0x17B;
                        record->result = -1;
                        record->flags |= 0x8000;
                    }
                } else if (buttons & 0x100) {
                    u8 c2 = record->itemCount;
                    PadTriggerPopupItem *e2 = record->items;

                    for (i = c2; i > 0; i--) {
                        if (e2->flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                            break;
                        }
                        e2++;
                    }
                    sound = 0x178;
                    record->result = e2->id;
                    record->flags |= 0x8000;
                }

                if ((record->flags & 0xC000) == 0xC000) {
                    record->flags |= 2;
                }

                if (sound >= 0) {
                    PlayUISound(sound);
                }
                break;
            }
        }
    }
}

/* Counts the items without PAD_TRIGGER_POPUP_ITEM_HIDDEN. */
static inline s32 CountVisibleItems(PadTriggerPopupRecord *record) {
    s32 visibleCount = 0;
    s32 i;

    for (i = 0; i < record->itemCount; i++) {
        if (!(record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            visibleCount++;
        }
    }
    return visibleCount;
}

/**
 * @note Address: 0x800BC450
 * @note Size: 0xEC
 *
 * Changes item `index`'s flags: 0x20000000 clears disabled and hidden,
 * 0x80000000 clears 0x2, 0x40000000 clears highlighted, and the low bits
 * 0x1/0x2/0x4/0x8 set the same item flags. Recounts visibleCount. Returns
 * FALSE if `index` is out of range.
 */
BOOL SetPadTriggerPopupItemFlags(PadTriggerPopupRecord *record, s32 index, u32 flagBits) {
    s32 count = record->itemCount;
    PadTriggerPopupItem *item;

    if (index < count) {
        item = &record->items[index];

        if (flagBits & 0x20000000) {
            item->flags &= ~(PAD_TRIGGER_POPUP_ITEM_DISABLED | PAD_TRIGGER_POPUP_ITEM_HIDDEN);
        }
        if (flagBits & 0x00000001) {
            item->flags |= PAD_TRIGGER_POPUP_ITEM_DISABLED;
        }
        if (flagBits & 0x00000002) {
            item->flags |= 0x02;
        }
        if (flagBits & 0x00000004) {
            item->flags |= PAD_TRIGGER_POPUP_ITEM_HIDDEN;
        }
        if (flagBits & 0x80000000) {
            item->flags &= ~0x02;
        }
        if (flagBits & 0x00000008) {
            item->flags |= PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
        }
        if (flagBits & 0x40000000) {
            item->flags &= ~PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
        }

        record->visibleCount = CountVisibleItems(record);

        return TRUE;
    }

    return FALSE;
}

/**
 * @note Address: 0x800BC53C
 * @note Size: 0x60
 *
 * Appends an item and returns its index, or -1 when all 16 are in use.
 */
s32 AddPadTriggerPopupItem(PadTriggerPopupRecord *record, s32 id, char *text, s32 flags) {
    u32 count = record->itemCount;
    PadTriggerPopupItem *item;

    if (count < 16) {
        item = &record->items[count];
        record->itemCount = count + 1;

        item->id = id;
        item->text = text;
        item->flags = flags;
        item->unk0 = 0;

        if (!(item->flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            record->visibleCount++;
        }

        return record->itemCount - 1;
    }

    return -1;
}

/**
 * @note Address: 0x800BC59C
 * @note Size: 0x7C
 *
 * Installs the popup's callback. With flags2 0x2, `data` becomes a fresh
 * zeroed `dataSize`-byte buffer the popup owns; otherwise `dataSize` is
 * stored as the data pointer itself.
 */
void InitPadTriggerPopupRecord(PadTriggerPopupRecord *record, PadTriggerPopupCallback callback, s32 flags2, s32 dataSize) {
    record->callback = callback;
    record->flags2 = flags2;

    if (flags2 & 2) {
        record->data = GameHeapAlloc(dataSize);
        if (record->data != NULL) {
            memset(record->data, 0, dataSize);
            record->flags2 |= 1;
        }
    } else {
        record->data = (void *) dataSize;
    }
}

/**
 * @note Address: 0x800BC618
 * @note Size: 0xB8
 *
 * Frees the popup's manager slot unless it is closing, then releases its
 * data: the callback's op 1 (flags2 0x4) and a heap free if owned.
 */
void ReleasePadTriggerPopupRecord(PadTriggerPopupRecord *record) {
    if (!(record->flags & 2)) {
        s32 index = record - g_padTriggerPopupManager->records;

        g_padTriggerPopupManager->activeMask &= ~(1 << index);

        if (record->data != NULL) {
            if (record->flags2 & 4) {
                record->callback(record, 1, 0);
            }
            if (record->flags2 & 1) {
                GameHeapFree(record->data);
            }
            record->flags2 = 0;
            record->data = NULL;
        }
    }
}

/**
 * @note Address: 0x800BC6D0
 * @note Size: 0x11C
 *
 * Claims a free popup record and sets its defaults: closed, opening at
 * rate 2, default colors, and the shared resource slot 0. Returns NULL
 * when the manager doesn't exist yet or every record is in use.
 */
PadTriggerPopupRecord *AllocPadTriggerPopupRecord(void) {
    PadTriggerPopupManager *mgr = g_padTriggerPopupManager;

    if (mgr != NULL) {
        s32 i;

        for (i = 0; i < mgr->count; i++) {
            if (!(mgr->activeMask & (1 << i))) {
                mgr->activeMask |= 1 << i;
                memset(&mgr->records[i], 0, sizeof(PadTriggerPopupRecord));
                mgr->records[i].flags = 0x6001;
                mgr->records[i].itemColor = 0xC0A0A0FF;
                mgr->records[i].disabledColor = 0x808080FF;
                mgr->records[i].highlightColor = 0xFFFFFFFF;
                mgr->records[i].textColor = 0xFFFFFFFF;
                mgr->records[i].openness = lbl_8029EDE4;
                mgr->records[i].openRate = lbl_8029EDFC;
                if (g_gameStateIndex == GAME_STATE_STROKE_PLAY) {
                    mgr->records[i].lineHeight = 0x28;
                } else {
                    mgr->records[i].lineHeight = 0x20;
                }
                mgr->records[i].font = 0;
                mgr->records[i].resourceSlot = GetResourceSlot(0);
                return &mgr->records[i];
            }
        }
    }
    return NULL;
}

/**
 * @note Address: 0x800BC7EC
 * @note Size: 0xCC
 *
 * Releases every active popup's slot and data, whether or not it is
 * closing.
 */
void ReleaseAllPadTriggerPopupRecords(void) {
    PadTriggerPopupManager *mgr = g_padTriggerPopupManager;
    s32 i;

    if (mgr == NULL) {
        return;
    }

    for (i = 0; i < mgr->count; i++) {
        u32 bit = 1 << i;

        if (mgr->activeMask & bit) {
            mgr->activeMask &= ~bit;

            if (mgr->records[i].data != NULL) {
                if (mgr->records[i].flags2 & 4) {
                    mgr->records[i].callback(&mgr->records[i], 1, 0);
                }
                if (mgr->records[i].flags2 & 1) {
                    GameHeapFree(mgr->records[i].data);
                }
                mgr->records[i].flags2 = 0;
                mgr->records[i].data = NULL;
            }
        }
    }
}

/* `tex`'s text-texture binding, as BindTextTexture takes it. */
static inline s32 GetTextureCacheBoundIndex(TextureCacheEntry *tex) {
    return tex->boundIndex;
}

/**
 * @note Address: 0x800BC8B8
 * @note Size: 0xE0
 *
 * Draws every active popup, first loading its resource slot's texture if
 * that hasn't been done yet, with the kind's draw function unless flags2
 * 0x10 hands the draw to the callback and it reports it drew. Retail
 * reads the slot's texture even when the slot is NULL.
 *
 * The texture read goes through GetTextureCacheBoundIndex; retail's
 * register use shows the accessor (the texture shares the bit's register).
 */
void DrawActivePadTriggerPopupRecords(void) {
    PadTriggerPopupManager *mgr;

    if ((mgr = g_padTriggerPopupManager) != NULL) {
        s32 i = 0;
        s32 localMask = mgr->activeMask;

        while (localMask != 0) {
            s32 bit = 1 << i;

            if (localMask & bit) {
                TextureCacheEntry *slot = mgr->records[i].resourceSlot;
                s32 texture;

                if (slot != NULL && slot->handle == -1) {
                    LoadTextureCacheEntry(slot, 1, 0x430);
                }
                localMask &= ~bit;
                texture = GetTextureCacheBoundIndex(slot);
                if (!(mgr->records[i].flags2 & 0x10)
                    || mgr->records[i].callback(&mgr->records[i], 3, texture) == 0) {
                    lbl_8029BDC0[mgr->records[i].kind](&mgr->records[i], texture, mgr->records[i].openness);
                }
            }
            i++;
        }
    }
}

/**
 * @note Address: 0x800BC998
 * @note Size: 0xA0
 *
 * Runs one frame of every active popup and retires each one that has
 * finished closing (flags bit 0x10).
 */
void UpdateActivePadTriggerPopupRecords(s32 buttons, f32 dt) {
    PadTriggerPopupManager *mgr;

    if ((mgr = g_padTriggerPopupManager) != NULL) {
        s32 i;
        s32 mask = mgr->activeMask;

        for (i = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (mask & bit) {
                mask &= ~bit;
                UpdatePadTriggerPopupRecord(&mgr->records[i], buttons, dt);
                if (mgr->records[i].flags & 0x10) {
                    mgr->activeMask &= ~bit;
                }
            }
        }
    }
}

/* Releases every active record's slot and data. */
static inline void ReleasePopupManagerRecords(PadTriggerPopupManager *mgr) {
    if (mgr != NULL) {
        PadTriggerPopupRecord *record;
        s32 i;

        for (i = 0; i < mgr->count; i++) {
            u32 bit = 1 << i;

            if (mgr->activeMask & bit) {
                record = &mgr->records[i];

                mgr->activeMask &= ~bit;

                if (record->data != NULL) {
                    if (record->flags2 & 4) {
                        record->callback(record, 1, 0);
                    }
                    if (record->flags2 & 1) {
                        GameHeapFree(record->data);
                    }
                    record->flags2 = 0;
                    record->data = NULL;
                }
            }
        }
    }
}

/* Releases the manager and its records; the release re-reads the global. */
static inline void FreePopupManager(PadTriggerPopupManager *mgr) {
    if (mgr != NULL) {
        ReleasePopupManagerRecords(g_padTriggerPopupManager);
        GameHeapFree(mgr);
        g_padTriggerPopupManager = NULL;
    }
}

/**
 * @note Address: 0x800BCA38
 * @note Size: 0x10C
 *
 * Releases every popup and the old manager, then allocates a zeroed
 * manager for `count` records. Retail tests the old manager three times,
 * once per nesting level of the two inlined helpers.
 */
PadTriggerPopupManager *ResetPadTriggerRecordManager(s32 count) {
    PadTriggerPopupManager *mgr = g_padTriggerPopupManager;
    u32 size;

    if (mgr != NULL) {
        FreePopupManager(mgr);
    }

    size = count * sizeof(PadTriggerPopupRecord) + 4;
    mgr = GameHeapAlloc(size);
    if (mgr != NULL) {
        memset(mgr, 0, size);
        mgr->count = count;
        g_padTriggerPopupManager = mgr;
    }

    return mgr;
}

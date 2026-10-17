#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/TextLayout.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/PsVec.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/ResourceSlotTable.h"
#include "game/PlayUISound.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/DrawPadTriggerPopupNone.h"

PadTriggerPopupManager *g_padTriggerPopupManager;


/* The popup draw functions, indexed by a record's kind: DrawPadTriggerPopup and
 * DrawPadTriggerPopupNone. */
void (*g_padTriggerPopupDrawFns[2])(PadTriggerPopupRecord *record, s32 texture, f32 openness) = {
    DrawPadTriggerPopup,
    DrawPadTriggerPopupNone,
};

/* One row's frame quad, in `color`. */
PadTriggerPopupFrame g_padTriggerPopupFrames[1] = {
    { 256.0f, 32.0f, 0x0000, 0x3000, 0x4000, 0x4000 },
};

static inline void DrawPadTriggerPopupFrame(PadTriggerPopupFrame *frame, u32 color, f32 x, f32 y, f32 z) {
    u8 *colorBytes = (u8 *) &color;

    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrderChannel(0, 4);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u0, frame->v0);
    GXPosition3f32(x + frame->width, y, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u1, frame->v0);
    GXPosition3f32(x + frame->width, y + frame->height, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u1, frame->v1);
    GXPosition3f32(x, y + frame->height, z);
    GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
    GXTexCoord2s16(frame->u0, frame->v1);
    GXEnd();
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

/* `tex`'s text-texture binding, as BindTexture takes it. */
static inline s32 GetTextureCacheBoundIndex(TextureCacheEntry *tex) {
    return tex->boundIndex;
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
                    if (record->flags2 & PAD_TRIGGER_POPUP_CALL_RELEASE) {
                        record->callback(record, 1, 0);
                    }
                    if (record->flags2 & PAD_TRIGGER_POPUP_OWNS_DATA) {
                        Z_Free(record->data);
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
        Z_Free(mgr);
        g_padTriggerPopupManager = NULL;
    }
}

/**
 * @note Address: 0x800BCA38
 * @note Size: 0x10C
 * @note Match: 100%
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
    mgr = Z_Malloc(size);
    if (mgr != NULL) {
        memset(mgr, 0, size);
        mgr->count = count;
        g_padTriggerPopupManager = mgr;
    }

    return mgr;
}

/**
 * @note Address: 0x800BC998
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Runs one frame of every active popup and retires each one that has
 * finished closing (flags bit 0x10).
 *
 * `dt` comes first: retail's callers evaluate it before the buttons (the
 * registers are the same in either order).
 */
void UpdateActivePadTriggerPopupRecords(f32 dt, s32 buttons) {
    PadTriggerPopupManager *mgr;

    if ((mgr = g_padTriggerPopupManager) != NULL) {
        s32 i;
        s32 mask = mgr->activeMask;

        for (i = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (mask & bit) {
                mask &= ~bit;
                UpdatePadTriggerPopupRecord(&mgr->records[i], buttons, dt);
                if (mgr->records[i].flags & PAD_TRIGGER_POPUP_CLOSED) {
                    mgr->activeMask &= ~bit;
                }
            }
        }
    }
}

/**
 * @note Address: 0x800BC8B8
 * @note Size: 0xE0
 * @note Match: 100%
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
                if (!(mgr->records[i].flags2 & PAD_TRIGGER_POPUP_CALL_DRAW)
                    || mgr->records[i].callback(&mgr->records[i], 3, texture) == 0) {
                    g_padTriggerPopupDrawFns[mgr->records[i].kind](&mgr->records[i], texture, mgr->records[i].openness);
                }
            }
            i++;
        }
    }
}

/**
 * @note Address: 0x800BC7EC
 * @note Size: 0xCC
 * @note Match: 100%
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
                if (mgr->records[i].flags2 & PAD_TRIGGER_POPUP_CALL_RELEASE) {
                    mgr->records[i].callback(&mgr->records[i], 1, 0);
                }
                if (mgr->records[i].flags2 & PAD_TRIGGER_POPUP_OWNS_DATA) {
                    Z_Free(mgr->records[i].data);
                }
                mgr->records[i].flags2 = 0;
                mgr->records[i].data = NULL;
            }
        }
    }
}

/**
 * @note Address: 0x800BC6D0
 * @note Size: 0x11C
 * @note Match: 100%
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
                mgr->records[i].flags = PAD_TRIGGER_POPUP_CANCELLABLE | PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED | PAD_TRIGGER_POPUP_OPENING;
                mgr->records[i].itemColor = 0xC0A0A0FF;
                mgr->records[i].disabledColor = 0x808080FF;
                mgr->records[i].highlightColor = 0xFFFFFFFF;
                mgr->records[i].textColor = 0xFFFFFFFF;
                mgr->records[i].openness = 0.0f;
                mgr->records[i].openRate = 2.0f;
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
 * @note Address: 0x800BC618
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Frees the popup's manager slot unless it is closing, then releases its
 * data: the callback's op 1 (flags2 0x4) and a heap free if owned.
 */
void ReleasePadTriggerPopupRecord(PadTriggerPopupRecord *record) {
    if (!(record->flags & PAD_TRIGGER_POPUP_CLOSING)) {
        s32 index = record - g_padTriggerPopupManager->records;

        g_padTriggerPopupManager->activeMask &= ~(1 << index);

        if (record->data != NULL) {
            if (record->flags2 & PAD_TRIGGER_POPUP_CALL_RELEASE) {
                record->callback(record, 1, 0);
            }
            if (record->flags2 & PAD_TRIGGER_POPUP_OWNS_DATA) {
                Z_Free(record->data);
            }
            record->flags2 = 0;
            record->data = NULL;
        }
    }
}

/**
 * @note Address: 0x800BC59C
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Installs the popup's callback. With flags2 0x2, `data` becomes a fresh
 * zeroed `dataSize`-byte buffer the popup owns; otherwise `dataSize` is
 * stored as the data pointer itself.
 */
void InitPadTriggerPopupRecord(PadTriggerPopupRecord *record, PadTriggerPopupCallback callback, s32 flags2, s32 dataSize) {
    record->callback = callback;
    record->flags2 = flags2;

    if (flags2 & PAD_TRIGGER_POPUP_ALLOC_DATA) {
        record->data = Z_Malloc(dataSize);
        if (record->data != NULL) {
            memset(record->data, 0, dataSize);
            record->flags2 |= PAD_TRIGGER_POPUP_OWNS_DATA;
        }
    } else {
        record->data = (void *) dataSize;
    }
}

/**
 * @note Address: 0x800BC53C
 * @note Size: 0x60
 * @note Match: 100%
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
        item->unused = 0;

        if (!(item->flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            record->visibleCount++;
        }

        return record->itemCount - 1;
    }

    return -1;
}

/**
 * @note Address: 0x800BC450
 * @note Size: 0xEC
 * @note Match: 100%
 *
 * Changes item `index`'s flags. The low bits set the item flag of the same
 * value: 0x1 disabled, 0x4 hidden, 0x8 highlighted, and 0x2, which has no
 * name yet. 0x20000000 clears disabled and hidden, 0x40000000 clears
 * highlighted, 0x80000000 clears 0x2. Recounts visibleCount. Returns FALSE
 * if `index` is out of range.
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
 * @note Address: 0x800BC168
 * @note Size: 0x2E8
 * @note Match: 100%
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
    if (flags & (PAD_TRIGGER_POPUP_OPENING | PAD_TRIGGER_POPUP_SLIDE_OPENING)) {
        record->openness = (2.0f * (record->openRate * dt)) + record->openness;
        if (record->openness >= 1.0f) {
            record->flags &= ~(PAD_TRIGGER_POPUP_OPENING | PAD_TRIGGER_POPUP_SLIDE_OPENING);
            record->openness = 1.0f;
        }
    } else if (flags & (PAD_TRIGGER_POPUP_CLOSING | PAD_TRIGGER_POPUP_SLIDE_CLOSING)) {
        record->openness -= (2.0f * (record->openRate * dt));
        if (record->openness < 0.0f) {
            record->flags &= ~(PAD_TRIGGER_POPUP_CLOSING | PAD_TRIGGER_POPUP_SLIDE_CLOSING);
            record->flags |= PAD_TRIGGER_POPUP_CLOSED;
            record->openness = 0.0f;
        }
    }

    record->elapsed += dt;

    if (record->flags2 & PAD_TRIGGER_POPUP_CALL_INPUT) {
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

        if (index < record->itemCount && !(record->openness < 1.0f)) {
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
                    if (record->flags & PAD_TRIGGER_POPUP_CANCELLABLE) {
                        sound = 0x17B;  // FIXME: we know the sound names from the string data, we need to put them in an enum; I can help identify them as well
                        record->result = -1;
                        record->flags |= PAD_TRIGGER_POPUP_ANSWERED;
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
                    sound = 0x178; // FIXME: we know the sound names from the string data, we need to put them in an enum; I can help identify them as well
                    record->result = e2->id;
                    record->flags |= PAD_TRIGGER_POPUP_ANSWERED;
                }

                if ((record->flags & (PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED | PAD_TRIGGER_POPUP_ANSWERED)) == (PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED | PAD_TRIGGER_POPUP_ANSWERED)) {
                    record->flags |= PAD_TRIGGER_POPUP_CLOSING;
                }

                if (sound >= 0) {
                    PlayUISound(sound);
                }
                break;
            }
        }
    }
}

/**
 * @note Address: 0x800BC158
 * @note Size: 0x10
 * @note Match: 100%
 */
void SetPadTriggerPopupPos(PadTriggerPopupRecord *record, s32 x, s32 y, s32 z) {
    record->pos.x = x;
    record->pos.y = y;
    record->pos.z = z;
}

/**
 * @note Address: 0x800BC148
 * @note Size: 0x10
 * @note Match: 100%
 */
void SetPadTriggerPopupSlidePos(PadTriggerPopupRecord *record, s32 x, s32 y, s32 z) {
    record->slidePos.x = x;
    record->slidePos.y = y;
    record->slidePos.z = z;
}

/**
 * @note Address: 0x800BC10C
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Reports the confirmed item's id (or -1 if cancelled) once the popup has
 * been answered and isn't closing.
 */
BOOL GetPadTriggerPopupResult(PadTriggerPopupRecord *record, s32 *result) {
    u16 flags;

    if (record != NULL) {
        flags = record->flags;
        if (flags & PAD_TRIGGER_POPUP_CLOSING) {
            return FALSE;
        }
        if (flags & PAD_TRIGGER_POPUP_ANSWERED) {
            *result = record->result;
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x800BBF04
 * @note Size: 0x208
 * @note Match: 100%
 *
 * The explicit-atlas sibling of game/Font.c's DrawGlyphQuads (called
 * by DrawTextGlyphs and DrawTextCenteredInBox above): the
 * same per-glyph POS3f32 + COLOR4u8 + TEXCOORD2s16 quad loop, advancing
 * `x` by each glyph's `advance`, but it binds `atlas`'s texture and sets up
 * its own slot/channel/TEV state first instead of relying on the caller.
 * The four color bytes are read straight out of `colorInt`'s stack slot.
 */
void DrawGlyphQuadsForAtlas(FontAtlasContext *atlas, DrawGlyphParams *params, s32 colorInt, GlyphMetric *glyphs, s32 count, f32 x, f32 y, f32 depth) {
    u8 *colorBytes = (u8 *) &colorInt;
    s32 i;

    BindTexture(atlas->textureId);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 8, 1);
    SetTevOrderChannel(0, 4);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;
        s16 uWidth = advance * params->atlasCellWidth;

        GXPosition3f32(x, y, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v);

        GXPosition3f32(x + advance, y, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + uWidth, v);

        GXPosition3f32(x + advance, y + params->cellHeight, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + uWidth, v + params->unkA);

        GXPosition3f32(x, y + params->cellHeight, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v + params->unkA);

        x += advance;
    }
    GXEnd();
}

/**
 * @note Address: 0x800BBE74
 * @note Size: 0x90
 * @note Match: 100%
 *
 * A float-coordinate sibling of DrawTextLine (game/Font.c): lays
 * out `text` via LayoutText, then delegates the actual glyph emission
 * to DrawGlyphQuadsForAtlas below. `styleId` is unused; every caller
 * passes 0x12.
 *
 * The floats come first, as for DrawText: retail's callers evaluate them
 * before the other arguments (the registers are the same in either order).
 */
void DrawTextGlyphs(f32 x, f32 y, f32 scale, u32 colorInt, char *text, s32 styleId) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count = LayoutText(text, glyphs, &params);

    if (count != 0) {
        DrawGlyphQuadsForAtlas(atlas, &params, colorInt, glyphs, count, x, y, scale);
    }
}

/**
 * @note Address: 0x800BBD58
 * @note Size: 0x11C
 * @note Match: 100%
 *
 * Draws `text` as one line centred in a `boxWidth` x `boxHeight` box whose
 * top-left corner is (`x`, `y`): lays it out with LayoutTextLine, then
 * emits it with DrawGlyphQuadsForAtlas. The horizontal offset is the
 * integer half of the spare width. `unused` is never read; the only caller
 * passes -1.
 */
void DrawTextCenteredInBox(u32 colorInt, f32 x, f32 y, f32 depth, char *text, s32 boxWidth, s32 boxHeight, s32 unused) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 width;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count = LayoutTextLine(text, glyphs, &params, &width);

    if (count != 0) {
        y += (boxHeight - params.cellHeight) / 2;
        x += (boxWidth - width) / 2;
        DrawGlyphQuadsForAtlas(atlas, &params, colorInt, glyphs, count, x, y, depth);
    }
}

/**
 * @note Address: 0x800BB8B8
 * @note Size: 0x4A0
 * @note Match: 100%
 *
 * The draw function of popup kind 0 (g_padTriggerPopupDrawFns): draws the record's items
 * as rows of its style's frame, `lineHeight` apart, with each item's text
 * centred in its row. While the popup opens (`openness` below 1) only as
 * many visible items as `openness` covers are drawn, the last one sliding
 * down into place; a sliding popup is drawn between `pos` and `slidePos`.
 * Rows use the disabled, highlighted or plain item colour.
 */
void DrawPadTriggerPopup(PadTriggerPopupRecord *record, s32 texture, f32 openness) {
    Vec pos;
    s32 i;
    u32 color;
    PadTriggerPopupFrame *frame;
    f32 step;
    f32 slide;
    f32 y;
    f32 z;
    s32 shown;

    if (record->flags & (PAD_TRIGGER_POPUP_SLIDE_OPENING | PAD_TRIGGER_POPUP_SLIDE_CLOSING)) {
        LerpS16Vec(&pos, &record->pos, &record->slidePos, openness);
    } else {
        S16VecToVec(&pos, &record->pos);
    }

    step = 1.0f / record->visibleCount;
    shown = openness * record->visibleCount + 1.0f;
    if (shown > record->visibleCount) {
        shown = record->visibleCount;
    }
    for (i = 0; i < record->itemCount; i++) {
        if (!(record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            if (--shown == 0) {
                break;
            }
        }
    }

    SetFontAtlas(record->font);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, 0);

    for (; i >= 0; i--) {
        if (openness >= 1.0f) {
            slide = 0.0f;
        } else {
            slide = openness - i * step;
            if (slide >= step) {
                slide = 0.0f;
            }
        }
        y = record->lineHeight * (i + slide) + pos.y;
        if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_DISABLED) {
            color = record->disabledColor;
        } else if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
            color = record->highlightColor;
        } else {
            color = record->itemColor;
        }
        z = i * step + pos.z;

        BindTexture(texture);
        DrawPadTriggerPopupFrame(&g_padTriggerPopupFrames[record->style], color, pos.x, y, z);

        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, record->textColor);
        frame = &g_padTriggerPopupFrames[record->style];
        DrawTextCenteredInBox(color, pos.x, y, pos.z, record->items[i].text, frame->width, frame->height, -1);
    }
}

#ifndef GAME_WIDGETRECORDS_H
#define GAME_WIDGETRECORDS_H

#include "game/WidgetRecord.h"
#include <dolphin/types.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/DrawWidgetGlyphQuad.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"

void DrawWidgetGlyphGrid(WidgetRecord *record, FontAtlasContext *atlas);

void DrawWidgetGlyphQuad(FontAtlasContext *atlas, GlyphQuadCursor *cursor, s16 u, s16 v);

void DrawWidgetBoxMesh(WidgetRecord *record);

void ClearWidgetRecordText(WidgetRecord *record);

void SetWidgetRecordFormattedText(WidgetRecord *record, char *text, WidgetFormatArg *args);

void SetWidgetRecordText(WidgetRecord *record, char *text);

void AdvanceMessageTypewriter(WidgetRecord *record, s32 flags, f32 dt);

void NewWidgetTextLine(WidgetRecord *record);

void SetWidgetRecordPivot(WidgetRecord *record, f32 pivotX, f32 pivotY);

void SetWidgetRecordPosition(WidgetRecord *record, s16 x, s16 y);

void SetWidgetRecordCellSize(WidgetRecord *record, s16 cellWidth, s16 cellHeight);

/* Installs `tickFn` with its flags2 and buffer2 (`buffer` bytes allocated when flags has 0x2). */
void SetWidgetRecordTick(WidgetRecord *record, s32 (*tickFn)(void *self, s32 mode, u32 dtBits), u32 flags,
                         s32 buffer);

void ToggleRecordFlagAndTeardown(WidgetRecord *record);

void FreeRecordHeapBuffers(WidgetRecord *record);

/* Real signature confirmed via ground-truth disasm - real return type is
 * a pointer (the new record), and all 4 params are read/used as full s32
 * (only `cols` is internally truncated, and only for one derived byte
 * field) - see game/AllocWidgetRecord.c's own doc comment. */
WidgetRecord *AllocWidgetRecord(s32 x, s32 y, s32 cols, s32 rows);

void FreeAllWidgetRecords(void);

void DrawActiveWidgetRecords(void);

void UpdateActiveWidgetRecords(s32 flags, f32 dt);

WidgetRecordManager *ResetResourceRecordManager(s32 count);

extern WidgetRecordManager *g_widgetRecordManager;

#endif

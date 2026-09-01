#ifndef _DOLPHIN_OS_OSFONT
#define _DOLPHIN_OS_OSFONT

#include <dolphin/types.h>

typedef struct OSFontHeader {
    /* 0x00 */ u16 fontType;
    /* 0x02 */ u16 firstChar;
    /* 0x04 */ u16 lastChar;
    /* 0x06 */ u16 invalChar;
    /* 0x08 */ u16 ascent;
    /* 0x0A */ u16 descent;
    /* 0x0C */ u16 width;
    /* 0x0E */ u16 leading;
    /* 0x10 */ u16 cellWidth;
    /* 0x12 */ u16 cellHeight;
    /* 0x14 */ u32 sheetSize;
    /* 0x18 */ u16 sheetFormat;
    /* 0x1A */ u16 sheetColumn;
    /* 0x1C */ u16 sheetRow;
    /* 0x1E */ u16 sheetWidth;
    /* 0x20 */ u16 sheetHeight;
    /* 0x22 */ u16 widthTable;
    /* 0x24 */ u32 sheetImage;
    /* 0x28 */ u32 sheetFullSize;
    /* 0x2C */ u8 c0;
    /* 0x2D */ u8 c1;
    /* 0x2E */ u8 c2;
    /* 0x2F */ u8 c3;
} OSFontHeader; /* size 0x30 */

#define OS_FONT_ENCODE_NULL (-1)
#define OS_FONT_ENCODE_ANSI (0)
#define OS_FONT_ENCODE_SJIS (1)

u16 OSGetFontEncode(void);
char* OSGetFontWidth(const char* string, s32* width);
BOOL OSInitFont(OSFontHeader* fontInfo);
char* OSGetFontTexture(const char* string, void** image, s32* x, s32* y, s32* width);
u32 OSLoadFont(OSFontHeader* fontInfo, void* temp);

#endif

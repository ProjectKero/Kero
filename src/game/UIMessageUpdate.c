#include <dolphin/types.h>
#include <dolphin/mtx/mtx44.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <string.h>
#include "game/game.h"
#include "game/UIMessageUpdate.h"

typedef struct MessageBoxState {
    u8 pad000[0x14E];
    u16 unk14E;
    u16 unk150;
    u8 pad152[0x194 - 0x152];
    s32 unk194;
    void* unk198;
    u32 unk19C;
    u32 unk1A0;
    u32 unk1A4;
    u8 unk1A5;
    u8 pad1A6[0x1A8 - 0x1A6];
    /* viewport rect fed to C_MTXOrtho as (top, top+height, left, left+width) -
     * see MaybeDrawMessageBoxBackground. */
    f32 viewportX;
    f32 viewportY;
    f32 viewportWidth;
    f32 viewportHeight;
    u8 pad1B8[0x1C8 - 0x1B8];
    s32 dirtyChannelMask;
    u8 pad1CC[0x1CD - 0x1CC];
    u8 unk1CD;
    u16 unk1CE;
    s32 unk1D0;
    u8 pad1D4[0x1D6 - 0x1D4];
    u8 unk1D6;
    u8 unk1D7;
} MessageBoxState;

typedef struct BoxDims {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 pad5[0xC - 0x5];
    s32 unkC;
} BoxDims;

static MessageBoxState g_messageBoxState;
static f32 lbl_8029FDF4;
static f32 g_orthoNear; /* also reused as a generic default value elsewhere - see MaybeSetMessageBoxTarget */
static f32 g_orthoFar;
static u8 lbl_8029C881;
static u8 lbl_8029C882;
extern Mtx44 lbl_8025EC40;

extern void fn_800DD48C(s32 a);
extern void MaybeSetChannelParams();  /* K&R-style: real call sites pass varying arg counts */
extern void MaybeSetChannelState(s32 chan, f32* colorPtr);
extern void GXClearGPMetric(void);
extern void fn_800ED920(s32 a);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
extern void fn_800EC8B8(u16 a, u16 b, u8 c, s32 d);
extern void fn_800ECA64(u16 a, u16 b);
extern void fn_800ECC9C(void);
extern void fn_800ECD68(s32* a, s32 b);
extern void fn_800ECFFC(s32 a, s32 b);
extern void fn_800ED164(s32 a, s32 b);
extern void fn_800EF8B8(s32 a, u8 b, u8 c);
extern void GXSetColorUpdate(u8 updateEnable);
extern void GXSetAlphaUpdate(u8 updateEnable);
extern s32 fn_800EF9F4(u8 a);

s32 MaybeSetRenderOption(s32 arg0, u32 arg1) {
    u32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5;
    s32 temp_r5_2;

    sp8 = arg1;
    if (arg0 != 0x3C) {
        if (arg0 < 0x3C) {
            switch (arg0) {
            case 7:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6B9))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6B9))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 1);
                }
                break;
            case 14:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6BA))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6BA))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 1);
                }
                break;
            case 23:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6BC))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6BC))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 1);
                }
                break;
            case 15:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6BE))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6BE))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 2);
                }
                break;
            case 24:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C2))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6C2))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 2);
                }
                break;
            case 25:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C0))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6C0))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 2);
                }
                break;
            case 22:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x1164))) == 1) {
                    switch ((s32) arg1) {
                    case 1:
                        sp8 = 2;
                        break;
                    case 2:
                        sp8 = 1;
                        break;
                    }
                }
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6B4))) != sp8) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6B4))) = (u8) sp8;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x80000);
                }
                break;
            case 27:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C4))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6C4))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 4);
                }
                break;
            case 19:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C7))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6C7))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 4);
                }
                break;
            case 20:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C8))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6C8))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 4);
                }
                break;
            case 26:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6E2))) != arg1) {
                    fn_800EF9F4((u8) arg1);
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6E2))) = (u8) sp8;
                }
                break;
            case 29:
                (*(s8*)((s8*)(&g_messageBoxState) + (0x6B7))) = (s8) arg1;
                break;
            case 48:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6CB))) != sp8) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6CB))) = (u8) sp8;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x100);
                }
                break;
            case 34:
                if ((u32) (*(u32*)((s8*)(&g_messageBoxState) + (0x6DC))) != arg1) {
                    (*(u32*)((s8*)(&g_messageBoxState) + (0x6DC))) = arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x100);
                }
                break;
            case 36:
                temp_f1 = (f32)(sp8);
                if ((*(f32*)((s8*)(&g_messageBoxState) + (0x6CC))) != temp_f1) {
                    (*(f32*)((s8*)(&g_messageBoxState) + (0x6CC))) = temp_f1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x100);
                }
                break;
            case 37:
                temp_f1_2 = (f32)(sp8);
                if ((*(f32*)((s8*)(&g_messageBoxState) + (0x6D0))) != temp_f1_2) {
                    (*(f32*)((s8*)(&g_messageBoxState) + (0x6D0))) = temp_f1_2;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x100);
                }
                break;
            case 47:
                if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6BB))) != arg1) {
                    (*(u8*)((s8*)(&g_messageBoxState) + (0x6BB))) = (u8) arg1;
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x1C8))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x1C8))) | 4);
                    (*(f32*)((s8*)(&g_messageBoxState) + (0xE8))) = (f32) ((*(f32*)((s8*)(&g_messageBoxState) + (0x1C4))) + (f32) (u8) arg1);
                }
                break;
            }
        } else if (arg0 != 0xA8) {
            if (arg0 < 0xA8) {
                switch (arg0) {
                case 0x98:
                    break;
                case 0x89:
                    if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6B6))) != arg1) {
                        (*(u8*)((s8*)(&g_messageBoxState) + (0x6B6))) = (u8) arg1;
                        (*(u8*)((s8*)(&g_messageBoxState) + (0x1D6))) = (u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x1D5)));
                    }
                    break;
                case 0x8C:
                case 35:
                    if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6E0))) != sp8) {
                        (*(u8*)((s8*)(&g_messageBoxState) + (0x6E0))) = (u8) sp8;
                        (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x100);
                    }
                    break;
                case 0x8B:
                    if ((u32) (*(u32*)((s8*)(&g_messageBoxState) + (0x6AC))) != arg1) {
                        (*(u32*)((s8*)(&g_messageBoxState) + (0x6AC))) = arg1;
                    }
                    break;
                case 0x88:
                    if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6B5))) != arg1) {
                        (*(u8*)((s8*)(&g_messageBoxState) + (0x6B5))) = (u8) arg1;
                        (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x40000);
                    }
                    break;
                }
            } else if (arg0 != 0x103) {
                if (arg0 < 0x103) {
                    switch (arg0) {
                    case 0x101:
                        if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C3))) != arg1) {
                            (*(u8*)((s8*)(&g_messageBoxState) + (0x6C3))) = (u8) arg1;
                            (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 2);
                        }
                        break;
                    default:
                        if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C1))) != arg1) {
                            (*(u8*)((s8*)(&g_messageBoxState) + (0x6C1))) = (u8) arg1;
                            (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 2);
                        }
                        break;
                    case 0x100:
                        if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6BF))) != arg1) {
                            (*(u8*)((s8*)(&g_messageBoxState) + (0x6BF))) = (u8) arg1;
                            (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 2);
                        }
                        break;
                    case 0xAB:
                        if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6C5))) != arg1) {
                            if ((u8) arg1 == 2) {
                                (*(u8*)((s8*)(&g_messageBoxState) + (0x6C5))) = 2U;
                                (*(u8*)((s8*)(&g_messageBoxState) + (0x6C6))) = (u8) (arg1 >> 8U);
                            } else {
                                (*(u8*)((s8*)(&g_messageBoxState) + (0x6C5))) = (u8) arg1;
                            }
                            (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 4);
                        }
                        break;
                    }
                } else if (arg0 != 0x10A) {
                    if (arg0 < 0x10A) {
                        if (arg0 != 0x108) {
                            if (arg0 < 0x108) {
                                temp_r5 = arg0 - 0x104;
                                temp_r3 = (temp_r5 * 4) + 0xAF4;
                                if ((u32) (*(u32*)((s8*)(&g_messageBoxState) + (temp_r3))) != arg1) {
                                    (*(u32*)((s8*)(&g_messageBoxState) + (temp_r3))) = arg1;
                                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | (0x200 << temp_r5));
                                }
                            } else {
                                temp_f1_3 = (f32)(sp8);
                                if ((*(f32*)((s8*)(&g_messageBoxState) + (0x6D8))) != temp_f1_3) {
                                    (*(f32*)((s8*)(&g_messageBoxState) + (0x6D8))) = temp_f1_3;
                                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x100);
                                }
                            }
                        } else {
                            temp_f1_4 = (f32)(sp8);
                            if ((*(f32*)((s8*)(&g_messageBoxState) + (0x6D4))) != temp_f1_4) {
                                (*(f32*)((s8*)(&g_messageBoxState) + (0x6D4))) = temp_f1_4;
                                (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x100);
                            }
                        }
                    } else if (arg0 < 0x10F) {
                        temp_r5_2 = arg0 - 0x10B;
                        temp_r3_2 = (temp_r5_2 * 4) + 0xB04;
                        if ((u32) (*(u32*)((s8*)(&g_messageBoxState) + (temp_r3_2))) != arg1) {
                            (*(u32*)((s8*)(&g_messageBoxState) + (temp_r3_2))) = arg1;
                            (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | (0x2000 << temp_r5_2));
                        }
                    }
                } else if (((s16) (*(s16*)((s8*)(&g_messageBoxState) + (0x1C0))) != (s16) arg1) || ((s16) (*(s16*)((s8*)(&g_messageBoxState) + (0x1C2))) != (s16) ((s32) arg1 >> 0x10))) {
                    (*(s16*)((s8*)(&g_messageBoxState) + (0x1C0))) = (s16) arg1;
                    (*(s16*)((s8*)(&g_messageBoxState) + (0x1C2))) = (s16) ((s32) sp8 >> 0x10);
                    (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x20000);
                }
            } else if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6BD))) != arg1) {
                (*(u8*)((s8*)(&g_messageBoxState) + (0x6BD))) = (u8) arg1;
                (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 8);
            }
        } else if ((u8) (*(u8*)((s8*)(&g_messageBoxState) + (0x6E1))) != arg1) {
            temp_r30 = (*(u8*)((s8*)(&g_messageBoxState) + (0x6E1))) ^ arg1;
            if (temp_r30 & 7) {
                GXSetColorUpdate((arg1 & 7) != 0);
            }
            if (temp_r30 & 8) {
                GXSetAlphaUpdate((sp8 >> 3U) & 1);
            }
            (*(u8*)((s8*)(&g_messageBoxState) + (0x6E1))) = (u8) sp8;
        }
    } else if ((u32) (*(u32*)((s8*)(&g_messageBoxState) + (0xAF4))) != arg1) {
        (*(u32*)((s8*)(&g_messageBoxState) + (0xAF4))) = arg1;
        (*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) = (s32) ((*(s32*)((s8*)(&g_messageBoxState) + (0x6B0))) | 0x200);
    }
    return 0;
}

void MaybeSetMessageBoxTarget(u32 a, f32 b, s32 c) {
    u32 scaled = (u32) (lbl_8029FDF4 * b);
    if (g_messageBoxState.unk1CD != a || g_messageBoxState.unk19C != (u32) c || g_messageBoxState.unk1A0 != scaled) {
        g_messageBoxState.unk1CD = (u8) (a | 0x80);
        g_messageBoxState.unk19C = (u32) c;
        g_messageBoxState.unk1A0 = scaled;
    }
}

void MaybeResetMessageBoxWindows(void) {
    u8* base = (u8*) &g_messageBoxState;
    s32 i;

    if ((s8) lbl_8029C881 != 0) {
        GXSetDrawSync(0xFEEB);
        GXClearGPMetric();
    }
    g_messageBoxState.dirtyChannelMask |= 0x20;
    g_messageBoxState.unk1D6 = 0;
    g_messageBoxState.unk1D7 = 0xFF;
    *(f32*) (base + 0x1160) = g_orthoNear;
    *(u8*) (base + 0x6BB) = 0;
    *(u8*) (base + 0x6E3) = 0;
    *(u8*) (base + 0x6E6) = 0xFF;
    *(u8*) (base + 0x6E5) = 0xFF;
    g_messageBoxState.unk1CE = 0xFFFF;
    g_messageBoxState.unk1D0 = 0;
    if (*(s32*) (base + 0x1164) != 0) {
        MaybeSetRenderOption(0x16, *(u8*) (base + 0x6B4));
        *(s32*) (base + 0x1164) = 0;
    }
    MaybeSetRenderOption(7, 1);
    MaybeSetRenderOption(0xE, 1);
    MaybeSetRenderOption(0x17, 3);
    MaybeSetRenderOption(0x16, 2);
    MaybeSetRenderOption(0x1B, 0);
    MaybeSetRenderOption(0xF, 0);
    MaybeSetRenderOption(0x100, 0);
    MaybeSetRenderOption(0x102, 7);
    MaybeSetRenderOption(0x101, 0);
    MaybeSetRenderOption(0x103, 1);
    MaybeSetChannelParams(0, 0x7F, 0, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(1, 0x7F, 0, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(2, 0x7F, 0, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(3, 0x7F, 0, 0, 0, 0, 0, 0);

    for (i = 0; i < 0x10; i++) {
        u8* slot = base + i * 0x40;
        u8 flag;

        MaybeSetSlotOption(i, 1, 1);
        MaybeSetSlotOption(i, 4, 1);
        MaybeSetSlotOption(i, 0x1D, 0xC);
        MaybeSetSlotOption(i, 0x1E, 0x1C);

        flag = *(u8*) (slot + 0x70D);
        if (flag != 0) {
            *(u8*) (slot + 0x6F4 + 0x18) = flag;
            *(u8*) (slot + 0x6F4 + 0x19) = 0;
        }
    }

    *(u8*) (base + 0x1140) = 0xFF;
    *(u8*) (base + 0x1144) = 0xFF;
    *(u8*) (base + 0x1148) = 0xFF;
    *(u8*) (base + 0x114C) = 0xFF;
    *(u8*) (base + 0x1041) = 0;
    *(u8*) (base + 0x1042) = 0;
    memset(base + 0x1044, 0, 0xFC);

    if (*(u8*) (base + 0x6EB) != 0) {
        for (i = 0; i < 0x10; i++) {
            if (*(u8*) (base + 0x6EB) & (1 << i)) {
                MaybeSetChannelState(i + 6, (f32*) lbl_8025EC40);
                MaybeSetChannelState(i + 0x10, (f32*) lbl_8025EC40);
            }
        }
        *(u8*) (base + 0x6EB) = 0;
    }
    *(s32*) (base + 0x6EC) = 0;
    fn_800ED920(0);
}

void MaybeDrawMessageBoxBackground(void) {
    Mtx44 box;

    MaybeSetChannelState(0, (f32*) lbl_8025EC40);
    MaybeSetChannelState(1, (f32*) lbl_8025EC40);
    MaybeSetRenderOption(0x89, 0);
    MaybeSetRenderOption(7, 0);
    MaybeSetChannelParams(0, 0x1F, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(2, 0x1F, 0, 0, 0, 0, 0);
    C_MTXOrtho(box, g_messageBoxState.viewportY, g_messageBoxState.viewportY + g_messageBoxState.viewportHeight,
               g_messageBoxState.viewportX, g_messageBoxState.viewportX + g_messageBoxState.viewportWidth, g_orthoNear, g_orthoFar);
    MaybeSetChannelState(2, (f32*) box);
}

void MaybeAdvanceMessageBoxFrame(void) {
    u8* base = (u8*) &g_messageBoxState;
    s32 next;

    fn_800DD48C(g_messageBoxState.unk194);
    if ((s8) lbl_8029C882 != 0) {
        VISetBlack(0);
        lbl_8029C882 = 0;
    }
    VIFlush();
    WaitForResetQueue();

    next = g_messageBoxState.unk1A5 + 1;
    if (next >= (s32) g_messageBoxState.unk1A4) {
        next = 0;
    }
    g_messageBoxState.unk194 = *(s32*) (base + 0x184 + next * 4);
    g_messageBoxState.unk1A5 = (u8) next;
}

void MaybeRestoreMessageBoxRenderState(void) {
    MaybeSetRenderOption(7, 1);
    MaybeSetRenderOption(0x89, 1);
}

void MaybeUpdateMessageBoxDisplay(void) {
    s32 sp8;
    BoxDims* box;

    if ((s8) lbl_8029C881 != 0) {
        return;
    }

    if (g_messageBoxState.unk1CD & 0x80) {
        g_messageBoxState.unk1CD &= 0x7F;
        sp8 = g_messageBoxState.unk19C;
        fn_800ECD68(&sp8, g_messageBoxState.unk1A0);
    }
    MaybeSetRenderOption(7, 1);
    MaybeSetRenderOption(0xE, (g_messageBoxState.unk1CD >> 1) & 1);

    {
        u8* base = (u8*) &g_messageBoxState;
        if (*(u8*) (base + 0x6B0) & 1) {
            if (*(u8*) (base + 0x6B9) == 0) {
                fn_800EF8B8(0, 7, *(u8*) (base + 0x6BA));
            } else {
                fn_800EF8B8(1, *(u8*) (base + 0x6BC), *(u8*) (base + 0x6BA));
            }
            *(u8*) (base + 0x6B0) &= 0xFE;
        }
    }

    fn_800ECA64(g_messageBoxState.unk14E, g_messageBoxState.unk150);
    fn_800ECC9C();

    box = (BoxDims*) g_messageBoxState.unk198;
    if (box != NULL) {
        GXSetTexCopySrc(0, 0, box->unk0, box->unk2);
        fn_800EC8B8(box->unk0, box->unk2, box->unk4, 0);
        fn_800ED164(box->unkC, g_messageBoxState.unk1CD != 0);
        return;
    }
    fn_800ECFFC(g_messageBoxState.unk194, g_messageBoxState.unk1CD != 0);
    GXDrawDone();
}

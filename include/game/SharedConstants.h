#ifndef _GAME_SHAREDCONSTANTS
#define _GAME_SHAREDCONSTANTS

#include <dolphin/types.h>

extern u8 kQuatNextAxis[3]; /* {1, 2, 0}: the axis after each, for matrix-to-quaternion */
extern f32 kFloatOne;
extern f32 kMathTwo; /* 2.0f, in the .sdata math table after kFloatOne */
extern const f32 kRsqrtNRCoeffs;   /* {3.0f, 0.5f}: one Newton-Raphson rsqrt step */
extern const f32 lbl_8029C898; /* 0.0f (.sbss, never written): a squared length of exactly this skips the rsqrt */
extern const f32 kHalf;
extern f32 kQuarter;
extern const f32 lbl_8029CAD4;
extern const f32 lbl_8029CAE4;
extern const f32 lbl_8029CB0C;
extern const f32 lbl_8029CFE0;
extern const f32 lbl_8029D010;
extern const f32 lbl_8029D014;
extern const f32 lbl_8029D858;
extern const f32 lbl_8029D85C;
/* stroke play's copies of attract mode's 0.5f and 0.1f (StrokePlayLevelState,
 * UpdateStrokePlayDialogPhase) */
/* stroke play's own 0.0f and 1.0f (StrokePlayLevelState, ApplyStrokePlayAimInput) */
/* stroke play power meter: the random target scale 0.05f * rand + 0.93f, the 0.02f stop margin and the
 * per-throw-kind level the meter auto-stops at when no pad is steering (UpdateStrokePlayPowerPhase) */
/* Champion mode's own constants (ChampionLevelState and its phases, ApplyChampionAimInput) */
/* segment/plane intersection tests (ClipSegmentAgainstAabbPlanes,
 * TestSphereVsOrientedBoxNode) */
extern const f32 kSegmentIntersectEpsilon;
extern const f32 kSegmentIntersectZero;
extern const f32 kSegmentIntersectOne;
extern const f32 lbl_8029EF20; /* 10.0f */
extern const f32 lbl_8029FD90;
extern const f32 lbl_8029CAE0;
extern const f32 lbl_8029CB1C;
extern const f32 lbl_8029CB20;
extern const f32 lbl_8029D8F4;
extern const f32 lbl_8029CB04;

/* Pool constants (.sdata2) declared by two or more files, hoisted from their local externs. */
extern const f32 kFloatHalf;
extern const f32 kFloatZero;
extern const f32 kHalfPi;
extern const f32 kMinGapValue;
extern const f32 kPointEight;
extern const f32 kPointTwo;
extern const f32 kRenderSlotDefaultScale;
extern const f32 kWobbleResetZero; /* 0.0f */
extern const f32 lbl_8029CA84;
extern const f32 lbl_8029CA88;
extern const f32 lbl_8029CAD0;
extern const f32 lbl_8029CADC;
extern const f32 lbl_8029CAE8;
extern const f32 lbl_8029CAF0;
extern const f32 lbl_8029CAF4;
extern const f32 lbl_8029CAF8;
extern const f32 kProbeForwardScale; /* 1.5f: how far ahead of the actor, as a multiple of the reach, the first node probe reaches */
extern const f32 kProbeBoxScale; /* 4.0f: the first node probe's box is the actor's extents times this */
extern const f32 lbl_8029CB08;
extern const f32 lbl_8029CB10;
extern const f32 lbl_8029CB14;
extern const f32 lbl_8029CB18;
extern const f32 lbl_8029CB34;
extern const f32 lbl_8029CB38;
extern const f32 lbl_8029CB3C;
extern const f32 lbl_8029CB40;
extern const f32 lbl_8029CB58; /* 0.99900f: how closely two directions have to agree to count as the same */
extern const f32 lbl_8029CB5C; /* -0.1f */
extern const f32 lbl_8029CB60; /* 120.0f: the range of the scroll-surface ride's looping sound */
extern const f32 lbl_8029CB64;
extern const f32 lbl_8029CB6C;
extern const f32 lbl_8029CB74;
extern const f32 lbl_8029CB78;
extern const f32 lbl_8029CB7C;
extern const f32 lbl_8029CB80;
extern const f32 lbl_8029D088;
extern const f32 lbl_8029D0A4;
extern const f32 lbl_8029D0A8;
extern const f32 lbl_8029D860;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D87C;
extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D890;
extern const f32 lbl_8029D894;
extern const f32 lbl_8029D8B4;
extern const f32 lbl_8029D8B8;
extern const f32 lbl_8029D8D4;
extern const f32 lbl_8029DBF8;
extern const f32 lbl_8029DC04;
extern f32 lbl_8029BD18; /* the launcher gadget's grab radius: 2.0f, scaled by its actor at init */
extern const f32 kGapEpsilon;
extern const f32 lbl_8029DBF4; /* 4.0f: a gadget's grab range squared */
extern const f32 lbl_8029DBFC; /* 40.0f */
extern const f32 lbl_8029DC00; /* 1.0f */
extern const f32 lbl_8029DC08; /* 2.4f: the gadget launch's range */
extern const f32 lbl_8029DC0C; /* -0.874f: and angle */
extern const f32 lbl_8029DC10; /* pi */
extern const f32 lbl_8029DC14; /* 180.0f */
extern const f32 lbl_8029DC1C; /* 10.0f */
extern const f32 lbl_8029DC20; /* pi / 2 */
extern const f32 lbl_8029DC6C;
extern const f32 lbl_8029ED48;
extern const f32 lbl_8029DFD0;
extern const f32 lbl_8029DFF8;
extern const f32 lbl_8029DFFC;
extern const f32 lbl_8029E000;
extern const f32 lbl_8029E004;
extern const f32 lbl_8029E008;
extern const f32 lbl_8029CB44;
extern const f32 lbl_8029CB48;
extern const f32 lbl_8029CB4C;
extern const f32 lbl_8029CB9C;
extern const f32 lbl_8029CBA0;
extern const f32 lbl_8029CBA4;
extern const f32 lbl_8029CBA8;





extern const f32 lbl_8029DDF8;
extern const f32 lbl_8029DDFC;
extern const f32 lbl_8029DE00;
extern const f32 lbl_8029DE04;
extern const f32 lbl_8029DE08;
extern const f32 lbl_8029DE0C;
extern const f32 lbl_8029DE10;
extern const f32 lbl_8029DE14;
extern const f32 lbl_8029DE18;
extern const f32 lbl_8029DE1C;
extern const f32 lbl_8029DE20;
extern const f32 lbl_8029DE24;
extern const f32 lbl_8029DE28;
extern const f32 lbl_8029DE2C;
extern const f32 lbl_8029DE30;
extern const f32 lbl_8029DE34;

extern const f32 lbl_8029DE38;
extern const f32 lbl_8029DE3C;
extern const f32 lbl_8029DE40;
extern const f32 lbl_8029DE44;
extern const f32 lbl_8029DE48;
extern const f32 lbl_8029DE58;
extern const f32 lbl_8029DE5C;


extern const f32 lbl_8029E878;




extern const f32 lbl_8029BD98;
extern const f32 lbl_8029E258;
extern const f32 lbl_8029E268;
extern const f32 lbl_8029E26C;
extern const f32 lbl_8029E270;
extern const f32 lbl_8029E274;
extern const f32 lbl_8029E260;
extern const f32 lbl_8029BD78;
extern const f32 lbl_8029BD7C;
extern const f32 lbl_8029E25C;
extern const f32 lbl_8029E264;
extern const f32 lbl_8029E278;
extern const f32 lbl_8029E27C;
extern const f32 lbl_8029E280;
extern const f32 lbl_8029E284;

#endif

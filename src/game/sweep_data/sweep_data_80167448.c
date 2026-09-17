/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/ActorInitValueHandlers.c / HubTransitionHandlers.c /
 * BannerLocalizedText.c / LanguagePreviewStrings.c for the real
 * structures independently identified elsewhere in this same
 * original span - this file covers what's left AROUND those).
 * Every relocation entry here (`void*` array elements pointing at a
 * real named function or data symbol, with a real byte addend where
 * the target is a switch-statement jump table landing mid-function)
 * is a CONFIRMED real R_PPC_ADDR32 relocation extracted directly
 * from decomp-toolkit's own auto-generated reference object for this
 * span (tools/elfutil.py's read_relocations()) - not guessed. Several
 * `jumptable_*` entries are real switch-jump-tables for functions
 * not yet ported to C (their case count/targets are a genuine new
 * data point about those functions' real control flow). Words with
 * NO relocation are plain data (verified: not a pointer at that
 * word) - represented as `u32` (portable 32-bit words, correct for
 * any target endianness) since individual field-level semantics for
 * this non-pointer data were not recoverable in the time available
 * (checked for a consistent record stride and for embedded text;
 * found one real string table - see lbl_80164714 below - but
 * nothing else - see the per-symbol names/sizes below, which ARE
 * decomp-toolkit's own real confirmed symbol boundaries, not
 * arbitrary chunking). Also cross-referenced every symbol name
 * against the whole existing codebase for an already-known real
 * type/accessor before finalizing - see individual symbol comments
 * below where one was found and retyped accordingly.
 *
 * Every local `extern void Name(void);` below is a pure address-taking
 * placeholder for a `(void*)Name` (or `(void*)((u8*)Name + offset)`)
 * relocation-table entry, never actually called through this
 * declaration - so it doesn't matter that several of these targets'
 * real, independently-decompiled signatures elsewhere take real
 * arguments; only the address is ever used here. Same convention as
 * game/ActorInitValueHandlers.c's own top comment for the same
 * pattern. */

#include <dolphin/types.h>
#include "game/SongBank.h"
#include "game/sweep_data/fn_8002F8D8.h"
#include "game/sweep_data/fn_8003E518.h"
#include "game/sweep_data/fn_80041CD4.h"
#include "game/sweep_data/fn_80043EB4.h"
#include "game/sweep_data/fn_80044B74.h"
#include "game/sweep_data/fn_80044F3C.h"
#include "game/sweep_data/fn_80047750.h"
#include "game/sweep_data/fn_8004869C.h"
#include "game/sweep_data/fn_8004DB6C.h"

extern void OpDispatchLevelDataField(void);
extern void OpStartChampionOrStrokePlayPreset(void);
extern void fn_80035650(void);
extern void fn_8003E43C(void);
extern void fn_8003E6B8(void);
extern void fn_800451CC(void);
extern void MaybeUpdateCourseSelectSelection(void);
extern void MaybeUpdateCourseSelectPlanetTilt(void);
extern void MaybeUpdateCourseSelectTransitionOut(void);
extern void MaybeUpdateCourseSelectHintCategoryBrowser(void);
extern void MaybeUpdateCourseSelectHintSubmenu(void);
extern void MaybeUpdateCourseSelectHintMenu(void);
extern void MaybeUpdateCourseSelectIdle(void);
extern void fn_800478EC(void);
extern void fn_8004ADBC(void);
extern void DispatchChampionBallMarker(void);
extern u8 lbl_801436D0[];
extern u8 lbl_801436DC[];
extern u8 lbl_801436E8[];
extern u8 lbl_801436F8[];
extern u8 lbl_80143704[];
extern u8 lbl_80143710[];
extern u8 lbl_8014371C[];
extern u8 lbl_80143728[];
extern u8 lbl_80143734[];
extern u8 lbl_80143740[];
extern u8 lbl_8014374C[];
extern u8 lbl_80143758[];
extern u8 lbl_80143764[];
extern u8 lbl_80143770[];
extern u8 lbl_8014377C[];
extern u8 lbl_80143788[];
extern u8 lbl_80143794[];
extern u8 lbl_801437A0[];
extern u8 lbl_801437AC[];
extern u8 lbl_801437B8[];
extern u8 lbl_801437C4[];
extern u8 lbl_801437D0[];
extern u8 lbl_801437E0[];
extern u8 lbl_801437EC[];
extern u8 lbl_801437F8[];
extern u8 lbl_80143804[];
extern u8 lbl_80143810[];
extern u8 lbl_8014381C[];
extern u8 lbl_80143828[];
extern u8 lbl_80143834[];
extern u8 lbl_80143844[];
extern u8 lbl_80143854[];
extern u8 lbl_80143864[];
extern u8 lbl_80143870[];
extern u8 lbl_80143880[];
extern u8 lbl_80143890[];
extern u8 lbl_801438A0[];
extern u8 lbl_801438B0[];
extern u8 lbl_801438BC[];
extern u8 lbl_801438CC[];
extern u8 lbl_801438DC[];
extern u8 lbl_8014395C[];
extern u8 lbl_8014396C[];
extern u8 lbl_8014397C[];
extern u8 lbl_8014398C[];
extern u8 lbl_8014399C[];
extern u8 lbl_801439AC[];
extern u8 lbl_801439BC[];
extern u8 lbl_801439CC[];
extern u8 lbl_801439DC[];
extern u8 lbl_801439EC[];
extern u8 lbl_801439FC[];
extern u8 lbl_80143A0C[];
extern u8 lbl_80143A18[];
extern u8 lbl_80143A24[];
extern u8 lbl_80143A30[];
extern u8 lbl_80143A3C[];
extern u8 lbl_80143A48[];
extern u8 lbl_80143A54[];
extern u8 lbl_80143A60[];
extern u8 lbl_80143A6C[];
extern u8 lbl_80143A78[];
extern u8 lbl_80143A84[];
extern u8 lbl_80143A90[];
extern u8 lbl_80143A9C[];
extern u8 lbl_80143AA8[];
extern u8 lbl_80143AB4[];
extern u8 lbl_80143AC0[];
extern u8 lbl_80143ACC[];
extern u8 lbl_80143AD8[];
extern u8 lbl_80143AE4[];
extern u8 lbl_80143AF0[];
extern u8 lbl_80143AFC[];
extern u8 lbl_80143B08[];
extern u8 lbl_80143B14[];
extern u8 lbl_80143B20[];
extern u8 lbl_80143B2C[];
extern u8 lbl_80143B38[];
extern u8 lbl_80143B44[];
extern u8 lbl_80143B50[];
extern u8 lbl_80143B5C[];
extern u8 lbl_80143B68[];
extern u8 lbl_80143B74[];
extern u8 lbl_80143B80[];
extern u8 lbl_80143B8C[];
extern u8 lbl_80143B98[];
extern u8 lbl_80143BA4[];
extern u8 lbl_80143BB0[];
extern u8 lbl_80143BBC[];
extern u8 lbl_80143BC8[];
extern u8 lbl_80143BD4[];
extern u8 lbl_80143BE0[];
extern u8 lbl_80143BEC[];
extern u8 lbl_80143BF8[];
extern u8 lbl_80143C04[];
extern u8 lbl_80143C10[];
extern u8 lbl_80143C1C[];
extern u8 lbl_80143C28[];
extern u8 lbl_80143C34[];
extern u8 lbl_80143C40[];
extern u8 lbl_80143C4C[];
extern u8 lbl_80143C58[];
extern u8 lbl_80143C64[];
extern u8 lbl_80143C70[];
extern u8 lbl_80143C7C[];
extern u8 lbl_80143C88[];
extern u8 lbl_80143C94[];
extern u8 lbl_80143CA0[];
extern u8 lbl_80143CAC[];
extern u8 lbl_80143CB8[];
extern u8 lbl_80143CC4[];
extern u8 lbl_80143CD0[];
extern u8 lbl_80143CDC[];
extern u8 lbl_80143CE8[];
extern u8 lbl_80143CF4[];
extern u8 lbl_80143D00[];
extern u8 lbl_80143D0C[];
extern u8 lbl_80143D18[];
extern u8 lbl_80143D24[];
extern u8 lbl_80143D30[];
extern u8 lbl_80143D3C[];
extern u8 lbl_80143D48[];
extern u8 lbl_80143D54[];
extern u8 lbl_80143D60[];
extern u8 lbl_80143D6C[];
extern u8 lbl_80143D78[];
extern u8 lbl_80143D84[];
extern u8 lbl_80143D94[];
extern u8 lbl_80143DA0[];
extern u8 lbl_80143DB0[];
extern u8 lbl_80143DBC[];
extern u8 lbl_80143DC8[];
extern u8 lbl_80143DD4[];
extern u8 lbl_80143DE4[];
extern u8 lbl_80143DF0[];
extern u8 lbl_80143DFC[];
extern u8 lbl_80143E0C[];
extern u8 lbl_80143E50[];
extern u8 lbl_80143E5C[];
extern u8 lbl_80143E68[];
extern u8 lbl_80143E74[];
extern u8 lbl_80143E80[];
extern u8 lbl_80143E8C[];
extern u8 lbl_80143E98[];
extern u8 lbl_80143EA4[];
extern u8 lbl_80143EB0[];
extern u8 lbl_80143EBC[];
extern u8 lbl_80143EC8[];
extern u8 lbl_80143ED4[];
extern u8 lbl_80143EE0[];
extern u8 lbl_80143EEC[];
extern u8 lbl_80143EF8[];
extern u8 lbl_80143F0C[];
extern u8 lbl_80143F20[];
extern u8 lbl_80143F34[];
extern u8 lbl_80143F48[];
extern u8 lbl_80143F54[];
extern u8 lbl_80143F60[];
extern u8 lbl_80143F6C[];
extern u8 lbl_80143F78[];
extern u8 lbl_80143F84[];
extern u8 lbl_80143F90[];
extern u8 lbl_80143F9C[];
extern u8 lbl_80143FA8[];
extern u8 lbl_80143FB4[];
extern u8 lbl_80143FC0[];
extern u8 lbl_80143FCC[];
extern u8 lbl_80143FD8[];
extern u8 lbl_80143FE4[];
extern u8 lbl_80143FF0[];
extern u8 lbl_80143FFC[];
extern u8 lbl_80144008[];
extern u8 lbl_80144014[];
extern u8 lbl_80144020[];
extern u8 lbl_8014402C[];
extern u8 lbl_80144038[];
extern u8 lbl_80144044[];
extern u8 lbl_80144050[];
extern u8 lbl_8014405C[];
extern u8 lbl_80144068[];
extern u8 lbl_80144074[];
extern u8 lbl_80144080[];
extern u8 lbl_80144094[];
extern u8 lbl_801440A8[];
extern u8 lbl_801440BC[];
extern u8 lbl_801440D0[];
extern u8 lbl_801440E4[];
extern u8 lbl_801440F4[];
extern u8 lbl_80144104[];
extern u8 lbl_80144114[];
extern u8 lbl_80144124[];
extern u8 lbl_80144134[];
extern u8 lbl_80144144[];
extern u8 lbl_80144150[];
extern u8 lbl_8014415C[];
extern u8 lbl_80144168[];
extern u8 lbl_80144178[];
extern u8 lbl_80144188[];
extern u8 lbl_80144198[];
extern u8 lbl_801441A8[];
extern u8 lbl_801441B8[];
extern u8 lbl_801441C8[];
extern u8 lbl_801441D8[];
extern u8 lbl_801441E8[];
extern u8 lbl_801441F8[];
extern u8 lbl_80144208[];
extern u8 lbl_80144218[];
extern u8 lbl_80144228[];
extern u8 lbl_80144238[];
extern u8 lbl_80144248[];
extern u8 lbl_80144258[];
extern u8 lbl_80144268[];
extern u8 lbl_80144278[];
extern u8 lbl_80144288[];
extern u8 lbl_80144298[];
extern u8 lbl_801442A8[];
extern u8 lbl_801442B8[];
extern u8 lbl_801442C8[];
extern u8 lbl_801442D8[];
extern u8 lbl_801442E8[];
extern u8 lbl_801442F8[];
extern u8 lbl_80144308[];
extern u8 lbl_80144318[];
extern u8 lbl_80144328[];
extern u8 lbl_80144338[];
extern u8 lbl_80144348[];
extern u8 lbl_80144358[];
extern u8 lbl_80144368[];
extern u8 lbl_80144378[];
extern u8 lbl_80144388[];
extern u8 lbl_80144398[];
extern u8 lbl_801443A8[];
extern u8 lbl_801443B8[];
extern u8 lbl_801443C8[];
extern u8 lbl_801443D8[];
extern u8 lbl_801443E8[];
extern u8 lbl_801443F8[];
extern u8 lbl_80144408[];
extern u8 lbl_80144418[];
extern u8 lbl_80144428[];
extern u8 lbl_8014443C[];
extern u8 lbl_80144450[];
extern u8 lbl_8014445C[];
extern u8 lbl_80144468[];
extern u8 lbl_80144474[];
extern u8 lbl_80144480[];
extern u8 lbl_8014448C[];
extern u8 lbl_80144498[];
extern u8 lbl_801444A4[];
extern u8 lbl_801444B0[];
extern u8 lbl_801444BC[];
extern u8 lbl_801444C8[];
extern u8 lbl_801444D4[];
extern u8 lbl_801444E0[];
extern u8 lbl_801444EC[];
extern u8 lbl_801444F8[];
extern u8 lbl_80144504[];
extern u8 lbl_80144510[];
extern u8 lbl_8014451C[];
extern u8 lbl_80144528[];
extern u8 lbl_80144534[];
extern u8 lbl_80144540[];
extern u8 lbl_8014454C[];
extern u8 lbl_80144558[];
extern u8 lbl_8029CC20[];
extern u8 lbl_8029CC28[];
extern u8 lbl_8029CC30[];
extern u8 lbl_8029CC38[];
extern u8 lbl_8029CC40[];
extern u8 lbl_8029CC48[];
extern u8 lbl_8029CC50[];
extern u8 lbl_8029CC58[];
extern u8 lbl_8029CC60[];
extern u8 lbl_8029CC68[];
extern u8 lbl_8029CC70[];
extern u8 lbl_8029CC78[];
extern u8 lbl_8029CC80[];
extern u8 lbl_8029CC88[];
extern u8 lbl_8029CC90[];
extern u8 lbl_8029CC98[];
extern u8 lbl_8029CCA0[];
extern u8 lbl_8029CCA8[];
extern u8 lbl_8029CCB0[];
extern u8 lbl_8029CCB8[];
extern u8 lbl_8029CCC0[];
extern u8 lbl_8029CCC8[];
extern u8 lbl_8029CCD0[];
extern u8 lbl_8029CCD8[];
extern u8 lbl_8029CCE0[];
extern u8 lbl_8029CCE8[];
extern u8 lbl_8029CCF0[];
extern u8 lbl_8029CCF8[];
extern u8 lbl_8029CD00[];
extern u8 lbl_8029CD08[];
extern u8 lbl_8029CD10[];
extern u8 lbl_8029CD18[];
extern u8 lbl_8029CD20[];
extern u8 lbl_8029CD28[];
extern u8 lbl_8029CD30[];
extern u8 lbl_8029CD38[];
extern u8 lbl_8029CD40[];
extern u8 lbl_8029CD48[];
extern u8 lbl_8029CD50[];
extern u8 lbl_8029CD58[];
extern u8 lbl_8029CD60[];
extern u8 lbl_8029CD68[];
extern u8 lbl_8029CD70[];
extern u8 lbl_8029CD78[];
extern u8 lbl_8029CD80[];
extern u8 lbl_8029CD88[];
extern u8 lbl_8029CD90[];
extern u8 lbl_8029CD98[];
extern u8 lbl_8029CDA0[];
extern u8 lbl_8029CDA8[];
extern u8 lbl_8029CDB0[];
extern u8 lbl_8029CDB8[];
extern u8 lbl_8029CDC0[];
extern u8 lbl_8029CDC8[];
extern u8 lbl_8029CDD0[];
extern u8 lbl_8029CDD8[];
extern u8 lbl_8029CDE0[];
extern u8 lbl_8029CDE8[];
extern u8 lbl_8029CDF0[];
extern u8 lbl_8029CDF8[];
extern u8 lbl_8029CE00[];
extern u8 lbl_8029CE08[];
extern u8 lbl_8029CE10[];
extern u8 lbl_8029CE18[];
extern u8 lbl_8029CE20[];
extern u8 lbl_8029CE28[];
extern u8 lbl_8029CE30[];
extern u8 lbl_8029CE38[];
extern u8 lbl_8029CE40[];
extern u8 lbl_8029CE48[];
extern u8 lbl_8029CE50[];
extern u8 lbl_8029CE58[];
extern u8 lbl_8029CE60[];
extern u8 lbl_8029CE68[];
extern u8 lbl_8029CE70[];
extern u8 lbl_8029CE78[];
extern u8 lbl_8029CE80[];
extern u8 lbl_8029CE88[];
extern u8 lbl_8029CE90[];
extern u8 lbl_8029CE98[];
extern u8 lbl_8029CEA0[];
extern u8 lbl_8029CEA8[];
extern u8 lbl_8029CEB0[];
extern u8 lbl_8029CEB8[];
extern u8 lbl_8029CEC0[];
extern u8 lbl_8029CEC8[];
extern u8 lbl_8029CED0[];
extern u8 lbl_8029CED8[];
extern u8 lbl_8029CEE0[];
extern u8 lbl_8029CEE8[];
extern u8 lbl_8029CEF0[];
extern u8 lbl_8029CEF8[];
extern u8 lbl_8029CF00[];
extern u8 lbl_8029CF08[];
extern u8 lbl_8029CF10[];
extern u8 lbl_8029CF18[];
extern u8 lbl_8029CF20[];
extern u8 lbl_8029CF28[];
extern u8 lbl_8029CF30[];
extern u8 lbl_8029CF38[];
extern u8 lbl_8029CF40[];
extern u8 lbl_8029CF48[];
extern u8 lbl_8029CF50[];
extern u8 lbl_8029CF58[];
extern u8 lbl_8029CF60[];
extern u8 lbl_8029CF68[];
extern u8 lbl_8029CF70[];
extern u8 lbl_8029CF78[];
extern u8 lbl_8029CF80[];
extern u8 lbl_8029CF88[];
extern u8 lbl_8029CF90[];

void *g_stateAssetTable[52] = {
    (void*)lbl_8029CC20,
    (void*)lbl_801436D0,
    (void*)lbl_801436DC,
    (void*)lbl_801436E8,
    (void*)0x00000000,
    (void*)lbl_801436F8,
    (void*)lbl_80143704,
    (void*)lbl_8029CC28,
    (void*)lbl_80143710,
    (void*)lbl_8014371C,
    (void*)lbl_80143728,
    (void*)lbl_80143734,
    (void*)lbl_80143740,
    (void*)lbl_8014374C,
    (void*)lbl_80143758,
    (void*)lbl_80143764,
    (void*)lbl_80143770,
    (void*)lbl_8014377C,
    (void*)lbl_80143788,
    (void*)lbl_80143794,
    (void*)lbl_8029CC30,
    (void*)lbl_8029CC38,
    (void*)lbl_8029CC40,
    (void*)lbl_8029CC48,
    (void*)lbl_801437A0,
    (void*)lbl_801437AC,
    (void*)lbl_801437B8,
    (void*)lbl_801437C4,
    (void*)0x00000000,
    (void*)lbl_801437D0,
    (void*)0x00000000,
    (void*)0x00000000,
    (void*)lbl_801437E0,
    (void*)lbl_801437EC,
    (void*)lbl_801437F8,
    (void*)lbl_80143804,
    (void*)lbl_80143810,
    (void*)0x00000000,
    (void*)lbl_8014381C,
    (void*)lbl_80143828,
    (void*)lbl_80143834,
    (void*)lbl_80143844,
    (void*)lbl_80143854,
    (void*)lbl_80143864,
    (void*)lbl_80143870,
    (void*)lbl_80143880,
    (void*)lbl_80143890,
    (void*)lbl_801438A0,
    (void*)lbl_801438B0,
    (void*)lbl_801438BC,
    (void*)lbl_801438CC,
    (void*)lbl_801438DC,
};

void *lbl_80167518[7] = {
    (void*)lbl_8014395C,
    (void*)lbl_8014396C,
    (void*)lbl_8014397C,
    (void*)lbl_8014398C,
    (void*)lbl_8014399C,
    (void*)0x00000000,
    (void*)lbl_801439AC,
};

void *lbl_80167534[5] = {
    (void*)lbl_801439BC,
    (void*)lbl_801439CC,
    (void*)lbl_801439DC,
    (void*)lbl_801439EC,
    (void*)lbl_801439FC,
};

void *lbl_80167548[18] = {
    (void*)lbl_80143A0C,
    (void*)lbl_8029CC50,
    (void*)0x3e800000,
    (void*)lbl_80143A18,
    (void*)lbl_8029CC58,
    (void*)0x3e6147ae,
    (void*)lbl_80143A24,
    (void*)lbl_8029CC60,
    (void*)0x3eb33333,
    (void*)lbl_80143A30,
    (void*)lbl_8029CC68,
    (void*)0x3eb33333,
    (void*)lbl_80143A3C,
    (void*)lbl_8029CC70,
    (void*)0x3eb33333,
    (void*)lbl_80143A48,
    (void*)lbl_8029CC78,
    (void*)0x3e6147ae,
};

void *lbl_80167590[46] = {
    (void*)lbl_80143A54,
    (void*)lbl_8029CC80,
    (void*)lbl_80143A60,
    (void*)lbl_8029CC88,
    (void*)lbl_80143A6C,
    (void*)lbl_8029CC90,
    (void*)lbl_80143A78,
    (void*)lbl_8029CC98,
    (void*)lbl_80143A84,
    (void*)lbl_8029CCA0,
    (void*)lbl_80143A90,
    (void*)lbl_8029CCA8,
    (void*)lbl_80143A9C,
    (void*)lbl_8029CCB0,
    (void*)lbl_80143AA8,
    (void*)lbl_8029CCB8,
    (void*)lbl_80143AB4,
    (void*)lbl_8029CCC0,
    (void*)lbl_80143AC0,
    (void*)lbl_8029CCC8,
    (void*)lbl_80143ACC,
    (void*)lbl_8029CCD0,
    (void*)lbl_80143AD8,
    (void*)lbl_8029CCD8,
    (void*)lbl_80143AE4,
    (void*)lbl_8029CCE0,
    (void*)lbl_80143AF0,
    (void*)lbl_8029CCE8,
    (void*)lbl_80143AFC,
    (void*)lbl_8029CCF0,
    (void*)lbl_80143B08,
    (void*)lbl_8029CCF8,
    (void*)lbl_80143B14,
    (void*)lbl_8029CD00,
    (void*)lbl_80143B20,
    (void*)lbl_8029CD08,
    (void*)lbl_80143B2C,
    (void*)lbl_8029CD10,
    (void*)lbl_80143B38,
    (void*)lbl_8029CD18,
    (void*)lbl_80143B44,
    (void*)lbl_8029CD20,
    (void*)lbl_80143B50,
    (void*)lbl_8029CD28,
    (void*)lbl_80143B5C,
    (void*)lbl_8029CD30,
};

void *lbl_80167648[46] = {
    (void*)lbl_80143B68,
    (void*)lbl_8029CD38,
    (void*)lbl_80143B74,
    (void*)lbl_8029CD40,
    (void*)lbl_80143B80,
    (void*)lbl_8029CD48,
    (void*)lbl_80143B8C,
    (void*)lbl_8029CD50,
    (void*)lbl_80143B98,
    (void*)lbl_8029CD58,
    (void*)lbl_80143BA4,
    (void*)lbl_8029CD60,
    (void*)lbl_80143BB0,
    (void*)lbl_8029CD68,
    (void*)lbl_80143BBC,
    (void*)lbl_8029CD70,
    (void*)lbl_80143BC8,
    (void*)lbl_8029CD78,
    (void*)lbl_80143BD4,
    (void*)lbl_8029CD80,
    (void*)lbl_80143BE0,
    (void*)lbl_8029CD88,
    (void*)lbl_80143BEC,
    (void*)lbl_8029CD90,
    (void*)lbl_80143BF8,
    (void*)lbl_8029CD98,
    (void*)lbl_80143C04,
    (void*)lbl_8029CDA0,
    (void*)lbl_80143C10,
    (void*)lbl_8029CDA8,
    (void*)lbl_80143C1C,
    (void*)lbl_8029CDB0,
    (void*)lbl_80143C28,
    (void*)lbl_8029CDB8,
    (void*)lbl_80143C34,
    (void*)lbl_8029CDC0,
    (void*)lbl_80143C40,
    (void*)lbl_8029CDC8,
    (void*)lbl_80143C4C,
    (void*)lbl_8029CDD0,
    (void*)lbl_80143C58,
    (void*)lbl_8029CDD8,
    (void*)lbl_80143C64,
    (void*)lbl_8029CDE0,
    (void*)lbl_80143C70,
    (void*)lbl_8029CDE8,
};

void *lbl_80167700[30] = {
    (void*)lbl_80143C7C,
    (void*)lbl_8029CDF0,
    (void*)lbl_80143C88,
    (void*)lbl_8029CDF8,
    (void*)lbl_80143C94,
    (void*)lbl_8029CE00,
    (void*)lbl_80143CA0,
    (void*)lbl_8029CE08,
    (void*)lbl_80143CAC,
    (void*)lbl_8029CE10,
    (void*)lbl_80143CB8,
    (void*)lbl_8029CE18,
    (void*)lbl_80143CC4,
    (void*)lbl_8029CE20,
    (void*)lbl_80143CD0,
    (void*)lbl_8029CE28,
    (void*)lbl_80143CDC,
    (void*)lbl_8029CE30,
    (void*)lbl_80143CE8,
    (void*)lbl_8029CE38,
    (void*)lbl_80143CF4,
    (void*)lbl_8029CE40,
    (void*)lbl_80143D00,
    (void*)lbl_8029CE48,
    (void*)lbl_80143D0C,
    (void*)lbl_8029CE50,
    (void*)lbl_80143D18,
    (void*)lbl_8029CE58,
    (void*)lbl_80143D24,
    (void*)lbl_8029CE60,
};

void *lbl_80167778[32] = {
    (void*)lbl_80143D30,
    (void*)lbl_8029CE68,
    (void*)lbl_80143D3C,
    (void*)lbl_8029CE70,
    (void*)lbl_80143D48,
    (void*)lbl_8029CE78,
    (void*)lbl_80143D54,
    (void*)lbl_8029CE80,
    (void*)lbl_80143D60,
    (void*)lbl_8029CE88,
    (void*)lbl_80143D6C,
    (void*)lbl_8029CE90,
    (void*)lbl_80143D60,
    (void*)lbl_8029CE88,
    (void*)lbl_80143D78,
    (void*)lbl_8029CE98,
    (void*)lbl_80143D84,
    (void*)lbl_80143D94,
    (void*)lbl_80143DA0,
    (void*)lbl_80143DB0,
    (void*)lbl_80143DBC,
    (void*)lbl_8029CEA0,
    (void*)lbl_80143DC8,
    (void*)lbl_8029CEA8,
    (void*)lbl_80143DD4,
    (void*)lbl_80143DE4,
    (void*)lbl_80143D3C,
    (void*)lbl_8029CE70,
    (void*)lbl_80143DF0,
    (void*)lbl_8029CEB0,
    (void*)lbl_80143DFC,
    (void*)lbl_80143E0C,
};

void *lbl_801677F8[48] = {
    (void*)0x00000017,
    (void*)lbl_8029CEB8,
    (void*)0x00000016,
    (void*)lbl_8029CEC0,
    (void*)0x00000015,
    (void*)lbl_8029CEC8,
    (void*)0x00000012,
    (void*)lbl_8029CED0,
    (void*)0x00000013,
    (void*)lbl_8029CED8,
    (void*)0x00000011,
    (void*)lbl_8029CEE0,
    (void*)0x00000010,
    (void*)lbl_8029CEE8,
    (void*)0x00000003,
    (void*)lbl_8029CEF0,
    (void*)0x0000000f,
    (void*)lbl_8029CEF8,
    (void*)0x0000000e,
    (void*)lbl_8029CF00,
    (void*)0x0000000d,
    (void*)lbl_8029CF08,
    (void*)0x0000000c,
    (void*)lbl_8029CF10,
    (void*)0x0000000b,
    (void*)lbl_8029CF18,
    (void*)0x0000000a,
    (void*)lbl_8029CF20,
    (void*)0x00000009,
    (void*)lbl_8029CF28,
    (void*)0x00000008,
    (void*)lbl_8029CF30,
    (void*)0x00000007,
    (void*)lbl_8029CF38,
    (void*)0x00000006,
    (void*)lbl_8029CF40,
    (void*)0x00000005,
    (void*)lbl_8029CF48,
    (void*)0x00000004,
    (void*)lbl_8029CF50,
    (void*)0x00000014,
    (void*)lbl_8029CF58,
    (void*)0x00000002,
    (void*)lbl_8029CF60,
    (void*)0x00000001,
    (void*)lbl_8029CF68,
    (void*)0x00000000,
    (void*)lbl_8029CF70,
};

/* Real SongBankSourceEntry[0x10] (see include/game/SongBank.h /
 * game/LoadSongBank.c: `extern SongBankSourceEntry lbl_801678B8[0x10]`,
 * read as `lbl_801678B8[i].w0`/`.w1`). Retyped here from a generic u32[32]
 * to the real 8-byte-stride struct once the existing extern was found. */
SongBankSourceEntry lbl_801678B8[16] = {
    {0x14, 0x0}, {0x14, 0x1}, {0x14, 0x2}, {0x14, 0x3}, {0x14, 0x4}, {0x14, 0x5},
    {0x14, 0x6}, {0x14, 0x7}, {0x14, 0x8}, {0x14, 0x9}, {0x14, 0xa}, {0x14, 0xb},
    {0x14, 0xc}, {0x14, 0xd}, {0x14, 0xe}, {0x14, 0xf},
};

/* Real 76-entry x 8-byte {s32 type; char *name;} audio-track-filename
 * table (see game/sweep/sweep_800CC44C.c's own `struct
 * _struct_lbl_80167938_0x8 lbl_80167938[0x4C]` - 0x4C=76, exact match;
 * the string pool it points into is already landed in
 * game/sweep_data/sweep_data_80143640.c's own confirmed 72-symbol
 * audio-filename table). sweep_800CC44C.c currently re-declares this same
 * table 3 times as address-less `static` locals (internal linkage, so no
 * link conflict with this real global) rather than referencing this one
 * real address-pinned definition - left as-is (out of scope for a pure
 * data-claiming pass; that file is already Matching/TRUE 100% and
 * refactoring its 3 call sites risks regressing it for no byte gain, since
 * these bytes are already correctly claimed here regardless). */
void *lbl_80167938[152] = {
    (void*)0x00000003,
    (void*)lbl_80143E50,
    (void*)0x00000003,
    (void*)lbl_80143E5C,
    (void*)0x00000003,
    (void*)lbl_80143E68,
    (void*)0x00000003,
    (void*)lbl_80143E74,
    (void*)0x00000003,
    (void*)lbl_80143E80,
    (void*)0x00000003,
    (void*)lbl_80143E8C,
    (void*)0x00000003,
    (void*)lbl_80143E98,
    (void*)0x00000003,
    (void*)lbl_80143EA4,
    (void*)0x00000003,
    (void*)lbl_80143EB0,
    (void*)0x00000003,
    (void*)lbl_80143EBC,
    (void*)0x00000003,
    (void*)lbl_80143EC8,
    (void*)0x00000003,
    (void*)lbl_80143ED4,
    (void*)0x00000003,
    (void*)lbl_80143EE0,
    (void*)0x00000003,
    (void*)lbl_80143EEC,
    (void*)0x00000000,
    (void*)lbl_80143EF8,
    (void*)0x00000000,
    (void*)lbl_80143F0C,
    (void*)0x00000000,
    (void*)lbl_80143F20,
    (void*)0x00000000,
    (void*)lbl_80143F34,
    (void*)0x00000000,
    (void*)lbl_8029CF78,
    (void*)0x00000000,
    (void*)lbl_8029CF80,
    (void*)0x00000000,
    (void*)lbl_8029CF88,
    (void*)0x00000000,
    (void*)lbl_8029CF90,
    (void*)0x00000000,
    (void*)lbl_80143F48,
    (void*)0x00000000,
    (void*)lbl_80143F54,
    (void*)0x00000000,
    (void*)lbl_80143F60,
    (void*)0x00000000,
    (void*)lbl_80143F6C,
    (void*)0x00000000,
    (void*)lbl_80143F78,
    (void*)0x00000000,
    (void*)lbl_80143F84,
    (void*)0x00000000,
    (void*)lbl_80143F90,
    (void*)0x00000000,
    (void*)lbl_80143F9C,
    (void*)0x00000000,
    (void*)lbl_80143FA8,
    (void*)0x00000000,
    (void*)lbl_80143FB4,
    (void*)0x00000000,
    (void*)lbl_80143FC0,
    (void*)0x00000000,
    (void*)lbl_80143FCC,
    (void*)0x00000000,
    (void*)lbl_80143FD8,
    (void*)0x00000000,
    (void*)lbl_80143FE4,
    (void*)0x00000000,
    (void*)lbl_80143FF0,
    (void*)0x00000000,
    (void*)lbl_80143FFC,
    (void*)0x00000000,
    (void*)lbl_80144008,
    (void*)0x00000000,
    (void*)lbl_80144014,
    (void*)0x00000000,
    (void*)lbl_80144020,
    (void*)0x00000000,
    (void*)lbl_8014402C,
    (void*)0x00000000,
    (void*)lbl_80144038,
    (void*)0x00000000,
    (void*)lbl_80144044,
    (void*)0x00000000,
    (void*)lbl_80144050,
    (void*)0x00000000,
    (void*)lbl_8014405C,
    (void*)0x00000000,
    (void*)lbl_80144068,
    (void*)0x00000000,
    (void*)lbl_80144074,
    (void*)0x00000000,
    (void*)lbl_80144080,
    (void*)0x00000000,
    (void*)lbl_80144094,
    (void*)0x00000000,
    (void*)lbl_801440A8,
    (void*)0x00000000,
    (void*)lbl_801440BC,
    (void*)0x00000000,
    (void*)lbl_801440D0,
    (void*)0x00000000,
    (void*)lbl_801440E4,
    (void*)0x00000000,
    (void*)lbl_801440F4,
    (void*)0x00000000,
    (void*)lbl_80144104,
    (void*)0x00000000,
    (void*)lbl_80144114,
    (void*)0x00000000,
    (void*)lbl_80144124,
    (void*)0x00000000,
    (void*)lbl_80144134,
    (void*)0x00000000,
    (void*)lbl_80144144,
    (void*)0x00000000,
    (void*)lbl_80144150,
    (void*)0x00000000,
    (void*)lbl_8014415C,
    (void*)0x00000000,
    (void*)lbl_80144168,
    (void*)0x00000000,
    (void*)lbl_80144178,
    (void*)0x00000000,
    (void*)lbl_80144188,
    (void*)0x00000000,
    (void*)lbl_80144198,
    (void*)0x00000000,
    (void*)lbl_801441A8,
    (void*)0x00000000,
    (void*)lbl_801441B8,
    (void*)0x00000000,
    (void*)lbl_801441C8,
    (void*)0x00000000,
    (void*)lbl_801441D8,
    (void*)0x00000000,
    (void*)lbl_801441E8,
    (void*)0x00000000,
    (void*)lbl_801441F8,
    (void*)0x00000000,
    (void*)lbl_80144208,
    (void*)0x00000000,
    (void*)lbl_80144218,
    (void*)0x00000000,
    (void*)lbl_80144228,
    (void*)0x00000000,
    (void*)lbl_80144238,
};

void *lbl_80167B98[32] = {
    (void*)lbl_80144248,
    (void*)lbl_80144258,
    (void*)lbl_80144268,
    (void*)lbl_80144278,
    (void*)lbl_80144288,
    (void*)lbl_80144298,
    (void*)lbl_801442A8,
    (void*)lbl_801442B8,
    (void*)lbl_801442C8,
    (void*)lbl_801442D8,
    (void*)lbl_801442E8,
    (void*)lbl_801442F8,
    (void*)lbl_80144308,
    (void*)lbl_80144318,
    (void*)lbl_80144328,
    (void*)lbl_80144338,
    (void*)lbl_80144348,
    (void*)lbl_80144358,
    (void*)lbl_80144368,
    (void*)lbl_80144378,
    (void*)lbl_80144388,
    (void*)lbl_80144398,
    (void*)lbl_801443A8,
    (void*)lbl_801443B8,
    (void*)lbl_801443C8,
    (void*)lbl_801443D8,
    (void*)lbl_801443E8,
    (void*)lbl_801443F8,
    (void*)lbl_80144408,
    (void*)lbl_80144418,
    (void*)lbl_80144428,
    (void*)lbl_8014443C,
};

void *lbl_80167C18[24] = {
    (void*)lbl_80144450,
    (void*)lbl_8014445C,
    (void*)lbl_80144468,
    (void*)lbl_80144474,
    (void*)lbl_80144480,
    (void*)lbl_8014448C,
    (void*)lbl_80144498,
    (void*)lbl_801444A4,
    (void*)lbl_801444B0,
    (void*)lbl_801444BC,
    (void*)lbl_801444C8,
    (void*)lbl_801444D4,
    (void*)lbl_801444E0,
    (void*)lbl_801444EC,
    (void*)lbl_801444F8,
    (void*)lbl_80144504,
    (void*)lbl_80144510,
    (void*)lbl_8014451C,
    (void*)lbl_80144528,
    (void*)lbl_80144534,
    (void*)lbl_80144540,
    (void*)lbl_8014454C,
    (void*)lbl_80144558,
    (void*)0x00000000,
};

/* Real u16[12] (see game/ActorEventHandlerCluster_80029A40.c: `extern u16
 * lbl_80167C78[12]`, OR'd against g_padStatus->held). Each entry is a
 * single-bit pad-button mask - retyped here from a generic u32[6] once
 * the existing extern was found. */
u16 lbl_80167C78[12] = {
    0x8000, 0x2000, 0x4000, 0x1000, 0x0200, 0x0008, 0x0004, 0x0020, 0x0040, 0x0010, 0x0080, 0x0800,
};

void *jumptable_80167C90[33] = {
    (void*)((u8*)OpDispatchLevelDataField + 0xd8),
    (void*)((u8*)OpDispatchLevelDataField + 0xb4),
    (void*)((u8*)OpDispatchLevelDataField + 0x238),
    (void*)((u8*)OpDispatchLevelDataField + 0x1b8),
    (void*)((u8*)OpDispatchLevelDataField + 0x78),
    (void*)((u8*)OpDispatchLevelDataField + 0x1fc),
    (void*)((u8*)OpDispatchLevelDataField + 0x1b8),
    (void*)((u8*)OpDispatchLevelDataField + 0x94),
    (void*)((u8*)OpDispatchLevelDataField + 0x208),
    (void*)((u8*)OpDispatchLevelDataField + 0x244),
    (void*)((u8*)OpDispatchLevelDataField + 0x27c),
    (void*)((u8*)OpDispatchLevelDataField + 0x2b8),
    (void*)((u8*)OpDispatchLevelDataField + 0x2d4),
    (void*)((u8*)OpDispatchLevelDataField + 0x30c),
    (void*)((u8*)OpDispatchLevelDataField + 0x344),
    (void*)((u8*)OpDispatchLevelDataField + 0x360),
    (void*)((u8*)OpDispatchLevelDataField + 0x398),
    (void*)((u8*)OpDispatchLevelDataField + 0x3d0),
    (void*)((u8*)OpDispatchLevelDataField + 0x3ec),
    (void*)((u8*)OpDispatchLevelDataField + 0x40c),
    (void*)((u8*)OpDispatchLevelDataField + 0x41c),
    (void*)((u8*)OpDispatchLevelDataField + 0x42c),
    (void*)((u8*)OpDispatchLevelDataField + 0x470),
    (void*)((u8*)OpDispatchLevelDataField + 0x488),
    (void*)((u8*)OpDispatchLevelDataField + 0x52c),
    (void*)((u8*)OpDispatchLevelDataField + 0x538),
    (void*)((u8*)OpDispatchLevelDataField + 0x550),
    (void*)((u8*)OpDispatchLevelDataField + 0x55c),
    (void*)((u8*)OpDispatchLevelDataField + 0x594),
    (void*)((u8*)OpDispatchLevelDataField + 0x5cc),
    (void*)((u8*)OpDispatchLevelDataField + 0x5e8),
    (void*)((u8*)OpDispatchLevelDataField + 0x5f4),
    (void*)((u8*)OpDispatchLevelDataField + 0x608),
};

u32 gap_05_80167D14_data[1] = {
    0x00000000,
};

void *jumptable_80167D18[11] = {
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0x84),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0xa0),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0xbc),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0xd8),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0xf4),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0x110),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0x12c),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0x148),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0x164),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0x180),
    (void*)((u8*)OpStartChampionOrStrokePlayPreset + 0x19c),
};

u32 gap_05_80167D44_data[1] = {
    0x00000000,
};

void *jumptable_80167D48[31] = {
    (void*)((u8*)fn_8002F8D8 + 0x78),
    (void*)((u8*)fn_8002F8D8 + 0x64),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0x238),
    (void*)((u8*)fn_8002F8D8 + 0x304),
    (void*)((u8*)fn_8002F8D8 + 0x3c0),
    (void*)((u8*)fn_8002F8D8 + 0x5a0),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0x954),
    (void*)((u8*)fn_8002F8D8 + 0xa80),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0xb24),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0xc44),
    (void*)((u8*)fn_8002F8D8 + 0xde8),
    (void*)((u8*)fn_8002F8D8 + 0xec0),
    (void*)((u8*)fn_8002F8D8 + 0xed4),
    (void*)((u8*)fn_8002F8D8 + 0xdfc),
    (void*)((u8*)fn_8002F8D8 + 0xe10),
    (void*)((u8*)fn_8002F8D8 + 0xee8),
    (void*)((u8*)fn_8002F8D8 + 0xefc),
    (void*)((u8*)fn_8002F8D8 + 0x79c),
    (void*)((u8*)fn_8002F8D8 + 0xf10),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0xf24),
    (void*)((u8*)fn_8002F8D8 + 0xf38),
    (void*)((u8*)fn_8002F8D8 + 0x104c),
    (void*)((u8*)fn_8002F8D8 + 0xf4c),
    (void*)((u8*)fn_8002F8D8 + 0xf60),
};

u32 gap_05_80167DC4_data[1] = {
    0x00000000,
};

void *jumptable_80167DC8[22] = {
    (void*)((u8*)fn_80035650 + 0x68),
    (void*)((u8*)fn_80035650 + 0x74),
    (void*)((u8*)fn_80035650 + 0x1d0),
    (void*)((u8*)fn_80035650 + 0x3a0),
    (void*)((u8*)fn_80035650 + 0x3ac),
    (void*)((u8*)fn_80035650 + 0x494),
    (void*)((u8*)fn_80035650 + 0x508),
    (void*)((u8*)fn_80035650 + 0x574),
    (void*)((u8*)fn_80035650 + 0x864),
    (void*)((u8*)fn_80035650 + 0x930),
    (void*)((u8*)fn_80035650 + 0xa68),
    (void*)((u8*)fn_80035650 + 0xd04),
    (void*)((u8*)fn_80035650 + 0x580),
    (void*)((u8*)fn_80035650 + 0x618),
    (void*)((u8*)fn_80035650 + 0x824),
    (void*)((u8*)fn_80035650 + 0xd04),
    (void*)((u8*)fn_80035650 + 0xaa8),
    (void*)((u8*)fn_80035650 + 0xaf0),
    (void*)((u8*)fn_80035650 + 0xb38),
    (void*)((u8*)fn_80035650 + 0xb80),
    (void*)((u8*)fn_80035650 + 0xcd4),
    (void*)((u8*)fn_80035650 + 0xd04),
};

u32 lbl_80167E20[3] = {
    0x00000000, 0xc11ccccd, 0x00000000,
};

u32 lbl_80167E2C[4] = {
    0x00000000, 0x00004000, 0x40000000, 0x40004000,
};

u32 lbl_80167E3C[33] = {
    0x00000000, 0x00002000, 0x10000000, 0x10002000, 0x10000000, 0x10002000,
    0x20000000, 0x20002000, 0x20000000, 0x20002000, 0x30000000, 0x30002000,
    0x30000000, 0x30002000, 0x40000000, 0x40002000, 0x00002000, 0x00004000,
    0x10002000, 0x10004000, 0x10002000, 0x10004000, 0x20002000, 0x20004000,
    0x20002000, 0x20004000, 0x30002000, 0x30004000, 0x30002000, 0x30004000,
    0x40002000, 0x40004000, 0x00000000,
};

void *jumptable_80167EC0[67] = {
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x30),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x38),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x58),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x60),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x68),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x40),
    (void*)((u8*)fn_8003E43C + 0x70),
    (void*)((u8*)fn_8003E43C + 0x50),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x48),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x78),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x80),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x88),
    (void*)((u8*)fn_8003E43C + 0x90),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x98),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x98),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xa0),
    (void*)((u8*)fn_8003E43C + 0xa8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xb0),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xb8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc0),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0xc8),
    (void*)((u8*)fn_8003E43C + 0x80),
};

void *jumptable_80167FCC[67] = {
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x30),
    (void*)((u8*)fn_8003E518 + 0x38),
    (void*)((u8*)fn_8003E518 + 0x48),
    (void*)((u8*)fn_8003E518 + 0x50),
    (void*)((u8*)fn_8003E518 + 0x58),
    (void*)((u8*)fn_8003E518 + 0x60),
    (void*)((u8*)fn_8003E518 + 0x68),
    (void*)((u8*)fn_8003E518 + 0x70),
    (void*)((u8*)fn_8003E518 + 0x78),
    (void*)((u8*)fn_8003E518 + 0x80),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x88),
    (void*)((u8*)fn_8003E518 + 0x98),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x90),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xa0),
    (void*)((u8*)fn_8003E518 + 0xa8),
    (void*)((u8*)fn_8003E518 + 0x40),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xb0),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xb8),
    (void*)((u8*)fn_8003E518 + 0xc0),
    (void*)((u8*)fn_8003E518 + 0xc8),
    (void*)((u8*)fn_8003E518 + 0xd0),
    (void*)((u8*)fn_8003E518 + 0xd8),
    (void*)((u8*)fn_8003E518 + 0xe0),
    (void*)((u8*)fn_8003E518 + 0xe8),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xd0),
    (void*)((u8*)fn_8003E518 + 0xf0),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x108),
    (void*)((u8*)fn_8003E518 + 0xf8),
    (void*)((u8*)fn_8003E518 + 0x100),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x120),
    (void*)((u8*)fn_8003E518 + 0x118),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x130),
    (void*)((u8*)fn_8003E518 + 0x138),
    (void*)((u8*)fn_8003E518 + 0x128),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x140),
    (void*)((u8*)fn_8003E518 + 0x148),
    (void*)((u8*)fn_8003E518 + 0x150),
    (void*)((u8*)fn_8003E518 + 0x158),
    (void*)((u8*)fn_8003E518 + 0x160),
    (void*)((u8*)fn_8003E518 + 0x168),
    (void*)((u8*)fn_8003E518 + 0x170),
    (void*)((u8*)fn_8003E518 + 0x178),
    (void*)((u8*)fn_8003E518 + 0x110),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x180),
    (void*)((u8*)fn_8003E518 + 0x188),
    (void*)((u8*)fn_8003E518 + 0xd0),
};

void *jumptable_801680D8[256] = {
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x50),
    (void*)((u8*)fn_8003E6B8 + 0x5c),
    (void*)((u8*)fn_8003E6B8 + 0x64),
    (void*)((u8*)fn_8003E6B8 + 0x6c),
    (void*)((u8*)fn_8003E6B8 + 0x74),
    (void*)((u8*)fn_8003E6B8 + 0x7c),
    (void*)((u8*)fn_8003E6B8 + 0x84),
    (void*)((u8*)fn_8003E6B8 + 0x8c),
    (void*)((u8*)fn_8003E6B8 + 0x94),
    (void*)((u8*)fn_8003E6B8 + 0x9c),
    (void*)((u8*)fn_8003E6B8 + 0xa4),
    (void*)((u8*)fn_8003E6B8 + 0xac),
    (void*)((u8*)fn_8003E6B8 + 0xb4),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0xbc),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0xc4),
    (void*)((u8*)fn_8003E6B8 + 0xe4),
    (void*)((u8*)fn_8003E6B8 + 0xd4),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0xcc),
    (void*)((u8*)fn_8003E6B8 + 0xdc),
    (void*)((u8*)fn_8003E6B8 + 0xec),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0xf4),
    (void*)((u8*)fn_8003E6B8 + 0xfc),
    (void*)((u8*)fn_8003E6B8 + 0x104),
    (void*)((u8*)fn_8003E6B8 + 0x10c),
    (void*)((u8*)fn_8003E6B8 + 0x114),
    (void*)((u8*)fn_8003E6B8 + 0x11c),
    (void*)((u8*)fn_8003E6B8 + 0x124),
    (void*)((u8*)fn_8003E6B8 + 0x12c),
    (void*)((u8*)fn_8003E6B8 + 0x134),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x13c),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x154),
    (void*)((u8*)fn_8003E6B8 + 0x144),
    (void*)((u8*)fn_8003E6B8 + 0x14c),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x15c),
    (void*)((u8*)fn_8003E6B8 + 0x17c),
    (void*)((u8*)fn_8003E6B8 + 0x16c),
    (void*)((u8*)fn_8003E6B8 + 0x174),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x194),
    (void*)((u8*)fn_8003E6B8 + 0x19c),
    (void*)((u8*)fn_8003E6B8 + 0x184),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1a4),
    (void*)((u8*)fn_8003E6B8 + 0x1ac),
    (void*)((u8*)fn_8003E6B8 + 0x1b4),
    (void*)((u8*)fn_8003E6B8 + 0x1bc),
    (void*)((u8*)fn_8003E6B8 + 0x1c4),
    (void*)((u8*)fn_8003E6B8 + 0x1cc),
    (void*)((u8*)fn_8003E6B8 + 0x1d4),
    (void*)((u8*)fn_8003E6B8 + 0x1dc),
    (void*)((u8*)fn_8003E6B8 + 0x164),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x18c),
    (void*)((u8*)fn_8003E6B8 + 0x1e4),
    (void*)((u8*)fn_8003E6B8 + 0x1ec),
    (void*)((u8*)fn_8003E6B8 + 0x10c),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x1f0),
    (void*)((u8*)fn_8003E6B8 + 0x48),
};

void *jumptable_801684D8[10] = {
    (void*)((u8*)fn_80041CD4 + 0x54),
    (void*)((u8*)fn_80041CD4 + 0x150),
    (void*)((u8*)fn_80041CD4 + 0x230),
    (void*)((u8*)fn_80041CD4 + 0x274),
    (void*)((u8*)fn_80041CD4 + 0x2b8),
    (void*)((u8*)fn_80041CD4 + 0x2fc),
    (void*)((u8*)fn_80041CD4 + 0x308),
    (void*)((u8*)fn_80041CD4 + 0x388),
    (void*)((u8*)fn_80041CD4 + 0x47c),
    (void*)((u8*)fn_80041CD4 + 0x564),
};

u32 lbl_80168500[3] = {
    0x00000000, 0x3f99999a, 0xc0900000,
};

void *lbl_8016850C[15] = {
    (void*)0x3fd33333,
    (void*)0x3fd851ec,
    (void*)0xbec7ae14,
    (void*)MaybeUpdateCourseSelectIdle,
    (void*)MaybeUpdateCourseSelectHintMenu,
    (void*)MaybeUpdateCourseSelectHintSubmenu,
    (void*)MaybeUpdateCourseSelectHintCategoryBrowser,
    (void*)MaybeUpdateCourseSelectTransitionOut,
    (void*)MaybeUpdateCourseSelectPlanetTilt,
    (void*)MaybeUpdateCourseSelectPlanetTilt,
    (void*)MaybeUpdateCourseSelectSelection,
    (void*)fn_800451CC,
    (void*)fn_80043EB4,
    (void*)fn_80044F3C,
    (void*)fn_80044B74,
};

u32 lbl_80168548[10] = {
    0x40490fdb, 0x3ff1463a, 0x3f20d97c, 0xbf20d97c, 0xbff1463a, 0xc0490fdb,
    0x01000800, 0x02000400, 0x00020001, 0x00040008,
};

u32 lbl_80168570[5] = {
    0x3e860a92, 0xbf060a92, 0x3e860a92, 0xbeb2b8c3, 0x3eb2b8c3,
};

u32 lbl_80168584[4] = {
    0x0051003b, 0x00b5005b, 0x00003000, 0x32004000,
};

u32 lbl_80168594[117] = {
    0x01770030, 0x02770060, 0x00001800, 0x20002400, 0x013e000e, 0x018e0056,
    0x00002400, 0x0a003600, 0x01850031, 0x01bd0061, 0x00000000, 0x07000c00,
    0x01850031, 0x01bd0061, 0x00000c00, 0x07001800, 0x01490031, 0x01790069,
    0x0a002400, 0x10003200, 0x00000000, 0x00800080, 0x00000000, 0x40004000,
    0x00000000, 0x00000000, 0x42800000, 0x42400000, 0x00000000, 0x10001800,
    0x00000000, 0x00000000, 0x41000000, 0x42400000, 0x10000000, 0x12001800,
    0x00000000, 0x00000000, 0x41c00000, 0x42400000, 0x12000000, 0x18001800,
    0x00000000, 0x00000000, 0x42800000, 0x42400000, 0x18000000, 0x28001800,
    0x00000000, 0x00000000, 0x41000000, 0x42400000, 0x28000000, 0x2a001800,
    0x00000000, 0x00000000, 0x41c00000, 0x42400000, 0x2a000000, 0x30001800,
    0x01370119, 0x02470151, 0x0a000000, 0x2c001c00, 0x01430121, 0x016b0149,
    0x2c000000, 0x31001400, 0x01430121, 0x016b0149, 0x36000000, 0x3b001400,
    0x01430121, 0x016b0149, 0x31000000, 0x36001400, 0x01430121, 0x016b0149,
    0x3b000000, 0x40001400, 0x01430121, 0x016b0149, 0x0a001c00, 0x0f003000,
    0x01430121, 0x016b0149, 0x0f001c00, 0x14003000, 0x01430121, 0x016b0149,
    0x19001c00, 0x1e003000, 0x01430121, 0x016b0149, 0x14001c00, 0x19003000,
    0x00000000, 0x00300060, 0x00000000, 0x06003000, 0x00300000, 0x01380060,
    0x06000000, 0x07003000, 0x01380000, 0x01500060, 0x07000000, 0x0a003000,
    0x003b002f, 0x005b004f, 0x1e001c00, 0x22002c00, 0x00ad002f, 0x00cd004f,
    0x1e001c00, 0x22002c00, 0x00000000,
};

void *jumptable_80168768[16] = {
    (void*)((u8*)fn_80047750 + 0x174),
    (void*)((u8*)fn_80047750 + 0x188),
    (void*)((u8*)fn_80047750 + 0x188),
    (void*)((u8*)fn_80047750 + 0x188),
    (void*)((u8*)fn_80047750 + 0x188),
    (void*)((u8*)fn_80047750 + 0x188),
    (void*)((u8*)fn_80047750 + 0x188),
    (void*)((u8*)fn_80047750 + 0x188),
    (void*)((u8*)fn_80047750 + 0x3c),
    (void*)((u8*)fn_80047750 + 0x90),
    (void*)((u8*)fn_80047750 + 0x9c),
    (void*)((u8*)fn_80047750 + 0xa8),
    (void*)((u8*)fn_80047750 + 0xfc),
    (void*)((u8*)fn_80047750 + 0x108),
    (void*)((u8*)fn_80047750 + 0x114),
    (void*)((u8*)fn_80047750 + 0x168),
};

void *jumptable_801687A8[12] = {
    (void*)((u8*)fn_800478EC + 0x54),
    (void*)((u8*)fn_800478EC + 0xe4),
    (void*)((u8*)fn_800478EC + 0xe4),
    (void*)((u8*)fn_800478EC + 0xe4),
    (void*)((u8*)fn_800478EC + 0xe4),
    (void*)((u8*)fn_800478EC + 0xe4),
    (void*)((u8*)fn_800478EC + 0x60),
    (void*)((u8*)fn_800478EC + 0x7c),
    (void*)((u8*)fn_800478EC + 0x88),
    (void*)((u8*)fn_800478EC + 0xa4),
    (void*)((u8*)fn_800478EC + 0xc0),
    (void*)((u8*)fn_800478EC + 0xd4),
};

void *jumptable_801687D8[7] = {
    (void*)((u8*)fn_8004869C + 0x78),
    (void*)((u8*)fn_8004869C + 0x90),
    (void*)((u8*)fn_8004869C + 0xb4),
    (void*)((u8*)fn_8004869C + 0xd0),
    (void*)((u8*)fn_8004869C + 0x358),
    (void*)((u8*)fn_8004869C + 0xec),
    (void*)((u8*)fn_8004869C + 0x104),
};

u32 gap_05_801687F4_data[3] = {
    0x00000000, 0x00000000, 0x00000000,
};

u32 lbl_80168800[16] = {
    0x3f74d068, 0xbe95b1c8, 0x00000000, 0x00000000, 0x3e936b90, 0x3f71183b,
    0xbe31d0c8, 0x00000000, 0x3d4ff434, 0x3e2a0be5, 0x3f7c1c61, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
};

void *jumptable_80168840[18] = {
    (void*)((u8*)fn_8004ADBC + 0x58),
    (void*)((u8*)fn_8004ADBC + 0xd8),
    (void*)((u8*)fn_8004ADBC + 0x180),
    (void*)((u8*)fn_8004ADBC + 0x1cc),
    (void*)((u8*)fn_8004ADBC + 0x2d0),
    (void*)((u8*)fn_8004ADBC + 0x3c8),
    (void*)((u8*)fn_8004ADBC + 0x468),
    (void*)((u8*)fn_8004ADBC + 0xa88),
    (void*)((u8*)fn_8004ADBC + 0xa88),
    (void*)((u8*)fn_8004ADBC + 0x59c),
    (void*)((u8*)fn_8004ADBC + 0x6c0),
    (void*)((u8*)fn_8004ADBC + 0x744),
    (void*)((u8*)fn_8004ADBC + 0x7ac),
    (void*)((u8*)fn_8004ADBC + 0x7b8),
    (void*)((u8*)fn_8004ADBC + 0x858),
    (void*)((u8*)fn_8004ADBC + 0x8ec),
    (void*)((u8*)fn_8004ADBC + 0x9ec),
    (void*)((u8*)fn_8004ADBC + 0x174),
};

u32 lbl_80168888[7] = {
    0x3dccccce, 0x3e4cccce, 0x3e99999a, 0x3f19999a, 0x40800000, 0x40822223,
    0x4099999a,
};

void *jumptable_801688A4[9] = {
    (void*)((u8*)DispatchChampionBallMarker + 0x114),
    (void*)((u8*)DispatchChampionBallMarker + 0x3a0),
    (void*)((u8*)DispatchChampionBallMarker + 0x3d4),
    (void*)((u8*)DispatchChampionBallMarker + 0x45c),
    (void*)((u8*)DispatchChampionBallMarker + 0x51c),
    (void*)((u8*)DispatchChampionBallMarker + 0x68c),
    (void*)((u8*)DispatchChampionBallMarker + 0x6c4),
    (void*)((u8*)DispatchChampionBallMarker + 0x5c),
    (void*)((u8*)DispatchChampionBallMarker + 0xe4),
};

u32 lbl_801688C8[4] = {
    0x00010203, 0x04050607, 0x07060504, 0x03020100,
};

u32 lbl_801688D8[32] = {
    0x00000000, 0x00000100, 0x00800000, 0x00800100, 0x00800000, 0x00800100,
    0x01000000, 0x01000100, 0x01000000, 0x01000100, 0x01800000, 0x01800100,
    0x01800000, 0x01800100, 0x02000000, 0x02000100, 0x02000000, 0x02000100,
    0x02800000, 0x02800100, 0x02800000, 0x02800100, 0x03000000, 0x03000100,
    0x03000000, 0x03000100, 0x03800000, 0x03800100, 0x03800000, 0x03800100,
    0x04000000, 0x04000100,
};

u32 lbl_80168958[4] = {
    0x00000000, 0x00000100, 0x00000200, 0x00000000,
};

void *jumptable_80168968[10] = {
    (void*)((u8*)fn_8004DB6C + 0x4c),
    (void*)((u8*)fn_8004DB6C + 0x168),
    (void*)((u8*)fn_8004DB6C + 0x29c),
    (void*)((u8*)fn_8004DB6C + 0x2d0),
    (void*)((u8*)fn_8004DB6C + 0x318),
    (void*)((u8*)fn_8004DB6C + 0x380),
    (void*)((u8*)fn_8004DB6C + 0x3b8),
    (void*)((u8*)fn_8004DB6C + 0x408),
    (void*)((u8*)fn_8004DB6C + 0x44c),
    (void*)((u8*)fn_8004DB6C + 0x514),
};

u32 lbl_80168990[150] = {
    0x3e4ccccd, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00030000, 0x3e4ccccd, 0x3f8ccccd,
    0x3f800000, 0x3f866666, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00020000, 0x3e4ccccd, 0x3f666666, 0x3f800000, 0x3f666666,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00020000,
    0x3e4ccccd, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00020000, 0x3e4ccccd, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00020100, 0x3e4ccccd, 0x3f800000, 0x3f800000, 0x3f666666,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00020200,
    0x3e4ccccd, 0x3f8ccccd, 0x3f800000, 0x3f8ccccd, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00040000, 0x3e4ccccd, 0x3f800000,
    0x3f800000, 0x3f666666, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00020100, 0x3e4ccccd, 0x3f666666, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00020200,
    0x3e4ccccd, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00020000, 0x3e4ccccd, 0x3f8ccccd,
    0x3f800000, 0x3f8ccccd, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00020000, 0x3e4ccccd, 0x3f8ccccd, 0x3f800000, 0x3f8ccccd,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00020300,
    0x3e4ccccd, 0x3f666666, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00020200, 0x3e4ccccd, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00020100, 0x3e4ccccd, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00020000,
};

u32 lbl_80168BE8[140] = {
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x3f7ae148, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00000000, 0x00000000, 0x00000000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000, 0x3f7d70a4,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x3f7d70a4, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x3f828f5c, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000, 0x3f828f5c, 0x3f800000, 0x3f800000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f7ae148, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00000000, 0x00000000, 0x00000000, 0x3f7ae148, 0x3f800000,
    0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x00000000, 0x00000000, 0x00000000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000,
};

u32 lbl_80168E18[50] = {
    0x07c707f3, 0x07d3051e, 0x034502cc, 0x07ba0514, 0x02cc051f, 0x03ea066a,
    0x07fa0573, 0x032e06a0, 0x07f60838, 0x05120343, 0x06a007f6, 0x08380512,
    0x034307d7, 0x07b907de, 0x058b02d0, 0x07d707b9, 0x07de058b, 0x02d005d0,
    0x05cd07d3, 0x04110064, 0x05d005cd, 0x07d30411, 0x006404a1, 0x04a104a1,
    0x04600064, 0x04880480, 0x07d4045f, 0x006405f4, 0x072907ed, 0x07d90064,
    0x06020756, 0x07ef07da, 0x006407d6, 0x07da0771, 0x05050064, 0x07d607da,
    0x07710505, 0x00640809, 0x0827085b, 0x06100064, 0x07de07e3, 0x07c30623,
    0x00640778, 0x07c907d0, 0x04fd0064, 0x070a071e, 0x0a0c05db, 0x012c0565,
    0x050507ac, 0x04fd015d,
};

u32 lbl_80168EE0[75] = {
    0x3fa39581, 0x3fa04189, 0x3f358106, 0x0320ffff, 0x02580279, 0x3fa39581,
    0x3fa04189, 0x3f358106, 0x0320ffff, 0x02580279, 0x3fa3d70a, 0x3fa04189,
    0x3f333333, 0x0295ffff, 0x02580279, 0x3fa39581, 0x3fa04189, 0x3f358106,
    0x0320ffff, 0x02580279, 0x3fdba5e3, 0x3fc47ae1, 0x3f358106, 0x00fa03f8,
    0x02790279, 0x3fa8b439, 0x3fa51eb8, 0x3f360419, 0x0320ffff, 0x02580279,
    0x3f843958, 0x3fa04189, 0x3f358106, 0x0146ffff, 0x025800f1, 0x3f843958,
    0x3fb1cac1, 0x3f358106, 0x0141ffff, 0x025800f1, 0x3f843958, 0x3fa04189,
    0x3f374bc7, 0x010affff, 0x025800f1, 0x3f843958, 0x3ff2f1aa, 0x3f358106,
    0x0406ffff, 0x025800f1, 0x3f843958, 0x3fa04189, 0x3f358106, 0x012cffff,
    0x025800f1, 0x3fdba5e3, 0x3fc47ae1, 0x3f358106, 0x00fa03f8, 0x02790279,
    0x3f843958, 0x3fb1cac1, 0x3f358106, 0x0141ffff, 0x025800f1, 0x3fdba5e3,
    0x3fc47ae1, 0x3f358106, 0x00fa03f8, 0x02790279, 0x3fa39581, 0x3fa04189,
    0x3f358106, 0x0320ffff, 0x02580279,
};

u32 lbl_8016900C[8] = {
    0x3f99999a, 0x3f8ccccd, 0x3f866666, 0x3f800000, 0x3f666666, 0x3f4ccccd,
    0x3f400000, 0x3f333333,
};

/* Real s16[48][7] table, stride 0xE bytes (see
 * game/ActorEventHandlerCluster_80027300.c's MaybeUpdateLevelTallySoundAndCounter: `entry =
 * lbl_8016902C + listI[-2]*0xE`, then read as `(s16*)entry`). Field 0
 * looks like a packed bit-flag/counter word (values like 0x100/0x300/0x700);
 * fields 1-6 look like a graduated score/bonus scale (negative-to-positive
 * s16 deltas, e.g. -50/-30/-10/5/10/30/50/70/100/150/200) consistent with
 * MaybeUpdateLevelTallySoundAndCounter's own "pick sound + scale result by table value" logic.
 * Retyped here from a generic u32[168] once the existing extern/accessor
 * was found. */
s16 lbl_8016902C[48][7] = {
    {0, 0, 0, 0, 0, 0, 0},
    {1792, 30, 50, 10, 0, 0, 0},
    {0, 100, 50, 10, 0, 0, 0},
    {768, 30, 60, 0, 0, 0, 0},
    {256, 30, 0, 0, 0, 0, 0},
    {768, 30, 10, 0, 0, 0, 0},
    {768, 30, 30, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0},
    {256, 30, 0, 0, 0, 0, 0},
    {256, 30, 0, 0, 0, 0, 0},
    {256, 30, 0, 0, 0, 0, 0},
    {256, 50, 0, 0, 0, 0, 0},
    {0, 2, -5, 0, 0, 0, 0},
    {6151, -50, -30, -10, 5, 10, 0},
    {3075, -30, -10, 5, 10, 0, 0},
    {7171, -10, -5, 10, 30, 50, 0},
    {1, -30, 0, 0, 0, 0, 0},
    {1, -30, 0, 0, 0, 0, 0},
    {256, 30, 0, 0, 0, 0, 0},
    {256, 50, 0, 0, 0, 0, 0},
    {256, 30, 0, 0, 0, 0, 0},
    {15363, -30, -10, 10, 30, 50, 70},
    {256, 0, 0, 0, 0, 0, 0},
    {1, -30, 0, 0, 0, 0, 0},
    {2, 50, -30, 0, 0, 0, 0},
    {7681, -30, 30, 50, 70, 100, 0},
    {1, -30, 0, 0, 0, 0, 0},
    {768, 50, 100, 0, 0, 0, 0},
    {1, -50, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0},
    {0, -5, -10, 0, 0, 0, 0},
    {0, 10, 30, 50, 0, 0, 0},
    {768, 70, 30, 0, 0, 0, 0},
    {1, -30, 0, 0, 0, 0, 0},
    {7936, 10, 30, 50, 100, 200, 0},
    {0, 1, 20, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0},
    {1, -5, 0, 0, 0, 0, 0},
    {15873, -30, 30, 50, 70, 100, 150},
    {0, 10, 0, 0, 0, 0, 0},
    {0, 10, 50, 100, 0, 0, 0},
    {1, -50, 0, 0, 0, 0, 0},
};

u32 lbl_801692CC[69] = {
    0x03030000, 0x08000a02, 0x09010b02, 0x05050161, 0x15041602, 0x14041703,
    0x07070122, 0x0c010e00, 0x0d030f03, 0x09090203, 0x0b050804, 0x0a030900,
    0x0b0b0344, 0x10051300, 0x11021202, 0x04040585, 0x19001800, 0x1a001b03,
    0x0d0d0666, 0x14051701, 0x16011500, 0x0a0a0627, 0x0f000d01, 0x0e040c02,
    0x08080608, 0x0a010904, 0x0b030805, 0x0f0f0789, 0x19031804, 0x1a011b02,
    0x06060a4a, 0x13051204, 0x11011003, 0x0c0c0b6b, 0x17041400, 0x15051605,
    0x0e0e0b2c, 0x0d000f02, 0x0c050e03, 0x10100b4d, 0x13031203, 0x10011105,
    0x11ff0e8e, 0x19051803, 0x1a051b01, 0x04ff0f2f, 0x0f050e01, 0x0c000d04,
    0x0aff1070, 0x14021503, 0x16001700, 0x0cff1091, 0x18001b05, 0x1a021904,
    0x11ff1252, 0x13021004, 0x11001201, 0x10ff1333, 0x0d020f04, 0x0e050c04,
    0x06ff1394, 0x1b041802, 0x19021a04, 0x08ff1375, 0x16041403, 0x17051501,
    0x0eff1616, 0x0b040a05, 0x09030801,
};

u32 lbl_801693E0[5] = {
    0x00010203, 0x03040405, 0x05060607, 0x07080809, 0x090a0d0e,
};

u32 lbl_801693F4[80] = {
    0x00c00000, 0x00c10000, 0x00c20000, 0x00c30000, 0x00b20000, 0x00b30000,
    0x00b40000, 0x00b50000, 0x00500000, 0x00510000, 0x00520000, 0x00530000,
    0x00a90003, 0x00aa0009, 0x00ab00fa, 0x00ac0005, 0x00a90003, 0x00aa0009,
    0x00ab00fa, 0x00ac0005, 0x009f0258, 0x00a00002, 0x00a10007, 0x00a20514,
    0x009f0258, 0x00a00002, 0x00a10007, 0x00a20514, 0x00830001, 0x00840009,
    0x00850258, 0x008603e8, 0x00830001, 0x00840009, 0x00850258, 0x008603e8,
    0x00960006, 0x00970008, 0x00980190, 0x0099044c, 0x008d0007, 0x008e0000,
    0x008f0028, 0x009004b0, 0x0070001e, 0x00710000, 0x0072055a, 0x00790000,
    0x0070001e, 0x00710000, 0x0072055a, 0x00790000, 0x00630000, 0x00640000,
    0x00650000, 0x00660000, 0x00630000, 0x00640000, 0x00650000, 0x00660000,
    0x007a0000, 0x007b0000, 0x007c0000, 0x007d0000, 0x007a0000, 0x007b0000,
    0x007c0000, 0x007d0000, 0x00590000, 0x005a0010, 0x005b0000, 0x005c0000,
    0x00080000, 0x00090010, 0x000a0000, 0x000b0000, 0x00000000, 0x00010010,
    0x00020000, 0x00030000,
};

u32 lbl_80169534[8] = {
    0x011600f2, 0x010100e1, 0x00ca0117, 0x00f20101, 0x00e100ca, 0x011800f3,
    0x0103017c, 0x017c0000,
};

u32 lbl_80169554[3] = {
    0x01190100, 0x010800e3, 0x00db0000,
};

u32 lbl_80169560[3] = {
    0x00010002, 0x01000102, 0x02000201,
};

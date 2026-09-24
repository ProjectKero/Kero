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
#include "game/OpDispatchLevelDataField.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/fn_800478EC.h"
#include "game/fn_8003E43C.h"
#include "game/LanguageStringTables.h"
#include "game/MusicTrackTable.h"

#pragma force_active on

extern void fn_80035650(void);
extern void InitCtxSubtypeAndAllocExtraData(void);
extern void fn_800451CC(void);
extern void MaybeUpdateCourseSelectSelection(void);
extern void MaybeUpdateCourseSelectPlanetTilt(void);
extern void MaybeUpdateCourseSelectTransitionOut(void);
extern void MaybeUpdateCourseSelectHintCategoryBrowser(void);
extern void MaybeUpdateCourseSelectHintSubmenu(void);
extern void MaybeUpdateCourseSelectHintMenu(void);
extern void MaybeUpdateCourseSelectIdle(void);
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


/* Physically split out of game/sweep_data/sweep_data_80167448.c
 * (2026-09-24) so game/ActorEventHandlerCluster_8002A358.c could
 * claim its own jumptable_80167D18 sub-range - see
 * kero_switch_jumptable_ceiling_is_fixable memory for the general
 * recipe. Full preamble (#includes/externs) duplicated verbatim
 * from the original file rather than hand-pruned, since this file
 * has zero 'static' symbols (confirmed) so there's no
 * cross-TU-visibility risk from the duplication. */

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


#ifndef _DOLPHIN_BASE_PPCARCH
#define _DOLPHIN_BASE_PPCARCH

#include <dolphin/types.h>

#define HID0 1008
#define HID2 920
#define L2CR 1017
#define WPAR 921
#define MMCR0 952
#define MMCR1 956
#define PMC1 953
#define PMC2 954
#define PMC3 957
#define PMC4 958

#define MSR_IR 0x00000020 /* instruction relocate */
#define MSR_DR 0x00000010 /* data relocate */

#define HID0_ICE 0x00008000 /* Instruction cache enable */
#define HID0_DCE 0x00004000 /* Data cache enable */
#define HID0_SPD 0x00000200 /* Speculative cache access enable (0 enable) */

#define HID2_DCHERR 0x00800000 /* ERROR: dcbz_l cache hit */
#define HID2_DNCERR 0x00400000 /* ERROR: DMA access to normal cache */
#define HID2_DCMERR 0x00200000 /* ERROR: DMA cache miss error */
#define HID2_DQOERR 0x00100000 /* ERROR: DMA queue overflow */

#define L2CR_L2E 0x80000000 /* L2 Enable */
#define L2CR_L2I 0x00200000 /* Global invalidate */
#define L2CR_L2IP 0x00000001 /* L2 global invalidate in progress */

#define SRR1_DMA_BIT 0x00200000
#define SRR1_L2DP_BIT 0x00100000

/* real SDK FPSCR bit constants, verbatim (pikmin2 PPCArch.h) */
#define FPSCR_FX 0x80000000
#define FPSCR_FEX 0x40000000
#define FPSCR_VX 0x20000000
#define FPSCR_OX 0x10000000
#define FPSCR_UX 0x08000000
#define FPSCR_ZX 0x04000000
#define FPSCR_XX 0x02000000
#define FPSCR_VXSNAN 0x01000000
#define FPSCR_VXISI 0x00800000
#define FPSCR_VXIDI 0x00400000
#define FPSCR_VXZDZ 0x00200000
#define FPSCR_VXIMZ 0x00100000
#define FPSCR_VXVC 0x00080000
#define FPSCR_FR 0x00040000
#define FPSCR_FI 0x00020000
#define FPSCR_VXSOFT 0x00000400
#define FPSCR_VXSQRT 0x00000200
#define FPSCR_VXCVI 0x00000100
#define FPSCR_VE 0x00000080
#define FPSCR_OE 0x00000040
#define FPSCR_UE 0x00000020
#define FPSCR_ZE 0x00000010
#define FPSCR_XE 0x00000008
#define FPSCR_NI 0x00000004

u32 PPCMfmsr(void);
void PPCMtmsr(register u32 newMSR);
void PPCOrMsr(void);
u32 PPCMfhid0(void);
void PPCMthid0(register u32 newHID0);
u32 PPCMfl2cr(void);
void PPCMtl2cr(register u32 newL2cr);
void PPCMtdec(register u32 newDec);
void PPCSync(void);
void PPCHalt(void);
void PPCMtmmcr0(register u32 newMmcr0);
void PPCMtmmcr1(register u32 newMmcr1);
void PPCMtpmc1(register u32 newPmc1);
void PPCMtpmc2(register u32 newPmc2);
void PPCMtpmc3(register u32 newPmc3);
void PPCMtpmc4(register u32 newPmc4);
u32 PPCMffpscr(void);
void PPCMtfpscr(register u32 newFPSCR);
u32 PPCMfhid2(void);
void PPCMthid2(register u32 newhid2);
u32 PPCMfwpar(void);
void PPCMtwpar(register u32 newwpar);
void PPCEnableSpeculation(void);
void PPCDisableSpeculation(void);
void PPCSetFpIEEEMode(void);
void PPCSetFpNonIEEEMode(void);

union FpscrUnion {
    f64 f;
    struct {
        u32 fpscr_pad;
        u32 fpscr;
    } u;
};

#endif

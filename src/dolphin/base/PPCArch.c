#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>

#define __REGISTER register

asm u32 PPCMfmsr(void)
{
    nofralloc
    mfmsr r3
    blr
}

asm void PPCMtmsr(__REGISTER u32 newMSR)
{
    nofralloc
    mtmsr newMSR
    blr
}

asm u32 PPCMfhid0(void)
{
    nofralloc
    mfspr r3, HID0
    blr
}

asm void PPCMthid0(__REGISTER u32 newHID0)
{
    nofralloc
    mtspr HID0, newHID0
    blr
}

asm u32 PPCMfl2cr(void)
{
    nofralloc
    mfspr r3, L2CR
    blr
}

asm void PPCMtl2cr(__REGISTER u32 newL2cr)
{
    nofralloc
    mtspr L2CR, newL2cr
    blr
}

asm void PPCMtdec(__REGISTER u32 newDec)
{
    nofralloc
    mtdec newDec
    blr
}

asm void PPCSync(void)
{
    nofralloc
    sc
    blr
}

asm void PPCHalt(void)
{
    nofralloc
    sync
loop:
    nop
    li r3, 0
    nop
    b loop
}

asm void PPCMtmmcr0(__REGISTER u32 newMmcr0)
{
    nofralloc
    mtspr MMCR0, newMmcr0
    blr
}

asm void PPCMtmmcr1(__REGISTER u32 newMmcr1)
{
    nofralloc
    mtspr MMCR1, newMmcr1
    blr
}

asm void PPCMtpmc1(__REGISTER u32 newPmc1)
{
    nofralloc
    mtspr PMC1, newPmc1
    blr
}

asm void PPCMtpmc2(__REGISTER u32 newPmc2)
{
    nofralloc
    mtspr PMC2, newPmc2
    blr
}

asm void PPCMtpmc3(__REGISTER u32 newPmc3)
{
    nofralloc
    mtspr PMC3, newPmc3
    blr
}

asm void PPCMtpmc4(__REGISTER u32 newPmc4)
{
    nofralloc
    mtspr PMC4, newPmc4
    blr
}

asm u32 PPCMffpscr(void)
{
    nofralloc
    stwu r1, -0x18(r1)
    stfd f31, 0x10(r1)
    mffs f31
    stfd f31, 0x8(r1)
    lwz r3, 0xc(r1)
    lfd f31, 0x10(r1)
    addi r1, r1, 0x18
    blr
}

asm void PPCMtfpscr(__REGISTER u32 newFPSCR)
{
    nofralloc
    stwu r1, -0x20(r1)
    stfd f31, 0x18(r1)
    li r4, 0
    stw r4, 0x10(r1)
    stw newFPSCR, 0x14(r1)
    lfd f31, 0x10(r1)
    mtfsf 255, f31
    lfd f31, 0x18(r1)
    addi r1, r1, 0x20
    blr
}

asm u32 PPCMfhid2(void)
{
    nofralloc
    mfspr r3, HID2
    blr
}

asm void PPCMthid2(__REGISTER u32 newhid2)
{
    nofralloc
    mtspr HID2, newhid2
    blr
}

asm void PPCMtwpar(__REGISTER u32 newwpar)
{
    nofralloc
    mtspr WPAR, newwpar
    blr
}

asm void PPCDisableSpeculation(void)
{
    nofralloc
    mflr r0
    stw r0, 4(r1)
    stwu r1, -8(r1)
    bl PPCMfhid0
    ori r3, r3, HID0_SPD
    bl PPCMthid0
    lwz r0, 0xc(r1)
    addi r1, r1, 8
    mtlr r0
    blr
}

asm void PPCSetFpNonIEEEMode(void)
{
    nofralloc
    mtfsb1 29
    blr
}

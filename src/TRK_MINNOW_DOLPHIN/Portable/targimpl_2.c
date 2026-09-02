#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void TRKPostInterruptEvent(void);
extern void TRKRestoreExtended1Block(void);
extern void TRKSaveExtended1Block(void);
extern void TRKUARTInterruptHandler(void);
extern u8 gTRKCPUState[0x430];
extern u8 gTRKExceptionStatus[0x10];
extern u8 gTRKSaveState[0x94];
extern u16 TRK_saved_exceptionID;
extern void TRKInterruptHandlerEnableInterrupts(void);
extern void TRKExceptionHandler(u16 r3);

ASM u32 __TRK_get_MSR(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    mfmsr r3
    blr
#endif // clang-format on
}

ASM void __TRK_set_MSR(register u32 v) {
#ifdef __MWERKS__ // clang-format off
    mtmsr v
    blr
#endif // clang-format on
}

ASM void TRK_ppc_memcpy(register void *dest, register const void *src, register int n, register u32 param_4, register u32 param_5) {
#ifdef __MWERKS__ // clang-format off
    #define msr     r8
    #define byte    r9
    #define count   r10
    nofralloc

    mfmsr msr
    li count, 0

top_loop:
    cmpw count, n
    beq out_loop

    mtmsr param_5
    sync

    lbzx byte, count, src

    mtmsr param_4
    sync

    stbx byte, count, dest

    addi count, count, 1

    b top_loop
out_loop:
    mtmsr msr
    sync

    blr
    #undef count
    #undef byte
    #undef msr
#endif // clang-format on
}

ASM void TRKInterruptHandler(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0x8c(r2)
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    sth r3, 0(r2)
    cmpwi r3, 0x500
    bne LAB_int_dispatch
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, 0x42c(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, 0x42c(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq LAB_int_return
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, 0xc(r2)
    cmpwi r2, 1
    beq LAB_int_return
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, 0x9c(r2)
    b LAB_int_dispatch
LAB_int_return:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    lwz r3, 0x88(r2)
    mtcrf 0xff, r3
    lwz r3, 0xc(r2)
    lwz r2, 8(r2)
    rfi
LAB_int_dispatch:
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    lhz r3, 0(r2)
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    stw r0, 0(r2)
    stw r1, 4(r2)
    mfsprg r0, 1
    stw r0, 8(r2)
    sth r3, 0x2f8(r2)
    sth r3, 0x2fa(r2)
    mfsprg r0, 2
    stw r0, 0xc(r2)
    stmw r4, 0x10(r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, 0x80(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 1
    stb r3, 0xc(r2)
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0(r2)
    lwz r1, 4(r2)
    lwz r2, 8(r2)
    b TRKPostInterruptEvent
#endif // clang-format on
}

ASM void TRKExceptionHandler(u16 r3) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    sth r3, 8(r2)
    mfsrr0 r3
    stw r3, 0(r2)
    lhz r3, 8(r2)
    cmpwi r3, 0x200
    beq LAB_exc_advance
    cmpwi r3, 0x300
    beq LAB_exc_advance
    cmpwi r3, 0x400
    beq LAB_exc_advance
    cmpwi r3, 0x600
    beq LAB_exc_advance
    cmpwi r3, 0x700
    beq LAB_exc_advance
    cmpwi r3, 0x800
    beq LAB_exc_advance
    cmpwi r3, 0x1000
    beq LAB_exc_advance
    cmpwi r3, 0x1100
    beq LAB_exc_advance
    cmpwi r3, 0x1200
    beq LAB_exc_advance
    cmpwi r3, 0x1300
    beq LAB_exc_advance
    b LAB_exc_finish
LAB_exc_advance:
    mfsrr0 r3
    addi r3, r3, 0x4
    mtsrr0 r3
LAB_exc_finish:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 1
    stb r3, 0xd(r2)
    mfsprg r3, 3
    mtcrf 0xff, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
#endif // clang-format on
}

ASM void TRKSwapAndGo(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, 0(r3)
    mfmsr r0
    stw r0, 0x8c(r3)
    mflr r0
    stw r0, 0x80(r3)
    mfctr r0
    stw r0, 0x84(r3)
    mfxer r0
    stw r0, 0x88(r3)
    mfdsisr r0
    stw r0, 0x94(r3)
    mfdar r0
    stw r0, 0x90(r3)
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0(r2)
    cmpwi r2, 0
    beq L_1
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 1
    stb r3, 0x9c(r2)
    b TRKInterruptHandlerEnableInterrupts
L_1:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0
    stb r3, 0xc(r2)
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, 0x80(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 0xff, r29
    mtctr r30
    mtxer r31
    lmw r3, 0xc(r2)
    lwz r0, 0(r2)
    lwz r1, 4(r2)
    lwz r2, 8(r2)
    rfi
#endif // clang-format on
}

ASM void TRKInterruptHandlerEnableInterrupts(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0(r2)
    lwz r1, 4(r2)
    lwz r2, 8(r2)
    b TRKPostInterruptEvent
#endif // clang-format on
}

void TRKTargetSetInputPendingPtr(void *ptr) {
    gTRKState.inputPendingPtr = ptr;
}

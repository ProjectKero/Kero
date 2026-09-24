#include <dolphin/types.h>

extern void fn_800CBD38(void *arg);

/**
 * @brief Compute pointer arithmetic and call handler (84 bytes, 0x54)
 * 
 * Retail disassembly:
 *   stwu r1, -0x10(r1); mflr r0; stw r0, 0x14(r1); stw r31, 0xc(r1)
 *   mulli r31, r4, 0x3a0          <- r31 = r4 * 0x3A0
 *   stw r30, 8(r1); mr r30, r3   <- r30 = r3 (base pointer)
 *   lis r3, 1; addi r0, r3, -1    <- r0 = 0 (cleared)
 *   add r3, r30, r31              <- r3 = r30 + r31
 *   sth r0, 0x362(r3)             <- *(u16*)(r3 + 0x362) = 0
 *   bl 0x800cbd38                 <- call handler(r3)
 *   addi r0, r31, 0x70            <- r0 = r31 + 0x70
 *   add r3, r30, r0               <- r3 = r30 + r31 + 0x70
 *   stw r3, 0xc(r30)              <- *(void**)(r30 + 0xC) = computed ptr
 *   (restore and return)
 */
void fn_800ABF8C(void *base, void *offset_ptr) {
    extern void fn_800CBD38(void *arg);
    s32 scaled = (s32)offset_ptr * 0x3A0;
    void *computed;
    
    computed = (void*)((s32)base + scaled);
    *(u16*)((s32)computed + 0x362) = 0;
    fn_800CBD38(computed);
    *(void**)((s32)base + 0xC) = (void*)((s32)base + scaled + 0x70);
}

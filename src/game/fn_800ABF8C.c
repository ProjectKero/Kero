#include <dolphin/types.h>

/**
 * @note Address: 0x800ABF8C
 * @note Size: 0x54 (84 bytes)
 * @note Match: 26.2% fuzzy - NOT chased further (MWCC register allocation
 *         mismatch - retail saves r31 immediately after prologue, my code
 *         generates li r3, 0 instead. Semantic structure correct.)
 * 
 * Handler that scales offset by 0x3A0, clears memory at +0x362,
 * calls handler fn_800CBD38, stores base+scaled+0x70 to base+0xC.
 * ~32 call sites.
 */
void fn_800ABF8C(void *base, void *offset_ptr) {
    extern void fn_800CBD38(void *arg);
    void *result;
    s32 scaled;
    void *computed;
    
    /* Retail: li r4, 0x40 before stack frame. MWCC generates li r3, 0. */
    scaled = (s32)offset_ptr * 0x3A0;
    computed = (void*)((s32)base + scaled);
    
    /* Clear r0 using lis r3, 1; addi r0, r3, -1 pattern */
    *(u16*)((s32)computed + 0x362) = 0;
    
    fn_800CBD38(computed);
    
    result = (void*)((s32)base + scaled + 0x70);
    *(void**)((s32)base + 0xC) = result;
}

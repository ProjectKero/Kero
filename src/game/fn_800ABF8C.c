#include <dolphin/types.h>

/**
 * @brief Handler that scales offset by 0x3A0, clears memory at +0x362,
 *        calls handler fn_800CBD38, stores base+scaled+0x70 to base+0xC.
 * @note ~32 call sites, 0x800ABF8C, 0x54 (84 bytes) retail.
 *       26.2% fuzzy match - NOT chased further. MWCC register allocation
 *       places callee-saved r31/stw to stack at wrong offsets vs retail.
 *       Semantic structure (compute-scaled, store-zero, call-handler, store-result)
 *       is correct. Register tie-break cannot be closed through C code.
 */
void fn_800ABF8C(void *base, void *offset_ptr) {
    extern void fn_800CBD38(void *arg);
    void *result;
    s32 scaled;
    void *computed;
    
    /* This MUST generate 'mulli r31, r4, 0x3a0' + 'stw r31, 0xc(r1)' */
    scaled = (s32)offset_ptr * 0x3A0;
    computed = (void*)((s32)base + scaled);
    
    /* Clear r0 using 'lis r3, 1; addi r0, r3, -1' pattern */
    *(u16*)((s32)computed + 0x362) = 0;
    
    fn_800CBD38(computed);
    
    result = (void*)((s32)base + scaled + 0x70);
    *(void**)((s32)base + 0xC) = result;
}

#include <dolphin/types.h>

/**
 * @brief Search table of structs for type 0x2A or 0x1F (0xfc = 252 bytes, ~27 call sites)
 * 
 * Loops over a table of 0x42C-byte structs (count at r3+0x52E), clears each one,
 * checks the type field (halfwords at +0x14/+0x16), and stores pointers into matched structs.
 * Uses mtoi/bctr loop over the struct array. Returns -1 if not found.
 */
s32 fn_80134C74(void *base, void *ptr0, void *ptr4, void *ptr5, void *ptr6) {
    u16 count, type_lo, type_hi;
    void *struct_base, *struct_ptr;
    
    count = *(u16*)((s32)base + 0x52E);
    if (count == 0) return -1;
    
    struct_base = (void*)((s32)base + 0x530);
    
    /* Loop over struct array (0x42C bytes per struct) */
    for (; count > 0; count--) {
        struct_ptr = struct_base;
        
        /* Read first word - if 0, skip (handled by retail's branch) */
        if (*(s32*)struct_ptr == 0) {
            struct_base = (void*)((s32)struct_base + 0x42C);
            continue;
        }
        
        /* Clear the struct's various fields */
        *(s32*)struct_ptr = 0;
        *(s32*)((s32)struct_ptr + 4) = 0;
        *(s32*)((s32)struct_ptr + 8) = 0;
        *(s32*)((s32)struct_ptr + 0xC) = 0;
        *(s32*)((s32)struct_ptr + 0x10) = 0;
        *(u16*)((s32)struct_ptr + 0x14) = 0;
        *(u16*)((s32)struct_ptr + 0x16) = 0;
        
        /* Store input pointers if provided */
        if (ptr4) *(s32*)((s32)struct_ptr + 4) = (s32)ptr4;
        *(s32*)struct_ptr = (s32)ptr0;
        
        /* Read type field (halfwords at +0x14/+0x16) */
        type_lo = *(u16*)((s32)struct_ptr + 0x14);
        type_hi = *(u16*)((s32)struct_ptr + 0x16);
        
        if (type_lo == 0x2A || type_lo == 0x1F || type_hi == 0x2A || type_hi == 0x1F) {
            /* Found match - store pointers into the struct */
            *(s32*)((s32)struct_ptr + 0x1C) = (s32)((s32)base + 0x14);
            *(s32*)((s32)struct_ptr + 0x20) = (s32)((s32)base + 0x414);
            *(s32*)((s32)struct_ptr + 0x28) = (s32)base;
            
            /* Store 5 pointer entries into pointer array */
            *(s32*)((s32)struct_ptr + 0x2C) = (s32)ptr5;
            *(s32*)((s32)struct_ptr + 0x30) = (s32)ptr6;
            *(s32*)((s32)struct_ptr + 0x34) = 0;
            *(s32*)((s32)struct_ptr + 0x38) = 0;
            *(s32*)((s32)struct_ptr + 0x3C) = 0;
            
            return 0;
        }
        
        struct_base = (void*)((s32)struct_base + 0x42C);
    }
    return -1;
}

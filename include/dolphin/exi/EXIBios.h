#ifndef _DOLPHIN_EXI_EXIBIOS
#define _DOLPHIN_EXI_EXIBIOS

#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>

/* Everything in this file is a verbatim real-SDK match against pikmin2's
 * exi.h (byte-identical SDK build, see kero_pikmin2_sdk_match memory) unless
 * a comment says otherwise; the EXI_MEMORY_CARD_x / EXI_FREQ_x / etc device
 * and frequency constants below come from OSExpansion.h instead. */

typedef void (*EXICallback)(s32 chan, OSContext* context);

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    vu32 state;
    int immLen;
    u8* immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    int items;
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

void EXIInit(void);
BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);
BOOL EXIImmEx(s32 chan, void* buf, s32 len, u32 type);
BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);
BOOL EXISync(s32 chan);
BOOL EXIClearInterrupts(s32 chan, BOOL clearExiBit, BOOL clearTcBit, BOOL clearExtBit);
EXICallback EXISetExiCallback(s32 chan, EXICallback callback);
BOOL EXIAttach(s32 chan, EXICallback callback);
BOOL EXIDetach(s32 chan);
BOOL EXISelect(s32 chan, u32 dev, u32 freq);
BOOL EXIDeselect(s32 chan);
BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback);
BOOL EXIUnlock(s32 chan);
u32 EXIGetState(s32 chan);
s32 EXIGetID(s32 chan, u32 dev, u32* id);
BOOL EXIProbe(s32 chan);
s32 EXIProbeEx(s32 chan);
char* EXIGetTypeString(u32 type);

#define EXI_MEMORY_CARD_59  0x00000004
#define EXI_MEMORY_CARD_123 0x00000008
#define EXI_MEMORY_CARD_251 0x00000010
#define EXI_MEMORY_CARD_507 0x00000020
#define EXI_MEMORY_CARD_1019 0x00000040
#define EXI_MEMORY_CARD_2043 0x00000080
#define EXI_USB_ADAPTER 0x01010000
#define EXI_NPDP_GDEV   0x01020000
#define EXI_MODEM         0x02020000
#define EXI_ETHER         0x04020200
#define EXI_ETHER_VIEWER  0x04220001
#define EXI_STREAM_HANGER 0x04130000
#define EXI_MARLIN 0x03010000
#define EXI_IS_VIEWER 0x05070000

#define EXI_FREQ_1M  0
#define EXI_FREQ_2M  1
#define EXI_FREQ_4M  2
#define EXI_FREQ_8M  3
#define EXI_FREQ_16M 4
#define EXI_FREQ_32M 5

#define EXI_READ  0
#define EXI_WRITE 1

#define EXI_STATE_IDLE     0x00
#define EXI_STATE_DMA      0x01
#define EXI_STATE_IMM      0x02
#define EXI_STATE_BUSY     (EXI_STATE_DMA | EXI_STATE_IMM)
#define EXI_STATE_SELECTED 0x04
#define EXI_STATE_ATTACHED 0x08
#define EXI_STATE_LOCKED   0x10

#define EXI_MAX_DEV  3
#define EXI_MAX_CHAN 3
#define EXI_REG_MAX  5

#define EXI_0CR(tstart, dma, rw, tlen) ((((u32)(tstart)) << 0) | (((u32)(dma)) << 1) | (((u32)(rw)) << 2) | (((u32)(tlen)) << 4))
#define EXIREG(chan, idx) (__EXIRegs[((chan) * EXI_REG_MAX) + (idx)])
#define EXI_CPR_CS(x)  ((1u << (x)) << 7)
#define EXI_CPR_CLK(x) ((x) << 4)

extern vu32 __EXIRegs[16] AT_ADDRESS(0xCC006800);
/* AT_ADDRESS applied here too now (see dolphin/os.h's own comment on
 * __OSDeviceCode for why a bare extern is wrong: AT_ADDRESS's bitfield hack
 * is a per-TU codegen hint, not just a linker-visible attribute) - currently
 * has no observable effect since EXIBios.c is this symbol's only consumer
 * and sees its own real (non-extern) AT_ADDRESS-annotated definition
 * directly, but a future 2nd consumer would otherwise hit the same
 * sda21-vs-fixed-address bug __OSDeviceCode did. */
extern s32 __EXIProbeStartTime[2] AT_ADDRESS(0x800030C0);

#endif

#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>

extern void fn_8012EE24(int);
extern void fn_8012822C(void);
extern void fn_80134584(void);
extern void fn_800E3650(void);
extern void fn_800ECD68(void* buf, unsigned long size);
extern const unsigned long lbl_802A3DB8;

void GameInit(void)
{
    OSInit();
    DVDInit();
    VIInit();

    OSInitFastCast();

    fn_8012EE24(4);
    fn_8012822C();
    fn_80134584();
    fn_800E3650();

    {
        unsigned long local = lbl_802A3DB8;
        fn_800ECD68(&local, 0xFFFFFF);
    }
}

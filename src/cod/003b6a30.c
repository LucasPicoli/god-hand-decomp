/* ee-2.9-991111 matched TU. */
#include "godhand/eetypes.h"
#include "godhand/eeKernel.h"
#include "godhand/timerCounter.h"
#include "godhand/newlibString.h"
#include "godhand/eeRegs.h"

extern TimerCounter D_00781C40[128];

extern void _InitAlarm(void);
extern int AddIntcHandler2(int, void *, int, int);
extern int func_003B0740(int);    /* EnableIntc */

__attribute__((section(".text.InitTimer")))
int InitTimer(int mode)
{
    int i;
    int hid;
    int intr;
    u_int m;

    if (D_003FBE90.intcHandler >= 0) {
        return 0x80008001;
    }
    D_003FBE90.overflow = 0;
    D_003FBE90.used = 0;
    func_003A52F0(D_00781C40, 0, 0x2000);
    D_003FBE90.free = D_00781C40;
    for (i = 0; i < 128; i++) {
        D_00781C40[i].next = &D_00781C40[i + 1];
    }
    D_00781C40[127].next = 0;
    _InitAlarm();
    hid = AddIntcHandler2(0xB, cbTimerHandler, 0, 0);
    if (hid < 0) {
        return 0x80009021;
    }
    D_003FBE90.intcHandler = hid;
    intr = DIntr();
    m = T2_MODE;
    m = (m & 0xFFFFFFFC) | mode;
    m |= 0x300;
    if (!(m & 0x80)) {
        SetT2_B0001000_3B6A00(0);
        m |= 0xC80;
        SetT2_B0001020_3B6A20(0xFFFF);
    }
    SetT2_B0001010_3B6A10(m);
    func_003B0740(0xB);
    if (intr) EIntr();
    return 0;
}

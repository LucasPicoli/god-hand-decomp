/* ee-2.9-991111 TU. SetNextComp (libkernel timer): program the T2 compare register for the earliest pending alarm, or a short retry when it is already due. */
#include "godhand/eetypes.h"
#include "godhand/timerCounter.h"
#include "godhand/eeRegs.h"

__attribute__((section(".text.SetNextComp")))
void SetNextComp(unsigned long now)
{
    TimerCounter *a;
    u_long t0;
    u_long t1;
    u_int mode;

    a = D_003FBE90.head;
    if (D_003FBE90.handling >= 0)
        return;
    mode = T2_MODE;
    if (a == 0) {
        SetT2_B0001020_3B6A20(0);
        SetT2_B0001010_3B6A10(mode & ~T_MODE_OVFF);
        return;
    }
    t0 = alarmDue(a);
    for (a = a->next; a != 0; a = a->next) {
        t1 = alarmDue(a);
        if (t1 < t0 + 0x7333)
            t0 = t1;
        else
            break;
    }
    if ((long)(t0 - now) < 0x7333) {
        SetT2_B0001020_3B6A20(T2_COUNT + (int)(0x7333UL >> ((mode & 3) << 2)));
        SetT2_B0001010_3B6A10(mode & ~T_MODE_OVFF);
        return;
    }
    SetT2_B0001010_3B6A10(mode & ~T_MODE_OVFF);
    SetT2_B0001020_3B6A20((int)(t0 >> ((mode & 3) << 2)));
}

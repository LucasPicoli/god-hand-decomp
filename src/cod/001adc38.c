/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/cGameObj.h"

extern int ClearField5B4IfFlagUnset_1B76B0(int a0);
extern void func_001B76D8(void *a0);
extern float cEmManage_GetSpeedRate(void *a0);
extern char D_005864F0[];

/* One phase entry: this-adjust, method index (or negative: inline handler), table offset in the object. */
typedef struct PhaseEnt {
    short adjust;                       /* 0x00 */
    short index;                        /* 0x02 */
    short tableOff;                     /* 0x04 */
    short unk06;
} PhaseEnt;
typedef struct PhaseTable { PhaseEnt e[1]; } PhaseTable;

extern PhaseTable D_003BDC50;

/* Phase tick: scale the global speed rate by D_00747A14 into the object, run the handler the state byte's table entry names (from a method table found through the object, or inline), then the shared post-update steps. */
__attribute__((section(".text.EmPhaseScroll_update")))
void EmPhaseScroll_update(void *a0)
{
    cGameObj *s0 = a0;
    char *e;
    int i8;
    int f0;
    float rate;
    int type; int arg; int (*fp)(int); long entry;
    if (ClearField5B4IfFlagUnset_1B76B0((int)s0) == 0) return;
    rate = cEmManage_GetSpeedRate(D_005864F0) * D_00747A14;
    s0->speedRate = rate;
    i8 = s0->mode * 8;
    e = (char *)&D_003BDC50 + i8;
    type = *(short *)(e + 2);
    if (type >= 0) {
        int base = *(int *)((char *)s0 + *(short *)(e + 4));
        entry = *(long *)(base + type * 8 - 8);
        fp = (int (*)(int))(int)(entry >> 32);
    } else {
        fp = *(int (**)(int))((char *)&D_003BDC50 + i8 + 4);
    }
    f0 = D_003BDC50.e[s0->mode].adjust;
    if (type >= 0)
        arg = (short)entry + f0;
    else
        arg = f0;
    fp((int)((char *)s0 + arg));
    func_002A87E8(s0, 0);
    func_001B76D8(s0);
}

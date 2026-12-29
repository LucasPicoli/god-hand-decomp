/* cygnus-2.96: fill an ADXT record from the global parameters and push the handle's frame-rate and
 * time conditions into its timer object. */
#include "godhand/sftim.h"

extern void UTY_InitTmr(int v);
extern void sfadxt_CopyData(void *a0, int a1, int a2, int *a3);

__attribute__((section(".text.sfadxt_InitInf")))
int sfadxt_InitInf(SftimHn *hn, SfdAdxt *ax)
{
    long t[4][2];

    if (D_00760D90.buf08 == 0 || D_00760D90.buf18 == 0)
        return SFLIB_SetErr(0, 0xFF000C06);
    ax->para = D_00760D90;
    ax->adxt = 0;
    ax->sj = 0;
    ax->f24 = -1;
    ax->f28 = 1;
    ax->f2C = 0;
    ax->f30 = 0;
    ax->f34 = 0;
    ax->lead = 0;
    ax->step = sfadxt_CopyData;
    ax->f40 = 0;
    ax->svrFreq = -1;
    ax->f48 = 0;
    ax->f4C = 0;
    t[0][0] = GetArrayElemA0C_35A1C8(hn, 0x3F);
    t[0][1] = 1000000;
    t[1][0] = GetArrayElemA0C_35A1C8(hn, 0x40);
    t[1][1] = 1000000;
    t[2][0] = GetArrayElemA0C_35A1C8(hn, 0x41);
    t[2][1] = 1000000;
    t[3][0] = GetArrayElemA0C_35A1C8(hn, 0x42);
    t[3][1] = 1000000;
    SFTST_Create(&hn->tim.tst);
    Obj35C0_SetField_0_C4C0(&hn->tim.tst, GetArrayElemA0C_35A1C8(hn, 0x48));
    Obj35C0_CopyPair_138_C4C8(&hn->tim.tst, t[0]);
    Obj35C0_CopyPair_148_C4E0(&hn->tim.tst, t[1]);
    Obj35C0_CopyPair_158_C4F8(&hn->tim.tst, t[2]);
    Obj35C0_CopyPair_168_C510(&hn->tim.tst, t[3]);
    Obj35C0_SetField10_IfPositive_C528(&hn->tim.tst, GetArrayElemA0C_35A1C8(hn, 0x3E));
    UTY_InitTmr(GetArrayElemA0C_35A1C8(hn, 0x3D));
    return 0;
}

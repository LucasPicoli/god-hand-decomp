/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"

/* Add up the work sizes prm needs into *size. The function and its name are our guess. */
static __inline__ void mwply_SumWorkSfd(MwsfdCrePrm *prm, int *size)
{
    int sbuf, abuf, vbuf, wk1, wk2, wk3;
    int frm0, frm1;
    int size0, size1, size2;
    int others;
    int fnameSize;
    int frm;
    mwsfcre_CalcWorkStmBuf(prm, &sbuf, &abuf, &vbuf, &wk1, &wk2, &wk3);
    mwsfcre_CalcWorkFrmBuf(prm, &frm0, &frm1);
    others = func_00342E50(prm, &size0, &size1, &size2);
    fnameSize = func_00342E80();
    *size = abuf + vbuf;
    *size += wk1;
    *size += 0x40;
    *size += others;
    *size += sbuf + wk2;
    frm = frm0 + 0x40;
    frm += frm1 + wk3;
    *size += frm;
    *size += fnameSize;
}

/* The work size a handle created with prm needs. */
__attribute__((section(".text.mwPlyCalcWorkSfd")))
int mwPlyCalcWorkSfd(MwsfdCrePrm *prm)
{
    int size;
    mwply_SumWorkSfd(prm, &size);
    return size + 0x800;
}

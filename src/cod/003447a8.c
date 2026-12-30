/* cygnus-2.96: func_003447A8, Sofdec header analysis: clears the header info, then (in the standby
 * state) reads the stream header and fills the info block; returns 1 on success, 0 otherwise. */
#include "godhand/mwsfd.h"
#include "godhand/globals.h"
#include "godhand/newlibString.h"
#include "godhand/mwsfPlay.h"
extern void mwsffrm_SetFrmApi(MwsfdHn *m, int stat);
extern void *mwPlyGetSfdHn(MwsfdHn *m);
extern int SFD_GetIdFrm(void *buf, int *size, int *hdrsize);
extern void mwsffrm_SaveFrmDetail(MwsfdHn *m, int hdrsize);
extern void func_00344948(MwsfdHn *m, int hdrsize, MwsfPlayRec *inf);
extern void mwsffrm_CheckAinf(MwsfdHn *m, MwsfPlayRec *inf);

__attribute__((section(".text.func_003447A8")))
int func_003447A8(MwsfdHn *m, int *size, MwsfPlayRec *inf)
{
    int hdrsize;
    int stat;
    void *buf;
    int ret;

    func_003A52F0(inf, 0, sizeof(MwsfPlayRec));
    inf->w00 = 0;
    inf->unk04 = -1;
    *size = -1;
    stat = GetField0OrZero_346828(m);
    if (stat != 1) {
        MWSFSVM_Error(D_004577D0);
        return 0;
    }
    mwsffrm_SetFrmApi(m, 2);
    buf = mwPlyGetSfdHn(m);
    if (buf == 0)
        return 0;
    ret = SFD_GetIdFrm(buf, size, &hdrsize);
    if (ret != stat)
        return ret;
    m->hdrSize = hdrsize;
    mwsffrm_SaveFrmDetail(m, hdrsize);
    func_00344948(m, hdrsize, inf);
    inf->unk04 = *size;
    m->stmNo = inf->stm;
    mwsffrm_CheckAinf(m, inf);
    return 1;
}

/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/IopXfer.h"
#include "godhand/mwsfd.h"
#include "godhand/adxfObj.h"
#include "godhand/sfmpsDec.h"

extern signed char D_003DED70[];

__attribute__((section(".text.MWSFPLY_ReqStartAfs")))
void MWSFPLY_ReqStartAfs(MwsfdHn *mw, int patid, int fid) {
    int dir, ofst, nsct;
    if (ADXF_GetFnameRangeEx(patid, fid, mw->fname, &dir, &ofst, &nsct) == 0) {
        mw->dir = dir;
        mw->ofst = ofst;
        mw->nsct = nsct;
        mw->startReq = 1;
    } else {
        MWSFSVM_Error(D_00458168);
    }
}

__attribute__((section(".text.adxf_AllocAdxFs")))
AdxfObj *adxf_AllocAdxFs(void) {
    AdxfObj *r;
    int i;
    r = 0;
    for (i = 0; i < ADXFOBJ_NUM; i++) {
        if (D_003EAEC8[i].used == 0) {
            r = &D_003EAEC8[i];
            break;
        }
    }
    return r;
}

__attribute__((section(".text.sfmps_ShortSupply")))
void sfmps_ShortSupply(SftimHn *hn, int *out)
{
    SfdChIds *ch = &hn->ch;
    SfdSjTbl *tbl = (SfdSjTbl *)ch->sjTbl;
    int r;
    int res;

    r = SFBUF_GetTermFlg(hn, ch->sj);
    if (r == 1) {
        sfmps_SetTermDst(hn, tbl->f3C);
        res = 1;
    } else {
        res = 0;
    }
    if (out != 0)
        *out = res;
}

__attribute__((section(".text.mfci_alloc")))
signed char *mfci_alloc(void) {
    signed char *result;
    int i;
    result = 0;
    for (i = 0; i < 0x28; i++) {
        if (D_003DED70[i * 0x38] == 0) {
            result = &D_003DED70[i * 0x38];
            break;
        }
    }
    return result;
}

__attribute__((section(".text.DTX_Finish")))
void DTX_Finish(void) {
    IopXfer *p;
    int i;
    int one;
    if (--D_003D84BC == 0) {
        one = 1;
        p = D_003D84C0;
        i = 15;
        do {
            if (p->used == one) {
                DTX_Destroy(p);
            }
            i--;
            p++;
        } while (i >= 0);
    }
}

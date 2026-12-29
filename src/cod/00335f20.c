#include "godhand/globals.h"
#include "godhand/lsc.h"
#include "godhand/devPath.h"

extern int ADXSTM_StopNw(void *h);
extern int ADXSTM_ReleaseFileNw(void *h);
extern int ADXSTM_BindFileNw(void *h, char *fname, void *dir, int ofst, int fsct);
extern void ADXSTM_SetEos(void *h, int a);
extern int func_00328C80(void *h, int a, int b);
extern int func_003280D8(void *h, int a);
extern int func_003281C8(void *h);

__attribute__((section(".text.lsc_StatWait")))
void lsc_StatWait(LSC_OBJ *lsc)
{
    LSC_SINFO *si = &lsc->sinfo[lsc->rpos];
    char *name;
    unsigned int len;
    unsigned int i;
    int sum;

    if (lsc->nstm > 0) {
        ADXSTM_StopNw(lsc->fp);
        ADXSTM_ReleaseFileNw(lsc->fp);
        name = si->fname;
        len = strlen(name);
        sum = 0;
        for (i = 0; i < len; i++) {
            sum += (unsigned char)name[i];
        }
        if (sum != si->namesum) {
            LSC_CallErrFunc(D_00455000, si->fname, len, sum);
            return;
        }
        ADXSTM_BindFileNw(lsc->fp, si->fname, si->dir, si->ofst, si->fsct);
        ADXSTM_SetEos(lsc->fp, si->fsct);
        lsc->fsct = si->fsct;
        si->rdsct = 0;
        lsc->rdflg = 0;
        func_00328C80(lsc->fp, lsc->bufmin, lsc->bsize);
        func_003280D8(lsc->fp, 0);
        func_003281C8(lsc->fp);
        lsc->rdflg = 1;
        si->stat = LSC_SI_STARTED;
    }
}

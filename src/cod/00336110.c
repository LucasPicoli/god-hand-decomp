/* cygnus-2.96: lsc_StatEnd, takes the finished entry off the ring; when the ring empties it calls
 * the status callback and goes idle, and with lpflg 1 it queues the same entry again. Without a
 * stream it does nothing (0x336144). */
#include "godhand/lsc.h"

extern void LSC_CallStatFunc(void);

__attribute__((section(".text.lsc_StatEnd")))
void lsc_StatEnd(LSC_OBJ *lsc)
{
    char *fname = 0;
    int ofst = 0, fsct = 0;
    void *dir = 0;

    if (lsc->fp == 0)
        return;
    if (lsc->lpflg == 1) {
        LSC_SINFO *si = &lsc->sinfo[lsc->rpos];
        ofst = si->ofst;
        fname = si->fname;
        dir = si->dir;
        fsct = si->fsct;
    }
    lsc->rpos = (lsc->rpos + 1) % LSC_SINFO_NUM;
    if (--lsc->nstm <= 0) {
        LSC_CallStatFunc();
        lsc->stat = LSC_ST_IDLE;
    }
    if (lsc->lpflg == 1)
        func_00335638(lsc, fname, dir, ofst, fsct);
}

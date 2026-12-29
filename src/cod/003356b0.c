/* cygnus-2.96 matched TU. */
#include "godhand/lsc.h"
#include "godhand/devPath.h"

#define LSC_SID_MAX 0x7FFFFFFF

/* Queue sectors ofst to ofst + fsct of fname (looked up in dir) at the ring's wpos, and make the
 * object busy if it was idle. Returns the entry's sid, the previous entry's plus 1 (0 after
 * 0x7FFFFFFF), or -1 if lsc or fname is null or the ring is full; a null lsc or fname is also
 * reported. */
__attribute__((section(".text.LSC_EntryFileRange")))
int LSC_EntryFileRange(LSC_OBJ *lsc, char *fname, void *dir, int ofst, int fsct)
{
    LSC_SINFO *si;
    int last;
    int sid;
    unsigned int len;
    unsigned int i;

    if (lsc == 0) {
        LSC_CallErrFunc(D_00454C18);
        return -1;
    }
    if (lsc->nstm >= LSC_SINFO_NUM)
        return -1;
    if (fname == 0) {
        LSC_CallErrFunc(D_00454C48, fname);
        return -1;
    }
    si = &lsc->sinfo[lsc->wpos];
    si->fname = fname;
    last = (lsc->wpos + LSC_SINFO_NUM - 1) % LSC_SINFO_NUM;
    sid = lsc->sinfo[last].sid == LSC_SID_MAX ? 0 : lsc->sinfo[last].sid + 1;
    si->sid = sid;
    len = strlen(fname);
    si->namesum = 0;
    for (i = 0; i < len; i++)
        si->namesum += (unsigned char)fname[i];    /* cast: retail loads it unsigned, 0x3357A8 */
    si->dir = dir;
    si->ofst = ofst;
    si->fsct = fsct;
    si->stat = LSC_SI_QUEUED;
    si->rdsct = 0;
    lsc->wpos = (lsc->wpos + 1) % LSC_SINFO_NUM;
    lsc->nstm++;
    if (lsc->stat == LSC_ST_IDLE)
        lsc->stat = LSC_ST_BUSY;
    return sid;
}

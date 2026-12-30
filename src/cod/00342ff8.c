/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

/* Fill in a supply record. The function and its name are our guess. */
static __inline__ void mwsfcre_SetSupInfo(SupInfo *q, SupKind kind, SjObj *sj, unsigned int buf,
                                          int size, int extra)
{
    q->f0 = kind;
    q->sj = sj;
    q->buf = buf;
    q->size = size;
    q->extra = extra;
    q->f14 = 0;
}

__attribute__((section(".text.MWSFCRE_SetSupplySj")))
void MWSFCRE_SetSupplySj(MwsfdHn *mw)
{
    SupInfo q;
    SjObj *sj = mw->playSj;
    SftimHn *sfd = mw->sfd;
    if (sj == 0)
        return;
    if (sj == mw->sub1E0) {
        mwsfcre_SetSupInfo(&q, SUP_KIND_1, sj, mw->sub1E0Buf, mw->sub1E0Size, 0);
    } else if (sj == mw->inputSj) {
        mwsfcre_SetSupInfo(&q, SUP_KIND_RING, sj, (unsigned int)mw->stmBuf,
                           mw->stmBufSize, mw->stmExtra);
    } else {
        mwsfcre_SetSupInfo(&q, mw->sjKind, sj, mw->sjBuf, mw->sjSize, mw->sjExtra);
    }
    if (SFD_SetSupplySj(sfd, &q) != 0) {
        MWSFLIB_SetErrCode(-0x138);
        MWSFSVM_Error(D_00457208);
    }
}

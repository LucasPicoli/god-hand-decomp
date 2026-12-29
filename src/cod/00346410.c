/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/criCbTbl.h"

extern int *GetD003EC7E0_3452B0(int a0);
extern int GetD003EE078_3463F8(void);
extern void (*D_003EE07C)(int, int);
extern int D_00760D84;
extern int WaitSema(int sema);
extern int SignalSema(int sema);

/* MATCH via cygnus-2.96. */

__attribute__((section(".text.MWSFD_SetReqSvrBdrHn")))
void MWSFD_SetReqSvrBdrHn(int a0, int a1) {
    int *p = GetD003EC7E0_3452B0(a0);
    if (a0 != 0) {
        *(int *)(a0 + 0x5C) = a1;
    }
    *(int *)((char *)p + 0x24) = a1;
}

/* MATCH via cygnus-2.96. */

__attribute__((section(".text.sfmpv_AddRtotSj")))
void sfmpv_AddRtotSj(SftimHn *hn, int n) {
    SFBUF_AddRtotSj(hn, hn->mpv.ch, n);
    hn->rtotSj += n;
}

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.MWSFD_ExecSetSprCbFn")))
void MWSFD_ExecSetSprCbFn(int a0) {
    int v0 = GetD003EE078_3463F8();
    void (*f)(int, int) = D_003EE07C;
    if (f) {
        f(a0, v0);
    }
}

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.MWSFSVM_EntryIdVfunc")))
void MWSFSVM_EntryIdVfunc(int no, void *func, void *obj, void *name) {
    func_0033BA10(2, no, func, obj, name);
    D_00760D84 = no;
}

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.sfhds_SetHdrSeek")))
void sfhds_SetHdrSeek(SftimHn *hn) {
    SfdHdInf *p = (SfdHdInf *)sfhds_GetHd(hn);
    if (p != 0) {
        sfhds_CopyFhd(p, &hn->hdr);
    }
}

/* MATCH via cygnus-2.96. */


__attribute__((section(".text.viBufFlush")))
void viBufFlush(ViBuf *b) {
    WaitSema(b->sema);
    b->wr = ((b->wr + 0x803) / 0x800) * 0x800;
    SignalSema(b->sema);
}

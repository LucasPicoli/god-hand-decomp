/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern SjObj *func_003395A0(void *buf, int size, int extra);
extern void Forward3443E0_3443C8(void *a0);

/* MATCH via cygnus-2.96 +drop-freorder. */

__attribute__((section(".text.sfmps_RingAddRead")))
int sfmps_RingAddRead(SftimHn *hn, int n) {
    int r = SFBUF_RingAddRead(hn, hn->ch.sj, n);
    if (r == 0) {
        hn->readPos += n;
    }
    return r;
}

/* MATCH via cygnus-2.96 +drop-freorder. */





__attribute__((section(".text.MWSFTAG_CreateAinfSj")))
SjObj *MWSFTAG_CreateAinfSj(MwsfdHn *mw) {
    SjObj *sj;
    if (MWSFTAG_IsUseAinfSj(&mw->prm) != 1)
        return 0;
    sj = func_003395A0(mw->tagBuf, mw->tagBufSize, 0);
    if (sj != 0)
        return sj;
    MWSFSVM_Error(D_00458C68);
    Forward3443E0_3443C8(mw);
    return 0;
}

/* MATCH via cygnus-2.96 +drop-freorder. */

__attribute__((section(".text.MWSST_Pause")))
void MWSST_Pause(char *a0, int a1) {
    void *obj, *arg;
    void (*f)(void *, int);
    if (MWSST_IsEnable(a0) != 1) return;
    obj = *(void **)(a0 + 0x8);
    arg = *(void **)(a0 + 0x1C);
    if (obj == 0) return;
    f = *(void (**)(void *, int))((char *)obj + 0x24);
    if (f == 0) return;
    f(arg, a1);
}

/* MATCH via cygnus-2.96 +drop-freorder. */

__attribute__((section(".text.MWSST_SetOutVol")))
void MWSST_SetOutVol(char *a0, int a1) {
    void *obj, *arg;
    void (*f)(void *, int);
    if (MWSST_IsEnable(a0) != 1) return;
    obj = *(void **)(a0 + 0x8);
    arg = *(void **)(a0 + 0x1C);
    if (obj == 0) return;
    f = *(void (**)(void *, int))((char *)obj + 0x28);
    if (f == 0) return;
    f(arg, a1);
}

/* MATCH via cygnus-2.96 +drop-freorder. */

__attribute__((section(".text.MWSST_SetLnkSw")))
void MWSST_SetLnkSw(MwsfdSlot *slot, int on) {
    void *obj, *arg;
    void (*f)(void *, int);
    if (MWSST_IsEnable(slot) != 1) return;
    obj = (void *)slot->opened;     /* the record holds both as ints */
    arg = (void *)slot->made;
    if (obj == 0) return;
    f = *(void (**)(void *, int))((char *)obj + 0x30);
    if (f == 0) return;
    f(arg, on);
}

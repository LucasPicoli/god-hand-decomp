/* cygnus-2.96 matched TU. */
#include "godhand/newlibStdlib.h"
#include "godhand/sftim.h"

extern int MPSLIB_CheckHn(int, void *, int);
extern int MPSLIB_SetErr(int, unsigned int);
extern void sftrn_InitTrData(void*, int);

__attribute__((section(".text.MPS_GetSysHd")))
int MPS_GetSysHd(int a0, void *a1, int a2) {
    if (MPSLIB_CheckHn(a0, a1, a2)) {
        return MPSLIB_SetErr(0, 0xFF020202);
    }
    memcpy(a1, (char *)((a2 << 5) + a0) + 0x48, 32);
    return 0;
}

__attribute__((section(".text.sfbuf_InitVfrmBuf")))
void sfbuf_InitVfrmBuf(int a0, int a1, int a2, int a3, int t0) {
    int *dst  = (int *)(a1 + t0 * 116);
    int *src1 = (int *)(a2 + t0 * 4);
    int *src2 = (int *)(a3 + t0 * 4);
    int *p = dst + 4;
    int va, vb, big;
    int *q;
    int k;
    sfbuf_InitBufData((int)dst, 1, *src2 != 0);
    va = *src1;
    vb = *src2;
    big = a0 + 0x16B0;
    q = (int *)(a0 + 0x1EA8);
    p[0] = va;
    p[1] = vb;
    p[2] = 0;
    p[3] = 0;
    p[4] = big;
    for (k = 15; k >= 0; k--) {
        *q = 0;
        q = (int *)((char *)q - 0x88);
    }
}

__attribute__((section(".text.SFCON_WriteTotSmplQue")))
int SFCON_WriteTotSmplQue(SftimHn *hn, int tot, int hz) {
    int guard[4];
    SftimWork *tim = &hn->tim;
    int ret = 0;
    int wr, rd;

    Thunk_func_0033B658(guard);
    wr = tim->smplWr;
    rd = tim->smplRd;
    if (wr - rd < SFTIM_SMPL_NUM) {
        tim->smplHz = hz;
        ret = 1;
        hn->tim.totSmpl[wr % SFTIM_SMPL_NUM] = tot;
        tim->smplWr += 1;
    }
    Thunk_func_0033B670(guard);
    return ret;
}

__attribute__((section(".text.SFTRN_InitHn")))
int SFTRN_InitHn(SftimHn *hn, void *trn, SfdCrePrm *prm, int a3) {
    /* the first word of the create record is the transport table (0x35BCD8). */
    int *s3 = (int *)prm->unk00;
    int *q = s3;
    char *p = trn;
    int i;
    for (i = 8; i >= 0; i--) {
        *(int *)(p + 8) = 0;
        sftrn_InitTrData(p, *q);
        p += 0x44;
        q++;
    }
    if (sftrn_BuildAll(hn, s3))
        return SFLIB_SetErr(hn, 0xFF000302);
    return 0;
}

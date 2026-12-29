/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern int D_003EE2C4[];

/* cygnus-2.96 */
__attribute__((section(".text.sfbuf_InitBufData")))
void sfbuf_InitBufData(char *p, int a, int b)
{
    *(int *)(p + 0x0) = a;
    *(int *)(p + 0x4) = b;
    *(int *)(p + 0x8) = 0;
    *(int *)(p + 0xC) = 0;
    *(int *)(p + 0x4C) = 9;
    *(int *)(p + 0x50) = 9;
}

__attribute__((section(".text.SFBUF_AddRtotSj")))
void SFBUF_AddRtotSj(SftimHn *hn, int ch, int n) {
    SfdBufCh *buf = &hn->track[ch].buf;
    int v = buf->rtotSj;

    if (v >= 0) {
        buf->rtotSj = v + n;
    }
}

__attribute__((section(".text.sfmps_IsZero")))
int sfmps_IsZero(unsigned char *p,int n){int i;for(i=0;i<n;i++){if(*p++!=0)return 0;}return 1;}

__attribute__((section(".text.SFMPVF_SearchFrmObjFromId")))
SfdFrm *SFMPVF_SearchFrmObjFromId(SftimHn *hn, int id)
{
    int i;
    SfdFrm *frm = hn->mpv.work->frm;

    for (i = 0; i < SFD_FRM_NUM; i++) {
        if (frm->id == id)
            return frm;
        frm++;
    }
    return 0;
}

/* cygnus-2.96 */
__attribute__((section(".text.SFMPVF_StbyFrm")))
void SFMPVF_StbyFrm(SfdFrm *frm)
{
    if (frm) {
        frm->h.state = 2;
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.SFMPVF_RefStbyFrm")))
void SFMPVF_RefStbyFrm(SfdFrm *frm)
{
    if (frm) {
        frm->h.state = 4;
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.sfmpvf_IsChkFirst")))
int sfmpvf_IsChkFirst(SfdFrm *best, SfdFrm *cand)
{
    if (best == 0) {
        return 1;
    }
    return best->time > cand->time;
}

__attribute__((section(".text.SFMPVF_IssueFrmId")))
int SFMPVF_IssueFrmId(SftimHn *hn)
{
    int old = hn->nextFrmId;
    int next = old + 1;
    if (next < 0) {
        next = 0;
    }
    hn->nextFrmId = next;
    return old;
}

__attribute__((section(".text.sfply_StatStop")))
int sfply_StatStop(SftimHn *hn) {
    int v = hn->phase;
    int r = hn->stat;
    switch (v) {
    case 2:
    case 3:
    case 4:
    case 6:
        r = 2;
        break;
    }
    return r;
}

__attribute__((section(".text.sfply_SearchFreeHn")))
int sfply_SearchFreeHn(void){int i;for(i=0;i<8;i++){if(D_003EE2C4[i]==0)return i;}return -1;}

__attribute__((section(".text.SFPTS_IsPtsQueFull")))
int SFPTS_IsPtsQueFull(SftimHn *hn, int ch)
{
    SfptsQue *que = &hn->track[ch].buf.ptsQue;

    if (que->buf == 0) {
        return 0;
    }
    return que->count >= que->cap;
}

__attribute__((section(".text.SFX_GetTagInf")))
void SFX_GetTagInf(char *base, int *o1, int *o2) {
    int *p = (int *)(base + 0x14);
    if (p[0] == 1) {
        int u = p[1];
        *o2 = p[2];
        *o1 = u;
    } else {
        *o1 = 0;
        *o2 = 0;
    }
}

/* cygnus-2.96 */
__attribute__((section(".text.func_0035FE20")))
void func_0035FE20(char *p, int n, int k)
{
    *(int *)(p + 0x8) = *(int *)(p + 0x8) - n;
    *(int *)(p + 0x0) = *(int *)(p + 0x0) + n * *(int *)(p + 0x4) + k;
}

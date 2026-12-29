/* cygnus-2.96 matched TU. */
#include "godhand/criFs.h"
#include "godhand/devPath.h"
#include "godhand/criAix.h"

extern void ADXSTM_BindFileNw(ADXStm *stm, char *fname, int dir, int ofst, int nsct);
extern int Obj34D8_SetGlobalEE0B8_IfField48(int a0);
extern void SFLIB_SetErr(int a0, int a1);

__attribute__((section(".text.aixp_start_stm")))
void aixp_start_stm(AixpHn *hn) {
    int i;

    ADXSTM_ReleaseFileNw(hn->stm);
    hn->sj->vt->reset(hn->sj);
    for (i = 0; i < hn->ntrk; i++)
        hn->trkSj[i]->vt->reset(hn->trkSj[i]);
    ADXSTM_BindFileNw(hn->stm, hn->fname, hn->dir, hn->fileOfst, hn->fileNsct);
    func_00328C80(hn->stm, hn->unk118 / 2, 0x7FFFFFFF);
    func_003280D8(hn->stm, 0);
    ADXSTM_SetEos(hn->stm, 3);
    func_003281C8(hn->stm);
    func_0032F4B8(hn->dmx, 1);
    AIXSJD_Start(hn->dmx);
}

__attribute__((section(".text.htci_is_inc_colon")))
int htci_is_inc_colon(const char *name) {
    unsigned int len = strlen(name);
    unsigned int n = len > 0x10 ? 0x10 : len;
    unsigned int i;
    for (i = 0; i < n; i++) {
        if (name[i] == ':') return 1;
    }
    return 0;
}

__attribute__((section(".text.SFD_SetMpvCond")))
void SFD_SetMpvCond(int a0, int a1, int a2) {
    int v1 = 0;
    if (a0 != 0) {
        if (Obj34D8_SetGlobalEE0B8_IfField48(a0)) { SFLIB_SetErr(0, 0xFF000181); return; }
        v1 = *(int *)*(int *)((char *)a0 + 0x1FC0);
    }
    if (MPV_SetCond(v1, a1, (a1 != 5) ? a2 : 0)) { SFLIB_SetErr(a0, 0xFF000F12); return; }
}

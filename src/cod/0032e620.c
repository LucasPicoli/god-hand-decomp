/* cygnus-2.96 matched TU. */
#include "godhand/criFs.h"
#include "godhand/devPath.h"
#include "godhand/criAix.h"
#include "godhand/sftim.h"

extern int Obj34D8_SetGlobalEE0B8_IfField48(SftimHn *hn);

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
void SFD_SetMpvCond(SftimHn *hn, int id, int val) {
    struct MpvHandle *mpv = 0;

    if (hn != 0) {
        if (Obj34D8_SetGlobalEE0B8_IfField48(hn)) { SFLIB_SetErr(0, 0xFF000181); return; }
        mpv = hn->mpv.work->dec;
    }
    if (MPV_SetCond(mpv, id, (id != 5) ? val : 0)) { SFLIB_SetErr(hn, 0xFF000F12); return; }
}

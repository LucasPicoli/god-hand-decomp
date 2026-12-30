/* cygnus-2.96: MWSFSFX_CnvFrmInfToSfx, fills an sfx frame request from a decoded frame: format, picture and
 * timing fields, then hands the frame back. */
#include "godhand/mwsfd.h"
#include "godhand/sfxlib.h"

typedef struct {
    char pad0[8];
    int fmt; /* 0x08 */
    char padC[0x30 - 0xC];
    int stm; /* 0x30 */
    char pad34[0x88 - 0x34];
    int f88; /* 0x88 */
    int f8C; /* 0x8C */
} MwsfdFrm;
extern int mwsfsfx_CnvFrmFmtTypeToSfx(int fmt);
extern void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxInf *req);
extern int func_00346FA0(MwsfdFrm *frm, SfxInf *req);
extern void mwsfsfx_SetSfxInfTag(char *h, MwsfdFrm *frm, SfxInf *req);
extern void mwsfsfx_SetFrmDetail(char *h, SfxInf *req);
extern int MWSFD_IsColAdjFrame(char *h, MwsfdFrm *frm);
extern void mwsfsfx_DecideCompoMode(char *h, MwsfdFrm *frm);

__attribute__((section(".text.MWSFSFX_CnvFrmInfToSfx")))
void MWSFSFX_CnvFrmInfToSfx(char *h, MwsfdFrm *frm, SfxInf *req)
{
    int f88;
    int f8C;

    req->kind = mwsfsfx_CnvFrmFmtTypeToSfx(frm->fmt);
    mwsfsfx_SetYcc420plnInfToSfx(frm, req);
    func_00346FA0(frm, req);
    mwsfsfx_SetSfxInfTag(h, frm, req);
    mwsfsfx_SetFrmDetail(h, req);
    f88 = frm->f88;
    f8C = frm->f8C;
    req->unk88 = f88;
    req->unk8C = f8C;
    req->unk90 = MWSFD_IsColAdjFrame(h, frm);
    req->unk94 = MWSFD_GetFxType((MwsfdHn *)h, frm->stm);
    mwsfsfx_DecideCompoMode(h, frm);
}

/* cygnus-2.96: sfxcnv_ExecCnvFrmByCbFunc, builds a frame info block and the (time, rate) pair for a frame and passes
 * them to the handle's frame callback. */
#include "godhand/newlibString.h"
#include "godhand/sfxlib.h"

extern void sfxcnv_MakeCftSrcBuf(SfxHn *sfx, SfxInf *src, SfxPlaneInf *inf);
extern int func_0035FD78(SfxHn *sfx);
extern void Obj35E8_StepCounter_EA60(void *frm);

__attribute__((section(".text.sfxcnv_ExecCnvFrmByCbFunc")))
void sfxcnv_ExecCnvFrmByCbFunc(SfxHn *sfx, SfxInf *src, void *frm, int intime)
{
    SfxPlaneInf inf;
    FrmTim tim;

    func_003A52F0(&inf, 0, sizeof(inf));
    sfxcnv_MakeCftSrcBuf(sfx, src, &inf);
    /* (int): the word is a pointer to the table builders */
    tim.time = (intime == 1) ? (int)sfx->unk38 : 0;
    tim.rate = sfx->rate;
    if (func_0035FD78(sfx) == 1)
        Obj35E8_StepCounter_EA60(frm);
    if (sfx->cbfn != 0)
        sfx->cbfn(&inf, frm, &tim);
}

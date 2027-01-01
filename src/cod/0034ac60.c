/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/adxPly.h"
#include "godhand/sfbufCnt.h"

/* Set up the handle's ADXT side: make the ADXT handle and its input joint, install the audio
 * callbacks, and start the handle waiting. Returns 0, also for a handle without audio, or an
 * error. */
__attribute__((section(".text.SFADXT_Create")))
int SFADXT_Create(SftimHn *hn)
{
    SfdAdxt *ax = &hn->adxtRec;
    SfdAdxtPara *para = &ax->para;
    SfCbTbl *cb;
    AdxPly *adxt;
    SjObj *sj;
    int ret;

    if (GetArrayElemA0C_35A1C8(hn, 6) == 0) {
        return 0;
    }
    hn->aud.adxt = (int)ax;     /* (int): the member is an int (sftim.h says why) */
    ret = sfadxt_InitInf(hn, ax);
    if (ret != 0) {
        return ret;
    }
    adxt = sfadxt_CreateEx(para);
    if (adxt == 0) {
        return SFLIB_SetErr(0, 0xFF000C04);
    }
    sj = func_003395A0(para->buf08, para->f00, para->f04);
    if (sj == 0) {
        return SFLIB_SetErr(0, 0xFF000C05);
    }
    ax->sj = sj;
    ax->adxt = adxt;
    cb = &ax->cbTbl;
    hn->cb = cb;
    cb->rna = adxt->rna;
    cb->fn04 = func_00349BA8;
    cb->fn08 = func_00349BC8;
    cb->fn0C = func_00349BE8;
    cb->fn10 = func_00349C08;
    cb->setSpeed = SFADXT_SetSpeed;
    func_00329D38(adxt, sj);
    sfadxt_WaitStart(hn, 1);
    sfadxt_SetTimeFn(hn);
    return 0;
}

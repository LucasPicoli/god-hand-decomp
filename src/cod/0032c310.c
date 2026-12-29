/* cygnus-2.96 matched TU. */
#include "godhand/adxPly.h"
#include "godhand/adxsjd.h"

extern int ADX_DecodeFooter(Sint8 *ibuf, Sint32 ibuflen, Sint16 *dlen);
extern int ADX_ScanInfoCode(Sint8 *buf, Sint32 size, Sint16 *out);
extern void SJ_SplitChunk(SjChunk *ck, int len, SjChunk *head, SjChunk *tail);

/* The input joint reached the end of one file while linked play is on: skip the footer and the
 * filler up to the next ADX header, then restart the decoder on it. Without a next header the link
 * switch is turned off. */
__attribute__((section(".text.adxt_nlp_trap_entry")))
void adxt_nlp_trap_entry(void *obj)
{
    AdxPly *adxt = obj;
    SjChunk ck;
    SjChunk rest;
    SjChunk ck2;
    SjChunk rest2;
    short len;
    short len2;
    AdxSjd *sjd = adxt->sjd;
    SjObj *sj = adxt->sji;
    int ofs;
    int err;
    int err2;
    int ofs2;

    if (adxt->lnksw == 0) {
        return;
    }
    len2 = 0;
    sj->vt->getChunk(sj, SJ_LANE_FULL, 0x7FFFFFFF, &ck);
    sj->vt->getChunk(sj, SJ_LANE_FULL, 0x7FFFFFFF, &ck2);
    if (ADX_DecodeFooter(ck.data, ck.len, &len) != 0) {
        ADXT_SetLnkSw(adxt, 0);
        sj->vt->ungetChunk(sj, SJ_LANE_FULL, &ck2);
        sj->vt->ungetChunk(sj, SJ_LANE_FULL, &ck);
        return;
    }
    ofs = len;
    err = ADX_ScanInfoCode(ck.data + ofs, ck.len - ofs, &len);
    err2 = -1;
    if (err != 0) {
        err2 = ADX_ScanInfoCode(ck2.data, ck2.len, &len2);
    }
    ofs = ofs + len;
    ofs2 = len2;
    if (err != 0) {
        if (err2 == 0) goto second;
        sj->vt->ungetChunk(sj, SJ_LANE_FULL, &ck2);
        sj->vt->ungetChunk(sj, SJ_LANE_FULL, &ck);
        ADXT_SetLnkSw(adxt, 0);
        return;
    }
    sj->vt->ungetChunk(sj, SJ_LANE_FULL, &ck2);
    SJ_SplitChunk(&ck, ofs, &ck, &rest);
    sj->vt->putChunk(sj, SJ_LANE_FREE, &ck);
    sj->vt->ungetChunk(sj, SJ_LANE_FULL, &rest);
    goto restart;
second:
    sj->vt->putChunk(sj, SJ_LANE_FREE, &ck);
    SJ_SplitChunk(&ck2, ofs2, &ck2, &rest2);
    sj->vt->putChunk(sj, SJ_LANE_FREE, &ck2);
    sj->vt->ungetChunk(sj, SJ_LANE_FULL, &rest2);
restart:
    adxt->base += Obj3270_GetField_2C(sjd);
    ADXSJD_Stop(sjd);
    ADXSJD_Start(sjd);
    ADXSJD_ExecHndl(sjd);
    if (Obj3260_GetByte_1_D778(sjd) != 2) {
        ADXT_SetLnkSw(adxt, 0);
        return;
    }
    StoreArgAndUpdateChildB(sjd, adxt->flush);
    Obj3270_SetField_3C(sjd, Obj3270_GetVia4_Obj33C8_18_77E8(sjd));
    Obj3270_SetField_44(sjd, 0);
    Obj3270_SetField_40(sjd, 0);
}

/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Keep each picture's repeat-field counts, by frame offset % 64: unk0 is the picture's own count
 * (its time code's fieldA; -1 marks a slot with no picture) and fieldB the running total before it.
 * For a B picture whose count isn't 0, the reference frame's total becomes the B picture's total
 * plus its count, and the reference frame is timed again (work->ref is loaded again after the first
 * call, 0x3524CC). */
__attribute__((section(".text.sfmpv_CalcRepeatField")))
void sfmpv_CalcRepeatField(SftimHn *hn, MpvPicAtr *pic, int update)
{
    SftimWork *tim = &hn->tim;
    SftimFld *fld = tim->fld;
    SfdWork *work = hn->mpv.work;
    int i;
    int idx;

    sfmpv_ReadTcode(pic, &tim->tc);
    if (update) {
        for (i = 0; i < 64; i++)
            fld[i].unk0 = -1;
        fld[0].fieldB = -1;
    } else if (pic->picType == 1 || pic->picType == 2) {
        int last = work->ref->pic.ofs;
        int end = pic->ofs;

        if (end < last)
            end += 1024;
        for (i = last + 1; i < end; i++)
            fld[i % 64].unk0 = -1;
    }
    idx = pic->ofs % 64;
    fld[idx].unk0 = tim->tc.fieldA;
    if (update) {
        fld[idx].fieldB = 0;
    } else if (pic->ofs == 0 && fld[0].fieldB == -1) {
        fld[0].fieldB = 0;
    } else {
        for (i = 0; i < 64; i++) {
            int prev = (idx - i + 63) % 64;

            if (fld[prev].unk0 != -1) {
                fld[idx].fieldB = fld[prev].unk0 + fld[prev].fieldB;
                break;
            }
        }
    }
    tim->tc.fieldB = fld[idx].fieldB;
    if (pic->picType == 3 && fld[idx].unk0 != 0) {
        SfdFrm *ft = work->ref;
        int cur = ft->pic.ofs % 64;     /* the local is our guess */

        fld[cur].fieldB = fld[idx].unk0 + fld[idx].fieldB;
        ft->rec.tc.fieldB = fld[cur].fieldB;
        sfmpv_CalcFrmTtu(hn, ft);
        sfmpv_CalcFrmTime(hn, work->ref);
    }
}

/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* The time code the picture header carries. */
__attribute__((section(".text.sfmpv_ReadTcode")))
void sfmpv_ReadTcode(MpvPicAtr *pic, SftimTc *tc)
{
    tc->rate = pic->rate;
    tc->drop = pic->drop;
    tc->hour = pic->hour;
    tc->min = pic->min;
    tc->sec = pic->sec;
    tc->frame = pic->pic;
    tc->frameAdd = pic->ofs;
    tc->fieldA = pic->f54;
    tc->fieldB = 0;
}

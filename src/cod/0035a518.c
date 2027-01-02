/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Clear a timecode. */
__attribute__((section(".text.SFTIM_InitTcode")))
void SFTIM_InitTcode(SftimTc *tc)
{
    tc->rate = 0;
    tc->drop = 0;
    tc->hour = 0;
    tc->min = 0;
    tc->sec = 0;
    tc->frame = 0;
    tc->frameAdd = 0;
    tc->fieldA = 0;
    tc->fieldB = 0;
}

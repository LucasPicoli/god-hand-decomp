/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Clears the seek record: no seek object, and its sub-record set to 0, -3, 1. */
__attribute__((section(".text.SFSEE_InitHn")))
void SFSEE_InitHn(SfseeRec *see)
{
    SfseeSub *sub = &see->sub;      /* retail forms this address (0x359730) and stores through it */

    sub->unk00 = 0;
    sub->unk04 = -3;
    sub->unk08 = 1;
    see->seekObj = 0;
}

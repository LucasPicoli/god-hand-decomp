/* sn-2.95.3-136. */

#include "godhand/SndEntry.h"
#include "godhand/sndBank.h"

__attribute__((section(".text.SdeIssTblGet")))
int SdeIssTblGet(short bank, short reqNo, SndSeParam *dst)
{
    SndBank *b;
    SndSeParam *row;

    b = &D_0076DF10[bank];
    if (reqNo < (short)b->id) {
        row = (SndSeParam *)b->data; /* the rows, at a char * */
        row += reqNo;
        if ((row->flags & SNDSE_FLAG_DUMMY) == 0) {
            *dst = *row;
            dst->bank = bank;
            dst->reqNo = reqNo;
            return 0;
        }
    }
    InitSoundBlock_374D98(bank, reqNo, dst);
    return -1;
}

__attribute__((section(".text.SdeSsqTblGet")))
int SdeSsqTblGet(short bank, short reqNo, SndSsqParam *dst)
{
    SndBank *b;
    SndSsqParam *row;

    b = &D_0076EA50[bank];
    if (reqNo < (short)b->num) {
        row = (SndSsqParam *)b->tbl2; /* the rows, at a char * */
        row += reqNo;
        if ((row->flags & SNDSE_FLAG_DUMMY) == 0) {
            *dst = *row;
            dst->blkNo = bank;
            dst->reqNo = reqNo;
            return 0;
        }
    }
    InitSoundEntry_375B90(bank, reqNo, dst);
    return -1;
}

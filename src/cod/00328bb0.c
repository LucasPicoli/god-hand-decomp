/* cygnus-2.96 matched TU. */

#include "godhand/Obj3290Pool.h"
#include "godhand/sftim.h"

extern void sfmpv_NextTc(SftimTc *src, SftimTc *dst);

/* If the pool lock is free, take it, step every stream in use, then release it. */
__attribute__((section(".text.adxstm_ExecServer")))
void adxstm_ExecServer(void) {
    int i;
    int inuse;
    ADXStm *ent;

    if (Obj3290_Tramp_0033BF18_9058(&D_003D04C4) != 0) {
        inuse = ADXSTM_USED;
        ent = D_003D04D0;
        for (i = ADXSTM_POOL_NUM - 1; i >= 0; i--) {
            if (ent->used == inuse)
                func_003288E0(ent);
            ent++;
        }
        D_003D04C4 = 0;
    }
}

/* Set the handle's current timecode: from a time value when given, else from the start record or a cleared one. */
__attribute__((section(".text.sfmpv_DoReformTc")))
void sfmpv_DoReformTc(SftimHn *hn, MpvPicAtr *info, long time, int update)
{
    SftimWork *tim = &hn->tim;
    int drop = info->drop;
    int rate = info->rate;
    int ofs = info->ofs;

    if (update != 0 && time >= 0) {
        sfmpv_Pts2Tc(time, rate, drop, ofs, &tim->tc);
        return;
    }
    if (tim->rec[1].valid == 0) {
        if (hn->f36B0 != 0)
            return;
        tim->tc.rate = rate;
        tim->tc.drop = 0;
        tim->tc.hour = 0;
        tim->tc.min = 0;
        tim->tc.sec = 0;
        tim->tc.frame = 0;
        return;
    }
    if (update != 0) {
        sfmpv_NextTc(&tim->rec[1].tc, &tim->tc);
        tim->fld[0].fieldB = tim->tc.fieldB;
        tim->fld[ofs].fieldB = tim->tc.fieldB;
        return;
    }
    tim->tc.rate = tim->rec[1].tc.rate;
    tim->tc.drop = tim->rec[1].tc.drop;
    tim->tc.hour = tim->rec[1].tc.hour;
    tim->tc.min = tim->rec[1].tc.min;
    tim->tc.sec = tim->rec[1].tc.sec;
    tim->tc.frame = tim->rec[1].tc.frame;
}

/* cygnus-2.96 matched TU. */
/* 0x0033C770, 48 bytes, CRI libadxe: the default getwrfunc that ADXB_Create stores.
 * Gives the write position, the room to the end of the ring and the samples left to decode, and
 * returns the ring. */
#include "godhand/adxbObj.h"

__attribute__((section(".text.func_0033C770")))
Sint32 func_0033C770(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *lp_nsmpl)
{
    ADX_BASIC *adxb = obj;

    *wpos = adxb->curwpos;
    *nroom = adxb->pcmbsize - adxb->curwpos;
    *lp_nsmpl = adxb->total_nsmpl - adxb->total_ndecsmpl;
    return (Sint32)adxb->pcmbuf;    /* AdxbGetWrFn returns an integer */
}

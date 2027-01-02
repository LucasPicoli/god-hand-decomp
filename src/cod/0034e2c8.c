#include "godhand/mwsfd.h"
#include "godhand/sfmpsDec.h"

__attribute__((section(".text.sfmps_DecodeSomeUnit")))
int sfmps_DecodeSomeUnit(SftimHn *o)
{
    char *a;
    int b, d, n0, n1;
    int err = 0;
    int c = o->prm.f28;

    while (o->stop == 0) {
        err = sfmps_RingGetRead(o, &a, &b, c, &d);
        if (err != 0) {
            break;
        }
        err = sfmps_DecodeOneUnit(o, a, b, &n0, &n1, d);
        if (err != 0) {
            break;
        }
        o->mpsRead += n0;
        o->total1 += n1;
        if (n0 == 0) {
            break;
        }
        err = sfmps_RingAddRead(o, n0);
        if (err != 0) {
            break;
        }
    }
    sfmps_UpdateFlowCnt(o);
    return err;
}

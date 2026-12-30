/* cygnus-2.96 matched TU — CRI libadxe, recovered from recvx-decomp (CC0). */

#include "godhand/criSjIf.h"
#include "godhand/adxf.h"
#include "godhand/adxfObj.h"
extern const Sint8 D_00451A18[];             /* "E9040828:'ptid' is range outside." */
extern const Sint8 D_00451A40[];             /* "E9040828:'flid' is range outside." */

__attribute__((section(".text.adxf_ChkPrmGfr")))
Sint32 adxf_ChkPrmGfr(Sint32 ptid, Sint32 flid) {
    AdxfPtInfo *info;
    if ((Uint32)ptid >= 0x100) {
        func_0033F130(D_00451A18);
        return -3;
    }
    info = D_003EB308[ptid];
    if (info == 0) {
        func_0033F130(D_00451A18);
        return -3;
    }
    if ((flid < 0) || (flid >= info->unk08)) {
        func_0033F130(D_00451A40);
        return -3;
    }
    return 0;
}

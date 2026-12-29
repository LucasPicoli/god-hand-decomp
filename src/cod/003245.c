/* cygnus-2.96 matched TU — CRI libadxe, recovered from recvx-decomp (CC0). */

#include "godhand/criSjIf.h"
typedef struct ADXF_PTINFO { char _pad[8]; Sint32 nfile; } ADXF_PTINFO;
extern ADXF_PTINFO *D_003EB308[];            /* adxf_ptinfo */
extern void func_0033F130(const Sint8 *);    /* ADXERR_CallErrFunc1 */
extern const Sint8 D_00451A18[];             /* "E9040828:'ptid' is range outside." */
extern const Sint8 D_00451A40[];             /* "E9040828:'flid' is range outside." */

__attribute__((section(".text.adxf_ChkPrmGfr")))
Sint32 adxf_ChkPrmGfr(Sint32 ptid, Sint32 flid) {
    ADXF_PTINFO *info;
    if ((Uint32)ptid >= 0x100) {
        func_0033F130(D_00451A18);
        return -3;
    }
    info = D_003EB308[ptid];
    if (info == 0) {
        func_0033F130(D_00451A18);
        return -3;
    }
    if ((flid < 0) || (flid >= info->nfile)) {
        func_0033F130(D_00451A40);
        return -3;
    }
    return 0;
}

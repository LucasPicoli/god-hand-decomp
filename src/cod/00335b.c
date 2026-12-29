/* cygnus-2.96 matched TU — CRI libadxe, recovered from recvx-decomp (CC0). */
#include "godhand/globals.h"
#include "godhand/lsc.h"

#include "godhand/criSjIf.h"
typedef LSC_OBJ *LSC;

__attribute__((section(".text.LSC_SetFlowLimit")))
void LSC_SetFlowLimit(LSC lsc, Sint32 min) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_00454F10);
        return;
    }
    if ((min < 0) || (min > lsc->bsize)) {
        LSC_CallErrFunc(D_00454F40, min);
        return;
    }
    lsc->bufmin = min;
}

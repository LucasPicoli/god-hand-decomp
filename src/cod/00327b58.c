/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/ADXStm.h"

/* Take the first free stream of the D_003D04B8 entries from D_003D04B4 on, set it up
 * on fd and mark it rt; 0 when none is free. */
__attribute__((section(".text.ADXSTMF_CreateCvfsRt")))
ADXStm *ADXSTMF_CreateCvfsRt(int *fd, int ofst, int size, SjObj *sj) {
    int i;
    ADXStm *e = 0;
    for (i = 0; i < D_003D04B8; i++) {
        e = &D_003D04D0[D_003D04B4 + i];
        if (e->used == ADXSTM_FREE) break;
    }
    if (i == D_003D04B8) return 0;
    ADXSTMF_SetupHandleMember(e, fd, ofst, size, sj);
    e->rt = 1;
    return e;
}

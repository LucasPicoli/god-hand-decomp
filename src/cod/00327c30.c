/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/ADXStm.h"

extern void SFTIM_Tc2Time(int, int *, int *);

/* Take the first free stream of the D_003D04C0 entries from D_003D04BC on and set it
 * up on fd, not rt; 0 when none is free. */
__attribute__((section(".text.ADXSTMF_CreateCvfs")))
ADXStm *ADXSTMF_CreateCvfs(int *fd, int ofst, int size, SjObj *sj) {
    int i;
    ADXStm *e = 0;
    for (i = 0; i < D_003D04C0; i++) {
        e = &D_003D04D0[D_003D04BC + i];
        if (e->used == ADXSTM_FREE) break;
    }
    if (i == D_003D04C0) return 0;
    ADXSTMF_SetupHandleMember(e, fd, ofst, size, sj);
    e->rt = 0;
    return e;
}

struct blk44 { int w[11]; };

__attribute__((section(".text.sfmpv_CalcFrmTtu")))
void sfmpv_CalcFrmTtu(int a0, int a1)
{
    int tmp[2];
    int *s1 = (int *)a1;
    int *s0 = (int *)(a0 + 0xD30);
    int diff, t1v;

    SFTIM_Tc2Time(a1 + 0x10, &tmp[0], &tmp[1]);
    diff = tmp[0] - s0[0x18];
    t1v = tmp[1];
    s1[3] = 1;
    s1[12] = diff;
    s1[13] = t1v;
    if (diff >= s0[0x23]) {
        *(struct blk44 *)(a0 + 0xD98) = *(struct blk44 *)(a1 + 0xC);
    }
}

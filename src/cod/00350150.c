/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

/* Copy *cfg with unk10 and buf cleared, then the two buffers of buf and the
 * first cfg->nbuf of the 16 in frmBuf, each rounded up to 64 bytes; the rest of
 * the 16 are 0. */
__attribute__((section(".text.SFD_SetMpvParaTbl")))
void SFD_SetMpvParaTbl(SfdFrmCfg *cfg, int *buf, void **frmBuf) {
    int i, n;
    D_00766BA8 = *cfg;
    D_00766BA8.unk10 = 0;
    D_00766BA8.buf = 0;
    for (i = 0; i < 2; i++) D_00766BD0.p[i] = (buf[i] + 0x3F) & -0x40;
    n = cfg->nbuf;
    for (i = 0; i < 0x10; i++) {
        /* (int), (char *): the address is rounded up as a number */
        if (i < n) D_00766BD8.p[i] = (char *)(((int)frmBuf[i] + 0x3F) & -0x40);
        else D_00766BD8.p[i] = 0;
    }
}

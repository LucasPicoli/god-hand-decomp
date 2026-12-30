/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.sfmpv_CheckMpvPara")))
int sfmpv_CheckMpvPara(void) {
    int i;
    if ((unsigned int)(D_00766BA8.nbuf - 1) < 0x10) goto ok;
err:
    return -1;
ok:
    if (D_00766BA8.unk10 != 0) {
        if (D_00766BA8.buf != 0) goto ret0;
    }
    for (i = 0; i < 2; i++) {
        if (D_00766BD0.p[i] == 0) goto err;
    }
    for (i = 0; i < D_00766BA8.nbuf; i++) {
        if (D_00766BD8.p[i] == 0) goto err;
    }
ret0:
    return 0;
}

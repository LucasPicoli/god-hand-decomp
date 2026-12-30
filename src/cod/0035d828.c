/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/sfh.h"

extern int Obj35D0_IsField0Zero_D7A8(SfhObj *h);

__attribute__((section(".text.SFH_IsSfdHeader")))
int SFH_IsSfdHeader(SfhObj *h, int *out)
{
    int n;
    int m;
    char *p;

    *out = 0;
    p = h->buf + 0x20;
    if (Obj35D0_IsField0Zero_D7A8(h) == 1) return 0;
    if (h->size < 0x800) {
        h->stat = -1;
        return 0;
    }
    if (func_003A50B4(p, D_00459C28, 0x18) != 0) {
        h->stat = -1;
        return 0;
    }
    h->stat = 2;
    if (SFH_AnlyHdrToolVer(h, &n, &m) == 0) return 0;
    h->ver = n * 100 + m;
    *out = 1;
    return 1;
}

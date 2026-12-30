/* cygnus-2.96 matched TU. */

#include "godhand/M2vHn.h"

__attribute__((section(".text.m2vlib_SetCondAll")))
void m2vlib_SetCondAll(int idx, int val)
{
    char *p;
    char *q;
    int n;

    n = D_0076A590.count;
    p = D_0076A590.work;
    if (n <= 0) return;
    q = p + idx * 4 + 0x18;
    do {
        if (*(int *)p == 2) *(int *)q = val;
        p += 0x640;
        n--;
        q += 0x640;
    } while (n != 0);
}

/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

typedef struct Sub_357720 {
    char pad0[0x14];
    int f14;
    int f18;
    char pad1c[0x3C - 0x1C];
    int f3C;
} Sub_357720;

__attribute__((section(".text.sfply_AdjustSyncMode")))
void sfply_AdjustSyncMode(char *p)
{
    Sub_357720 *s;

    s = (Sub_357720 *)(p + 0xA0C);
    if (s->f18 == 0 && s->f3C == 2) {
        SFSET_SetCond(p, 0xF, 1);
    }
    if (s->f14 == 0 && s->f3C == 1) {
        SFSET_SetCond(p, 0xF, 2);
    }
}

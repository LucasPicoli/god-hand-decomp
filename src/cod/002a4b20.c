/* ee-2.9-991111 matched TU. */

#include "godhand/cFont.h"

extern int D_00747A0C;

__attribute__((section(".text.func_002A4B20")))
int func_002A4B20(cFont *self, unsigned short id)
{
    int a;
    unsigned int t;

    if (id == 0) {
        if (D_00747A0C != 0) return 4;
        return 8;
    }
    a = (int)self->slot[id >> 12].info;     /* (int): the glyph table is addressed by code below */
    t = *(unsigned int *)((((id & 0xFFF) << 2) + a) + 8);
    return (short)(((t >> 20) & 0x3F) - ((t >> 8) & 0x3F) + 1);
}

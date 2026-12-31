#include "godhand/vu0.h"
#include "godhand/espSys.h"

extern int D_00741940[];
extern int D_00741960[];
extern int D_00741980[];
extern unsigned char D_0071B940[];

__attribute__((section(".text.func_00300D20")))
void func_00300D20(int type, unsigned int id)
{
    int i;
    unsigned int mask;
    int w;
    char *p;

    for (i = 0; i < 0x100; i++) {
        w = (unsigned int)i >> 5;
        mask = 0x80000000u >> (i & 0x1F);
        if ((D_00741940[w] & mask) == 0)
            goto next;
        if ((D_00741960[w] & mask) != 0)
            goto next;
        if ((D_00741980[w] & mask) != 0)
            goto next;
        p = (char *)D_0071B940 + i * 0x260;
        if (*(short *)(p + 0x18C) != type)
            goto next;
        if (*(unsigned short *)(p + 0x18E) != id)
            goto next;
        func_00302918(p);
next:
        ;
    }
}

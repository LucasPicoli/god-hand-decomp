#include "godhand/sftim.h"

extern void viBufFlush(void *);

__attribute__((section(".text.SFMPVP_Flush")))
void SFMPVP_Flush(SftimHn *hn, int arg)
{
    char *base = (char *)hn->work;      /* (char *): the fields below have no names yet */
    char *slot = base + 0x1128;
    if (*(int *)(slot + 0x1C) != 1) {
        viBufFlush(base + 0x1198);
        *(int *)(slot + 0x1C) = 1;
        *(int *)(slot + 0x20) = arg;
    }
}

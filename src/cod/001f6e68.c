#include "godhand/globals.h"
extern int sceOpen(void *, int);

__attribute__((section(".text.func_001F6E68")))
int func_001F6E68(void)
{
    D_00568280 = sceOpen(D_0042C0E0, 2);
    return 1;
}

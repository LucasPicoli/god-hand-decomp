#include "godhand/sndTiming.h"
#include "godhand/cCoreSave.h"
extern char D_005E85F8;

__attribute__((section(".text.func_001672F0")))
void func_001672F0(void)
{
    cCoreSave_clearStateBit0(&D_00569B70);
    SdeSystemOutModeSet(1);
    D_005E85F8 = 1;
}

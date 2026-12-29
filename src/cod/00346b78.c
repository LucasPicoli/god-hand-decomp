#include "godhand/globals.h"
#include "godhand/mwsfd.h"

__attribute__((section(".text.mwPlySetTimerCh")))
void mwPlySetTimerCh(int condition)
{
    if ((unsigned int)(condition + 1) >= 3)
        MWSFSVM_Error(D_00458848);
    else
        SFD_SetCond(0, 0x3D, condition);
}

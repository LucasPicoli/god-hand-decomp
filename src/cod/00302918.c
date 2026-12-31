/* cygnus-2.96 matched TU. */
#include "godhand/adxPly.h"
#include "godhand/espSys.h"

extern int NoOp_33E6A8(AdxPly *adxt, int vol);
extern int NoOp_33E6B0(void);

__attribute__((section(".text.ADXT_SetOutVol")))
void ADXT_SetOutVol(AdxPly *adxt, int vol) {
    NoOp_33E6A8(adxt, vol);
    adxt_SetOutVol(adxt, vol);
    NoOp_33E6B0();
}

__attribute__((section(".text.func_00302918")))
void func_00302918(int *a0){
    *(int *)((char *)a0 + 0x114) |= 0x40000000;
}

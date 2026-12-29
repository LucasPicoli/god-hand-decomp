/* cygnus-2.96 matched TU. */
#include "godhand/mwsfsvr.h"

extern int func_00328098(int handle);

__attribute__((section(".text.MWSFD_GetUsePicUsr")))
int MWSFD_GetUsePicUsr(void) {
    return GetD003EC7E0_3452B0()->active;
}

__attribute__((section(".text.MWSFD_GetPauseBdr")))
int MWSFD_GetPauseBdr(void) {
    return GetD003EC7E0_3452B0()->unk3C;
}

__attribute__((section(".text.MWSFD_GetReqSvrBdrLib")))
int MWSFD_GetReqSvrBdrLib(void) {
    return GetD003EC7E0_3452B0()->reqSvrBdr;
}

__attribute__((section(".text.Forward328098_349B88")))
int Forward328098_349B88(int a0) {
    return func_00328098(a0);
}

__attribute__((section(".text.func_0034D068")))
void func_0034D068(void) { SFH_Finish(); }

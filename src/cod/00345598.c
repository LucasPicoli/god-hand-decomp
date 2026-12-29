/* cygnus-2.96 matched TU. */

extern void *GetD003EC7E0_3452B0();
extern int func_00328098(int handle);

__attribute__((section(".text.MWSFD_GetUsePicUsr")))
int MWSFD_GetUsePicUsr(int a0) {
    int *p = GetD003EC7E0_3452B0(a0);
    return *(int *)((char *)p + 0x38);
}

__attribute__((section(".text.MWSFD_GetPauseBdr")))
int MWSFD_GetPauseBdr(int a0) {
    int *p = GetD003EC7E0_3452B0(a0);
    return *(int *)((char *)p + 0x3C);
}

__attribute__((section(".text.MWSFD_GetReqSvrBdrLib")))
int MWSFD_GetReqSvrBdrLib(void) {
    int *p = GetD003EC7E0_3452B0();
    return *(int *)((char *)p + 0x24);
}

__attribute__((section(".text.Forward328098_349B88")))
int Forward328098_349B88(int a0) {
    return func_00328098(a0);
}

__attribute__((section(".text.func_0034D068")))
void func_0034D068(void) { SFH_Finish(); }

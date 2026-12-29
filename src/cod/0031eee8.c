/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"

extern void _sceFsSemInit(void);
extern int WaitSema(int sema);
extern void func_0033F130();

__attribute__((section(".text.matherr")))
int matherr(void *a0) {
    long long p;
    p = *(long long *)((char *)a0 + 0x8);
    dpcmp(p, p);
    return 0;
}

int type_info___eq(void *a0, void *a1);

__attribute__((section(".text.dcast__C16__user_type_infoRC9type_infoiPvPC9type_infoT3"))) void *
dcast__C16__user_type_infoRC9type_infoiPvPC9type_infoT3(void *a0, void *a1, void *a2, void *a3) {
    void *p = a3;
    if (!type_info___eq(a0, a1)) {
        p = 0;
    }
    return p;
}

__attribute__((section(".text._sceFsWaitS")))
int _sceFsWaitS(int cmd) {
    _sceFsSemInit();
    WaitSema(D_003FAEE4);
    return 0;
}

__attribute__((section(".text.func_00324500")))
int func_00324500(signed char *a0)
{
    if (a0 == 0) {
        func_0033F130(D_004519F0);
        return -3;
    }
    return a0[1];
}

__attribute__((section(".text.func_00329FD0")))
int func_00329FD0(char *a0) {
    if (a0 == 0) {
        func_0033F130(D_00452088);
        return -1;
    }
    return a0[1];
}

__attribute__((section(".text.func_0032A9C0")))
int func_0032A9C0(short *a0) {
    if (a0 == 0) {
        func_0033F130(D_00452288);
        return 0;
    }
    return *(short *)((char *)a0 + 0x46);
}

__attribute__((section(".text.func_0032AAD8")))
int func_0032AAD8(short *a0) {
    if (a0 == 0) {
        func_0033F130(D_004522E8);
        return 0;
    }
    return *(short *)((char *)a0 + 0x40);
}

__attribute__((section(".text.adxt_GetErrCode")))
int adxt_GetErrCode(short *a0) {
    if (a0 == 0) {
        func_0033F130(D_004524D0);
        return -1;
    }
    return *(short *)((char *)a0 + 0x60);
}

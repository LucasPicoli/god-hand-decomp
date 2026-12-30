/* ee-2.9-991111 matched TU. */
#include "godhand/criStm.h"
#include "godhand/loadfile.h"

/* ee-2.9-991111 candidate: _sceSifLoadModuleBuffer (libkernl eeloadfile.c) */

typedef struct { char b[0xFC]; } T252;

extern char    D_00781B80[];

__attribute__((section(".text._sceSifLoadModuleBuffer")))
int _sceSifLoadModuleBuffer(void *ptr, int arglen, char *args, int *modres)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (func_003B5B80() != 0) {
        return 0xFFFEFFFC;
    }
    D_00781980.u.ptr = ptr;
    if (args != 0) {
        if (arglen >= 0xFD) {
            *(T252 *)D_00781980.args = *(T252 *)args;
            D_00781980.result = 0xFC;
        } else {
            func_003A5148(D_00781980.args, args, arglen);
            D_00781980.result = arglen;
        }
    } else {
        D_00781980.result = 0;
    }
    if (sceSifCallRpc(D_00781B80, 6, 0, &D_00781980, 0x200,
                      &D_00781980, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        int res = D_00781980.result;
        int sz  = D_00781980.u.id;
        *modres = res;
        return sz;
    }
}

/* cygnus-2.96 matched TU. */

#include "godhand/globals.h"
#include "godhand/eeKernelFn.h"
#include "godhand/iopReq.h"
#include "godhand/sceFs.h"

extern char D_004540D0[];
extern char D_004540F0[];

/* Seek on a host file between func_00331D40 and func_00331D78. With D_003D8480 == 1 the 64-bit seek
 * func_003B56A0 gets the whole position, otherwise sceLseek gets its low 32 bits. A negative result
 * is printed. Returns the seek's result either way. */
__attribute__((section(".text.func_00331DB8")))
long func_00331DB8(int fd, long pos, int whence)
{
    long ret;

    func_00331D40();
    if (D_003D8480 == 1) {
        ret = func_003B56A0(fd, pos, whence);
        if (ret < 0)
            func_003B1F28(D_004540D0, ret);
    } else {
        ret = sceLseek(fd, pos, whence);
        if (ret < 0)
            func_003B1F28(D_004540F0, ret);
    }
    func_00331D78();
    return ret;
}

/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernelFn.h"
#include "godhand/sif.h"

/* Restart the IOP with the module image name: the request is "rom0:UDNL " followed by name. */
__attribute__((section(".text.sceSifRebootIop")))
int sceSifRebootIop(const char *name)
{
    char buf[80];
    const char *p = name;
    const char *q = D_00460340;
    char *d;

    while (*p) p++;
    /* 11 is the length of D_00460340, "rom0:UDNL ", plus the terminating 0: the test is whether
     * prefix and name fit in buf. */
    if (p + 11 - name > sizeof(buf)) {
        func_003B1F28(D_00460350, name);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = buf;
    while (*q) *d++ = *q++;
    while (*name) *d++ = *name++;
    *d = 0;
    return sceSifResetIop(buf, 0);
}

#include "godhand/menuCtl.h"
#include "godhand/adxPly.h"

extern void func_0031C900(void *);

/* Stop a file slot's stream once it reports state 5, then free its buffer. */
__attribute__((section(".text.func_00380D68")))
void func_00380D68(void *unused, MenuInfo *info)
{
    void *buf;

    if (info->handle == 0)
        return;
    if (GuardedCall_00329FD0_329F98((AdxPly *)info->handle) != 5)
        return;
    ADXT_Destroy((AdxPly *)info->handle);
    buf = info->buf;
    info->handle = 0;
    func_0031C900(buf);
}

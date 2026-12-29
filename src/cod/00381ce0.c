#include "godhand/menuCtl.h"

extern void func_0031C900(void *);
extern int func_0032DC58(void *);
extern void func_0032D6F0(void *);

__attribute__((section(".text.func_00381CE0")))
void func_00381CE0(MenuCtl *unused, MenuSndInfo *info)
{
    void *buf;

    if (info->ply == 0)
        return;
    if (func_0032DC58(info->ply) != 5)
        return;
    func_0032D6F0(info->ply);
    buf = info->buf;
    info->ply = 0;
    func_0031C900(buf);
}

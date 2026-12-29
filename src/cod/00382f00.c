#include "godhand/menuCtl.h"

extern void func_00381CE0(void *, void *);

__attribute__((section(".text.func_00382F00")))
void func_00382F00(MenuCtl *a0, MenuPage *a1)
{
    if (a1->flags & 1)
        func_00381CE0(a0, &a1->aix);
    else
        func_00380D68(a0, &a1->info);
}

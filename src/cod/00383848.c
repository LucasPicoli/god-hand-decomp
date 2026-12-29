
#include "godhand/menuCtl.h"

__attribute__((section(".text.func_00383848")))
void func_00383848(char *self)
{
    if (func_0037FE78((MenuCtl *)self, (MenuPage *)(self + 0x370)) != 0)
        self[2] = 0;
}

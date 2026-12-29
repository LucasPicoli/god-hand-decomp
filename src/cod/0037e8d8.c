#include "godhand/menuCtl.h"

__attribute__((section(".text.func_0037E8D8")))
int func_0037E8D8(MenuCtl *self)
{
    self->top = 0;
    self->pick = 0;
    return func_00385E98(self->browser) != 0;
}

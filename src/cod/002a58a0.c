#include "godhand/cFont.h"

__attribute__((section(".text.func_002A58A0")))
void func_002A58A0(cFont *self, int value)
{
    self->state.phase = value;
    func_002A58D8(self, 0xFFFFFFFF);
}

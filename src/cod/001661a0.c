#include "godhand/cSubScrMenu.h"

__attribute__((section(".text.func_001661A0")))
void func_001661A0(cSubScrMenu *self)
{
    cIDBase_move(&self->status);
    cIDBase_move(&self->items);
    cIDBase_move(&self->level);
}

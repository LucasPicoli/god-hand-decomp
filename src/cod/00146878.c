#include "godhand/cCockScroll.h"
#include "godhand/cIDBase.h"

__attribute__((section(".text.func_00146878")))
void func_00146878(cCockScroll *self)
{
    cCockScroll_reset(self);
    self->count = 0;
    cIDBase_restartAnim(&self->base);
    self->base.playing = 1;
}

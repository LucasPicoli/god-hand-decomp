#include "godhand/cMessage.h"

extern void func_002B45F0(void *);

__attribute__((section(".text.func_002B41F0")))
void func_002B41F0(cMessageWin *self)
{
    func_002B45F0(self);
    self->flags &= ~0x10;
    self->frame = 0;
}

#include "godhand/cGame.h"

__attribute__((section(".text.func_002A5AD0")))
void *func_002A5AD0(cGame *self)
{
    PathFinding(&self->path);
    return self;
}

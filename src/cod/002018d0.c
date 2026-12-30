#include "godhand/cDvd.h"

extern int func_003244C8(void *);

__attribute__((section(".text.func_002018D0")))
int func_002018D0(cDvd *self)
{
    return func_003244C8(self->cur->adxf);
}

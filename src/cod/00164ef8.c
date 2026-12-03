#include "godhand/cSubScrMenu.h"

extern void ClearFields_1614D0(void *);

/* cSubScrMenu's method in vtable word 0x41F6D4: ClearFields_1614D0, then
 * no kept file and obj.state, obj.step, unk5C and unk5D cleared. */
__attribute__((section(".text.func_00164EF8")))
void func_00164EF8(cSubScrMenu *self)
{
    ClearFields_1614D0(self);
    self->data = 0;
    self->obj.state = 0;
    self->obj.step = 0;
    self->obj.unk5C = 0;
    self->obj.unk5D = 0;
}

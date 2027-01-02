#include "godhand/cEm00.h"

extern int Obj0000_Get_Field_1560_Bit0_27DD00(int);

__attribute__((section(".text.func_00275D68")))
int func_00275D68(cEm00 *self)
{
    int child;
    if (self->emNo != 0x264)
        return 0;
    child = self->subA;
    if (child == 0)
        return 0;
    return Obj0000_Get_Field_1560_Bit0_27DD00(child) != 0;
}

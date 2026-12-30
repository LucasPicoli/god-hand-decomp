#include "godhand/cIDBase.h"

__attribute__((section(".text.func_001661A0")))
void func_001661A0(char *self)
{
    /* (cIDBaseObj *): the cIDBaseObjs at 0x100, 0x180 and 0x230 */
    cIDBase_move((cIDBaseObj *)(self + 0x100));
    cIDBase_move((cIDBaseObj *)(self + 0x180));
    cIDBase_move((cIDBaseObj *)(self + 0x230));
}

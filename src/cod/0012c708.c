#include "godhand/cObjBase.h"
#include "godhand/pl00.h"

__attribute__((section(".text.func_0012C708")))
void func_0012C708(char *self)
{
    /* (pl00 *): the prototype in pl00.h takes a char * */
    ((pl00 *)self)->unk5FC = 0x258;
    SetEffect(0, 0x4E, (cObj *)self, 0, 5, EFFECT_FOLLOW_OWNER);
}

#include "godhand/vu0.h"
#include "godhand/cModelFn.h"

__attribute__((section(".text.func_00318468")))
void func_00318468(char *self)
{
    if ((*(int *)(self + 0x250) & 2) != 0)
        return;
    cModel_calcParts((cModel *)self); /* (cModel *): self is a char * here, for its raw offsets */
    if (*(int *)(self + 0x258) < 0)
        return;
    IK_InverseKinematics(self + 0x448, self);
    /* (cModel *): self is a char * here, for its raw offsets */
    cModel_calcWorldParts((cModel *)self);
}

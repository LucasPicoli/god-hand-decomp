/* Set the unit's action type and its argument. */
#include "godhand/cSceAtUnit.h"
__attribute__((section(".text.cSceAtUnit_ActTypeSet")))
void cSceAtUnit_ActTypeSet(cSceAtUnit *self, int actType, int actArg) {
    self->actType = actType;
    self->actArg = actArg;
}

extern void func_003A52F0(void *dst, int value, int size);

/* Clear the unit and fill its header: type, parameters, flags, no id yet. */
__attribute__((section(".text.cSceAtUnit_AtInit")))
void cSceAtUnit_AtInit(cSceAtUnit *self, int type, int param38, int param3B, int actType)
{
    /* A no-op pair: one more reference to param3B gives it $s1, as retail. */
    param3B++;
    param3B--;
    func_003A52F0(self, 0, SCEATUNIT_SIZE);
    self->type = type;
    self->param3B = param3B;
    self->param38 = param38;
    self->actType = actType;
    self->flags = SCEATUNIT_FLAGS_INIT;
    self->unk39 = 8;
    self->actArg = 0x31;
    self->id = SCEATUNIT_NO_ID;
}

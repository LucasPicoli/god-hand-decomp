/* Set the unit's action type and its argument. */
#include "godhand/cSceAtManager.h"
#include "godhand/newlibString.h"
__attribute__((section(".text.cSceAtUnit_ActTypeSet")))
void cSceAtUnit_ActTypeSet(cSceAtUnit *self, int actType, int actArg) {
    self->actType = actType;
    self->actArg = actArg;
}

/* Clear the unit and fill its header: type, parameters, flags, no id yet. */
__attribute__((section(".text.cSceAtUnit_AtInit")))
void cSceAtUnit_AtInit(cSceAtUnit *self, int type, int param38, int param3B, int actType)
{
    /* A no-op pair: one more reference to param3B gives it $s1, as retail. */
    param3B++;
    param3B--;
    func_003A52F0(self, 0, sizeof(cSceAtUnit));
    self->type = type;
    self->hitKind = param3B;
    self->param38 = param38;
    self->actType = actType;
    self->flags = SCEAT_FLAGS_INIT;
    self->listNo = 8;
    self->actArg = 0x31;
    self->id = SCEAT_UNIT_NO_ID;
}

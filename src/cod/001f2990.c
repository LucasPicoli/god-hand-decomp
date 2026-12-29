#include "godhand/cIDBase.h"
#include "godhand/CustomIDPanel.h"

/* Draw both displays of the coliseum battle's id screen. */
__attribute__((section(".text.func_001F2990")))
void func_001F2990(IdUi *self)
{
    cIDBase_trans(&self->id);
    cIDBase_trans(&self->id2);
}

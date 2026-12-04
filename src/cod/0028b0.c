/* cEma6 constructor: base setup, then its method table, the room record's entry number, three vectors set to (0, 0, 0, 1) and the type name. */
#include "godhand/vu0.h"
#include "godhand/globals.h"
#include "godhand/cEma6.h"
#include "godhand/objCtor.h"

#define CEMA6_ENTRY_NONE     0xFF       /* setData.entryNo until the init copies the room record */

extern cVtEnt D_0044A408[];             /* method table */
extern void *func_0028EB00(void *self);     /* enemy base constructor */

__attribute__((section(".text.cEma6_construct")))
cEma6 *cEma6_construct(cEma6 *self)
{
    SET_EM_DATA *set;
    func_0028EB00(self);
    self->base.vtable = D_0044A408;
    /* retail keeps the record's address in a register (0x28B108); a direct field store folds to one sb */
    set = &self->setData;
    VU0_SQC2_VF0(self, EMA6_OFFSET(setData.pos));
    set->entryNo = CEMA6_ENTRY_NONE;
    VU0_SQC2_VF0(self, EMA6_OFFSET(unk1590));
    VU0_SQC2_VF0(self, EMA6_OFFSET(unk1610));
    self->base.kindName = D_00448F30;
    return self;
}

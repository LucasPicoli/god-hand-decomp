/* sn-2.95.3-136: create and set up the model object for a slot (0x2E63C0). */
#include "godhand/EspDataBank.h"
#include "godhand/cModelSetup.h"
#include "godhand/cObjGround.h"
#include "godhand/globals.h"
#include "godhand/player.h"

#define VT_INIT  8                      /* vtable entry 8, byte offset 0x40 */

__attribute__((section(".text.func_002E63C0")))
int func_002E63C0(cObjGround *self)
{
    cModelScript *script;
    char *tex;
    cObjSimple *obj;
    cVtEnt *vt;

    if (func_00306C78(D_00741DC8.res, self->modelNo, &script, &tex) == 0) {
        func_002D9F68(self, D_0044E3B0, self->modelNo);
        return 0;
    }
    /* (cObjSimple *): CreateObj returns the cGameObj every object starts as */
    obj = (cObjSimple *)CreateObj(0x500, 0xFFFF);
    self->mot = obj;
    if (obj == 0) {
        func_002D9F68(self, D_0044E3D8);
        return 0;
    }
    vt = &obj->vtable[VT_INIT];
    /* casts: the entry's untyped method, called on the object moved by its delta */
    if (((int (*)(void *))vt->pfn)((char *)obj + vt->delta) == 0) {
        func_002D9F68(self, D_0044E3F8);
        /* (cObj *), and (cModel *) below: the object's bases */
        ReleaseObj((cObj *)self->mot);
        return 0;
    }
    if (cModel_setupModel((cModel *)self->mot, script, tex, 0, 0) == 0) {
        func_002D9F68(self, D_0044E418);
        ReleaseObj((cObj *)self->mot);
        return 0;
    }
    return 1;
}

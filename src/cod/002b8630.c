/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjSimple.h"
#include "godhand/globals.h"
#include "godhand/cIDManager.h"
#include "godhand/cModelFn.h"


/* sn-2.95.3-136 matched TU. */

/* Find a texture-change mesh in the model (the second name if the first is missing) and,
 * for the object ids that have a table, start the texture exchange with `n`. */
__attribute__((section(".text.cObjSimple__SetTexChange")))
void cObjSimple__SetTexChange(cObjSimple *self, int n) {
    void *m;
    int val;

    if (self->texChangeOn == 0) {
        m = SearchData(self->pack, &D_0044B4A8, 0);
        if (m == 0) {
            m = SearchData(self->pack, &D_0044B4B0, 0);
        }
    } else {
        m = SearchData(self->pack, &D_0044B4A8, self->texChangeIdx);
        if (m == 0) {
            m = SearchData(self->pack, &D_0044B4B0, self->texChangeIdx);
        }
    }
    switch (self->actorId) {
    case 0x227:
        val = COBJ_PACK_ENTRY(self, 0x44);
        break;
    case 0x228:
        val = COBJ_PACK_ENTRY(self, 0x48);
        break;
    case 0x229:
        val = COBJ_PACK_ENTRY(self, 0x4C);
        break;
    case 0x22A:
        val = COBJ_PACK_ENTRY(self, 0x50);
        break;
    case 0x22B:
        val = COBJ_PACK_ENTRY(self, 0x54);
        break;
    case 0x22C:
        val = COBJ_PACK_ENTRY(self, 0x58);
        break;
    case 0x22D:
        val = COBJ_PACK_ENTRY(self, 0x78);
        break;
    case 0x22E:
        val = COBJ_PACK_ENTRY(self, 0x70);
        break;
    case 0x243:
        val = COBJ_PACK_ENTRY(self, 0x80);
        break;
    case 0x24A:
        val = COBJ_PACK_ENTRY(self, 0x64);
        break;
    case 0x24B:
        val = COBJ_PACK_ENTRY(self, 0x6C);
        break;
    case 0x24C:
        val = COBJ_PACK_ENTRY(self, 0x74);
        break;
    case 0x24D:
        val = COBJ_PACK_ENTRY(self, 0x7C);
        break;
    case 0x24E:
        val = COBJ_PACK_ENTRY(self, 0x88);
        break;
    case 0x271:
    case 0x272:
    case 0x273:
        val = COBJ_PACK_ENTRY(self, 0x5C);
        break;
    default:
        val = 0;
        break;
    }
    if (m != 0) {
        if (val != 0) {
            self->texFlags = self->texFlags | CMODEL_TEX_EXCHANGE;
            /* (cModel *): cObjSimple starts with cModel's fields. (cTexTable *): val is the table's
             * address as an int */
            cModel_setTextureExchange((cModel *)self, m, (cTexTable *)val, n);
        }
    }
}

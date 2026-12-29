/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjSimple.h"
#include "godhand/globals.h"
#include "godhand/cModelSetup.h"

/* Set the one-body flag; when on, hide the extra body meshes that this object id has. */
__attribute__((section(".text.cObjSimple_SetOneBodyFlag")))
void cObjSimple_SetOneBodyFlag(cObjSimple *self, int on) {
    self->oneBodyFlag = on;
    if (on == 0) {
        return;
    }
    cModel_setMeshDisplay((cModel *)self, D_0044B430, 0);
    switch (self->actorId) {
    case 0x204:
    case 0x22B:
        cModel_setMeshDisplay((cModel *)self, D_0044B438, 0);
        break;
    case 0x24A:
        cModel_setMeshDisplay((cModel *)self, D_0044B440, 0);
        cModel_setMeshDisplay((cModel *)self, D_0044B448, 0);
    case 0x240:
        cModel_setMeshDisplay((cModel *)self, D_0044B458, 0);
        break;
    case 0x201:
    case 0x228:
        cModel_setMeshDisplay((cModel *)self, D_0044B468, 0);
        break;
    case 0x242:
        cModel_setMeshDisplay((cModel *)self, D_0044B470, 0);
        cModel_setMeshDisplay((cModel *)self, D_0044B478, 0);
    case 0x243:
    case 0x244:
        cModel_setMeshDisplay((cModel *)self, D_0044B480, 0);
        break;
    case 0x251:
        cModel_setMeshDisplay((cModel *)self, D_0044B488, 0);
    default:
        break;
    }
    cModel_setMeshDisplay((cModel *)self, D_0044B490, 0);
    cModel_setMeshDisplay((cModel *)self, D_0044B498, 0);
}

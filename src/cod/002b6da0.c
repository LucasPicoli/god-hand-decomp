/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/globals.h"
#include "godhand/cModelSetup.h"

#define HAND_CHILD   27             /* child whose rotation picks the hand meshes */
#define HAND_STEP    0.17453292f    /* 10 degrees per mesh */

/* Shows one of three meshes for each hand, from the rotation of child 27 about x (RH) and z (LH):
 * 10 to under 20 degrees shows _01, 20 to under 30 shows _02, any other angle _00. Without the
 * child, shows RH_00 and LH_00. */
__attribute__((section(".text.cObjSimple_UpdateHandMesh")))
void cObjSimple_UpdateHandMesh(cObjSimple *self)
{
    int frame[3];                  /* cOmBase_childAt's dead count store */
    cOmBase *hand;
    /* (cModel *): a cObjSimple starts with cModel's fields */
    cModel *model = (cModel *)self;

    /* cOmBase_childAt takes a cOmBase *; it reads only the model's partNum and children */
    hand = cOmBase_childAt((cOmBase *)self, frame, HAND_CHILD);
    if (hand != 0) {
        float bendR = hand->rot.x;
        float bendL = hand->rot.z;
        /* a local: with HAND_STEP in both divisions, 147 instructions for 146 (retail loads it
         * once, at 0x2B6E08) */
        float step = HAND_STEP;

        cModel_setMeshDisplay(model, D_0044B4D8, 0);
        cModel_setMeshDisplay(model, D_0044B4E0, 0);
        cModel_setMeshDisplay(model, D_0044B4E8, 0);
        /* (int): the whole steps of the bend */
        switch ((int)(bendR / step)) {
        case 0:
        default:
            cModel_setMeshDisplay(model, D_0044B4D8, 1);
            break;
        case 1:
            cModel_setMeshDisplay(model, D_0044B4E0, 1);
            break;
        case 2:
            cModel_setMeshDisplay(model, D_0044B4E8, 1);
            break;
        }
        cModel_setMeshDisplay(model, D_0044B4F0, 0);
        cModel_setMeshDisplay(model, D_0044B4F8, 0);
        cModel_setMeshDisplay(model, D_0044B500, 0);
        /* (int): the whole steps of the bend */
        switch ((int)(bendL / step)) {
        case 0:
        default:
            cModel_setMeshDisplay(model, D_0044B4F0, 1);
            break;
        case 1:
            cModel_setMeshDisplay(model, D_0044B4F8, 1);
            break;
        case 2:
            cModel_setMeshDisplay(model, D_0044B500, 1);
            break;
        }
    } else {
        cModel_setMeshDisplay(model, D_0044B4D8, 1);
        cModel_setMeshDisplay(model, D_0044B4E0, 0);
        cModel_setMeshDisplay(model, D_0044B4E8, 0);
        cModel_setMeshDisplay(model, D_0044B4F0, 1);
        cModel_setMeshDisplay(model, D_0044B4F8, 0);
        cModel_setMeshDisplay(model, D_0044B500, 0);
    }
}

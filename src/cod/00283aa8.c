/* sn-2.95.3-136 */
#include "godhand/cEm00.h"
#include "godhand/cOmBase.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cEmLinked.h"

#define EMLINK_PART       2             /* child of the link whose heading sets the push */
#define EMLINK_LIFT       0.01f

/* Point the push along the heading of the link's child 2 (or of the link), then run the step. */
__attribute__((section(".text.func_00283AA8")))
void func_00283AA8(cEmLinked *self)
{
    struct {
        float m[4][4];
        cVec v;
        int childNum;
    } f;
    cGameObj *link;
    cOmBase *part;
    float angle;

    self->cloth.flag = CLOTH_F_NO_FLOOR;
    link = self->link;
    if (link != 0 && link->hp > 0) {
        VU0_SQC2_VF0(&f, 0x40);
        part = cOmBase_childAt((cOmBase *)link, &f.childNum, EMLINK_PART);
        if (part != 0) {
            f.v.x = 0.0f;
            f.v.y = 0.0f;
            f.v.z = 1.0f;
            cVec_applyMatrix(&f.v, part->mtx);
            VU0_VSUB_XYZ_IP(&f.v, 0, part->pos);
            angle = capVu0Atan2(f.v.x, f.v.z);
        } else {
            angle = link->rot.y;
        }
        MtxInitRotY(f.m[0], angle);
        f.v.x = 0.0f;
        f.v.y = EMLINK_LIFT;
        f.v.z = -EMLINK_LIFT;
        cVec_applyMatrix(&f.v, f.m);
        cVec_copy3(&self->cloth.drift, &f.v);
        self->cloth.flag = CLOTH_F_NO_FLOOR | CLOTH_F_DRIFT;
    }
    /* casts: the actor starts with cObj's fields (cObjBase.h), and its PEN_INFO records are at
     * 0x5B0, which cEm00.h has as a flag word */
    PenClothMove((cObj *)self, &self->cloth, (PEN_INFO *)&self->base.unk5B0);
}

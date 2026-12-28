/* sn-2.95.3-136 */
/* func_00276DC8: take the push direction from the link's heading (sn-2.95.3-136) */
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cEmLinked.h"

extern void MtxInitRotY(void *mtx, float angle);

/* Take the push direction from the link's heading when it can push, then run the step. */
__attribute__((section(".text.func_00276DC8")))
void func_00276DC8(cEmLinked *self)
{
    cGameObj *link;

    self->cloth.flag = CLOTH_F_NO_FLOOR;
    link = self->link;
    if (link != 0 && func_002744B8(link) != 0) {
        struct {
            float mtx[4][4];            /* 0x00 */
            cVec v;                     /* 0x40 */
        } f;

        VU0_SQC2_VF0(&f, 0x40);
        MtxInitRotY(&f.mtx[0][0], link->rot.y);
        f.v.x = 0.0f;
        f.v.y = 0.01f;
        f.v.z = -0.01f;
        cVec_applyMatrix(&f.v, f.mtx);
        cVec_copy3(&self->cloth.drift, &f.v);
        self->cloth.flag = CLOTH_F_NO_FLOOR | CLOTH_F_DRIFT;
    }
    /* casts: the actor starts with cObj's fields (cObjBase.h), and its PEN_INFO records are at
     * 0x5B0, which cEm00.h has as a flag word */
    PenClothMove((cObj *)self, &self->cloth, (PEN_INFO *)&self->base.unk5B0);
}

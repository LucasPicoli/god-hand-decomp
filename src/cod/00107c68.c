/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cloth.h"
#include "godhand/sceVu0.h"

static __inline__ void cVec_zero3(cVec *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* Put the cloth back on its parts: each joint's pos and posOld become its offset moved by the
 * part's matrix, and its speed is cleared. A cloth without joints is left alone. */
__attribute__((section(".text.func_00107C68")))
void func_00107C68(struct cObj *self, CLOTH_INFO *cloth, PEN_INFO *pen)
{
    int frame[3];               /* cOmBase_childAtIdx's copy of the part count (0x107CF0) */
    CVEC_TEMPS;
    unsigned int i;
    unsigned char *no = cloth->joint;

    for (i = 0; i < cloth->numJoints; i++, no++) {
        cParts *part = CLOTH_INFO_part(self, cloth, frame, no);
        PEN_INFO *p = &pen[*no];

        CVEC_APPLY(part->mtx, &p->offset);
        cVec_copy3(&p->pos, &ret_);
        cVec_copy3(&p->posOld, &p->pos);
        cVec_zero3(&p->speed);      /* z and y go through &speed (0x107D90 to 0x107D9C) */
    }
}

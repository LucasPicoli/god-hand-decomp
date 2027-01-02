/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cloth.h"
#include "godhand/sceVu0.h"

/* The part of joint *no: from cloth's own table when it has one, else self's child. By pointer,
 * so the joint number is read in each arm (0x107CCC, 0x107CE0). */
static __inline__ cParts *partAt(struct cObj *self, CLOTH_INFO *cloth, int *frame,
                                 const unsigned char *no)
{
    if (cloth->pPtbl != 0) {
        return cloth->pPtbl[*no];
    }
    /* (cOmBase *): the object's children are reached through cOmBase */
    return cOmBase_childAtIdx((cOmBase *)self, frame, *no);
}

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
        cParts *part = partAt(self, cloth, frame, no);
        PEN_INFO *p = &pen[*no];

        CVEC_APPLY(part->mtx, &p->offset);
        cVec_copy3(&p->pos, &ret_);
        cVec_copy3(&p->posOld, &p->pos);
        cVec_zero3(&p->speed);      /* z and y go through &speed (0x107D90 to 0x107D9C) */
    }
}

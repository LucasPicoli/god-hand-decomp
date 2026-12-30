/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 */
#include "godhand/cEmLinked.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/cloth.h"
#include "godhand/gameWork.h"
#include "godhand/cModelFn.h"

extern void func_0027A748(cEmLinked *self);

#define EMLINK_SYS_LOCK     0x40000000  /* D_00747A78: events hold the game */
#define EMLINK_STATE_HELD   4           /* state byte: run the method at table entry 11 */
#define EMLINK_F_ATTACHED   0x2         /* flag word bit: the parts follow the link */
#define EMLINK_STATE(s)     (*(unsigned char *)((char *)(s) + 0x2F4))
#define EMLINK_FLAGS(s)     (*(int *)((char *)(s) + 0x2F0))
#define EMLINK_PART_IDX(s)                                                                         \
    (*(int *)((char *)(s) + 0x21B4)) /* which child of the link it rides on */
#define EMLINK_VCALL_HELD   11

typedef void (*EmLinkFn)(void *);

static __inline__ unsigned char childOk(cOmBase *b, int *frame, int idx)
{
    int n;
    return (*frame = n = b->partNum, idx >= 0 && idx < n);
}

/* Child idx of b, or 0 when idx is out of range; the count goes to *frame. */
static __inline__ cParts *partAt(cOmBase *b, int *frame, int idx)
{
    return childOk(b, frame, idx) ? (cParts *)b->children[idx] : 0;
}

/* Per-frame follow step of an enemy that rides a linked object. While no event
 * holds the game it runs the held-state method, then either carries its parts
 * by the offset between its first part and the link's part, or copies the
 * link's position, rotation, alpha and draw flags; then it rebuilds the parts
 * and runs the push step. */
__attribute__((section(".text.func_0027A320")))
void func_0027A320(cEmLinked *self)
{
    struct {
        float d[4];
        int n[4];
        cVec r;
        cVec t;
    } fr;
    cParts *a;
    cParts *b;
    cParts *p;
    int i;

    if (D_00747A78 & EMLINK_SYS_LOCK) return;
    switch (EMLINK_STATE(self)) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case EMLINK_STATE_HELD:
        CVCALL_FN((cParts *)self, EMLINK_VCALL_HELD,
                  EmLinkFn)(CVCALL_THIS((cParts *)self, EMLINK_VCALL_HELD));
        break;
    }
    if (EMLINK_FLAGS(self) & EMLINK_F_ATTACHED) {
        if (self->link != 0) {
            VU0_SQC2_VF0(fr.d, 0);
            a = partAt((cOmBase *)self, &fr.n[0], 0);
            b = partAt((cOmBase *)self->link, &fr.n[0], EMLINK_PART_IDX(self));
            if (a != 0) {
                if (b != 0) {
                    {
                        cVec *to = b->pos;
                        cVec *from = a->pos;
                        cVec *r = &fr.r;

                        /* d = to - from through the vector class's return slot */
                        VU0_SQC2_VF0_MEM(&fr.t, 0);
                        VU0_VSUB_XYZ_MEM(&fr.t, 0, to, from);
                        VU0_LQC2(4, &fr.t, 0);
                        VU0_SQC2_MEM(4, &fr.r, 0);
                        if ((cVec *)fr.d != r) {
                            fr.d[0] = fr.r.x;
                            fr.d[1] = fr.r.y;
                            fr.d[2] = fr.r.z;
                        }
                    }
                    p = ((cParts *)self)->next;
                    for (i = 0; i < ((cOmBase *)self)->partNum; i++) {
                        p->mtx[12] += fr.d[0];
                        p->mtx[13] += fr.d[1];
                        p->mtx[14] += fr.d[2];
                        p = p->next;
                    }
                    /* casts: the actor starts with cObj's fields, and its PEN_INFO records are
                     * at 0x5B0, which cEm00.h has as a flag word */
                    func_00107C68((struct cObj *)self, &self->cloth,
                                  (PEN_INFO *)((char *)self + 0x5B0));
                }
            }
        }
    }
    if (self->link != 0) {
        b = partAt((cOmBase *)self->link, (int *)&fr.d[0], EMLINK_PART_IDX(self));
        cVec_copy3(((cParts *)self)->pos, ((cParts *)self->link)->pos);
        if (b != 0) {
            a = partAt((cOmBase *)self, (int *)&fr.d[0], 0);
            cVec_copy3(a->pos, b->pos);
        }
        cVec_copy3(&((cParts *)self)->rot, &b->rot);
        ((cModel *)self)->tint.w = ((cModel *)self->link)->tint.w;
        ((cModel *)self)->objFlags &= 0xFFFFFFEF;
        ((cModel *)self)->objFlags |= ((cModel *)self->link)->objFlags & 0x10;
        if (((cModel *)self->link)->objFlags & CMODEL_F_HIDDEN) {
            ((cModel *)self)->objFlags |= CMODEL_F_HIDDEN;
        } else {
            ((cModel *)self)->objFlags &= ~CMODEL_F_HIDDEN;
        }
    }
    cModel_calcParts((cModel *)self); /* (cModel *): cEmLinked starts with cModel's fields */
    func_0027A748(self);
}

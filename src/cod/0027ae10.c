/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmLinked.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/vu0.h"

/* Follows the link; does nothing while GAMEFLAG_FREEZE is set. In mode 4 it first calls the method
 * at table offset 0x58. With unk2F0 bit 1 and a link, it moves every part matrix by the link's
 * part linkPart less the enemy's part 0 (when both parts exist) and runs func_00107C68 on the
 * cloth. With a link, it takes the link's position (and puts part 0 on the link's part) when that
 * part exists, then its rot, its alpha and its see-through and hidden bits. Last, cModel_calcParts
 * and func_0027B240. */
__attribute__((section(".text.func_0027AE10")))
void func_0027AE10(cEmLinked *self)
{
    if (D_007474A0.flags5D8 & GAMEFLAG_FREEZE) {
        return;
    }
    switch (self->base.mode) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        CEM00_VCALL0(&self->base, unk5C);
        break;
    }
    if (self->base.unk2F0 & 2) {
        if (self->link != 0) {
            cVec d;
            int frame[3];
            CVEC_TEMPS;
            cOmBase *theirs;
            cOmBase *mine;

            CVEC_ZERO(d);
            /* (cOmBase *), here and below: both start with cOmBase's fields; (struct cObj *),
             * (cModel *): with cObj's and cModel's. (PEN_INFO *): the record at unk5B0 */
            mine = cOmBase_childAt((cOmBase *)self, frame, 0);
            theirs = cOmBase_childAtIdx((cOmBase *)self->link, frame, self->linkPart);
            if (mine != 0 && theirs != 0) {
                struct cParts *part;
                int i;

                EMLINK_SET_SUB(d, theirs->pos, mine->pos);
                part = self->base.next;
                for (i = 0; i < self->base.partNum; i++) {
                    part->mtx[12] += d.x;
                    part->mtx[13] += d.y;
                    part->mtx[14] += d.z;
                    part = part->next;
                }
                func_00107C68((struct cObj *)self, &self->cloth, (PEN_INFO *)&self->base.unk5B0);
            }
        }
    }
    if (self->link != 0) {
        int frame[3];
        cOmBase *theirs;
        cOmBase *mine;

        theirs = cOmBase_childAtIdx((cOmBase *)self->link, frame, self->linkPart);
        if (theirs != 0) {
            cVec_copy3(self->base.pos, self->link->pos);
            mine = cOmBase_childAt((cOmBase *)self, frame, 0);
            cVec_copy3(mine->pos, theirs->pos);
        }
        cVec_copy3(&self->base.rot, &self->link->rot);
        self->base.tint.w = self->link->tint.w;
        self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        self->base.objFlags |= self->link->objFlags & GAMEOBJ_OBJ_SEE_THROUGH;
        if (self->link->objFlags & CMODEL_F_HIDDEN) {
            self->base.objFlags |= CMODEL_F_HIDDEN;
        } else {
            self->base.objFlags &= ~CMODEL_F_HIDDEN;
        }
    }
    cModel_calcParts((cModel *)self);
    /* (char *): the parameter type of its definition (00276e90.c) */
    func_0027B240((char *)self);
}

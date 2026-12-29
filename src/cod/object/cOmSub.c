/* TU: cOmSub [object] - recovered C++ class. */
#include "include_asm.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmSub.h"

struct cOmSub_move_entry { short off; short pad; int (*fn)(); };
extern struct cOmSub_move_entry D_00429D80[3];

__attribute__((section(".text.cOmSub_move")))
int cOmSub_move(cOmSub *self) {
    struct cOmSub_move_entry tbl[3];
    int idx;
    if (self->ent == 0) return 0;
    memcpy(tbl, D_00429D80, 0x18);
    idx = self->type;
    /* cast: off is the byte adjustment to self of a pointer to member */
    return tbl[idx].fn((char *)self + tbl[idx].off);
}

__attribute__((section(".text.cOmSub_initMove1_pos")))
void cOmSub_initMove1_pos(cOmSub *self, struct cObj *obj, int idx, unsigned int frames,
                          const cVec *travel, float easeIn, float easeOut)
{
    /* cOmBase_childAt stores the child count here (0x1C68B8). As a plain int, one instruction short
     * of retail (50 for 51); [3] is what matches. */
    int frame[3];
    cOmBase *ent;

    if (obj != 0) {
        if (idx >= 0) {
            /* without this local, one instruction short of retail (50 for 51). cast: childAt reads
             * partNum and children, which cObj has at the same offsets (CMODEL_FIELDS) */
            cOmBase *child = cOmBase_childAt((cOmBase *)obj, frame, idx);

            ent = child;
        } else {
            ent = (cOmBase *)obj; /* cast: only cObj fields of ent are read below */
        }
        if (ent != 0) {
            self->obj = obj;
            self->ent = ent;
            if (idx >= 0)
                self->pos = ent->anchor;
            else
                self->pos = ent->pos;
            cVec_copy3(&self->basePos, self->pos);
            cVec_copy3(&self->baseRot, &ent->rot);
        }
    }
    func_001C6968(self, frames, travel, easeIn, easeOut);
}

__attribute__((section(".text.cOmSub_initMove1_ang")))
void cOmSub_initMove1_ang(cOmSub *self, struct cObj *obj, int idx, unsigned int frames,
                          const cVec *turn, float easeIn, float easeOut, unsigned int flags)
{
    /* cOmBase_childAt stores the child count here (0x1C69AC). As a plain int, one instruction short
     * of retail (52 for 53); [3] is what matches. */
    int frame[3];
    cOmBase *ent;

    flags |= 2;
    if (obj != 0) {
        if (idx >= 0) {
            /* without this local, one instruction short of retail (52 for 53). cast: childAt reads
             * partNum and children, which cObj has at the same offsets (CMODEL_FIELDS) */
            cOmBase *child = cOmBase_childAt((cOmBase *)obj, frame, idx);

            ent = child;
        } else {
            ent = (cOmBase *)obj; /* cast: only cObj fields of ent are read below */
        }
        if (ent != 0) {
            self->obj = obj;
            self->ent = ent;
            if (idx >= 0)
                self->pos = ent->anchor;
            else
                self->pos = ent->pos;
            cVec_copy3(&self->basePos, self->pos);
            cVec_copy3(&self->baseRot, &ent->rot);
        }
    }
    func_001C6A60(self, frames, turn, easeIn, easeOut, flags);
}

INCLUDE_ASM("nonmatching", cOmSub_setEndPos);

/* Set the walking direction of the move record (1 = backwards): store the
 * flag, load the current pair from the end pair (swapped when reversed), run
 * the two recompute steps, then recalculate the model parts. */

extern void func_001C7310(cOmSub *self);
extern void cModel_calcParts(void *model);

__attribute__((section(".text.cOmSub_setReverse")))
void cOmSub_setReverse(cOmSub *self, int reverse) {
    unsigned int i;
    void **part;
    if (reverse == COMSUB_REVERSED)
        self->reverse = reverse;
    else
        self->reverse = 0;
    self->mode = 0;
    if (reverse == COMSUB_REVERSED) {
        self->curA = self->endB;
        self->curB = self->endA;
    } else {
        self->curA = self->endA;
        self->curB = self->endB;
    }
    func_001C7138(self);
    func_001C7310(self);
    if (self->obj != 0) {
        cModel_calcParts(self->obj);
        part = self->part;
        for (i = 0; i < COMSUB_PART_COUNT; i++, part++) {
            if (*part != 0)
                cModel_calcParts(*part);
        }
    }
}

/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDBase.h"

/* Clear the entry's jitter and step each of its animators once. */
static inline void step_ent(cIDBaseObj *self, cIDBaseEnt *ent)
{
    ent->jit[0] = 0;
    ent->jit[1] = 0;
    ent->jit[3] = 0;
    ent->jit[4] = 0;
    ent->jit[2] = 0;
    func_002ABC18(self, ent);
    func_002ABC30(self, ent);
    func_002ABCE8(self, ent);
    func_002ABD30(self, ent);
    func_002ABD78(self, ent);
    func_002ABDC0(self, ent);
    cIDBase_stepMoveAnim(self, ent);
    func_002AC1C0(self, ent);
    IdEnt_stepCurveRotation(self, ent);
    func_002AC378(self, ent);
}

/* Restart ent: clear the display's frame counter, b1D and b1E, then return if ent is 0.
 * Otherwise step it, and set (setBits nonzero) or clear its flag bits 0x0400-0x4000; every
 * entry whose parent is ent is stepped the same way with those bits cleared. */
__attribute__((section(".text.func_002AC9B8")))
void func_002AC9B8(cIDBaseObj *self, cIDBaseEnt *ent, unsigned short setBits)
{
    cIDBaseEnt *child;
    int i;

    self->frame = 0;
    self->b1D = 0;
    self->b1E = 0;
    if (ent == 0)
        return;
    step_ent(self, ent);
    if (setBits == 0) {
        ent->flags &= ~IDENT_FLAG_ANIM_ON;
        ent->flags &= ~0x2000;
        ent->flags &= ~0x1000;
        ent->flags &= ~0x800;
        ent->flags &= ~IDENT_FLAG_ANIM_DONE;
    } else {
        ent->flags |= 0x7C00;
    }
    for (i = 0; i < self->entNum; i++) {
        if (ent == self->ent[i].parent) {
            child = &self->ent[i];
            step_ent(self, child);
            child->flags &= ~IDENT_FLAG_ANIM_ON;
            child->flags &= ~0x2000;
            child->flags &= ~0x1000;
            child->flags &= ~0x800;
            child->flags &= ~IDENT_FLAG_ANIM_DONE;
        }
    }
}

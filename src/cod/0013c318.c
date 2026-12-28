/* sn-2.95.3-136 matched TU. */

#include "godhand/cCockAlert.h"

/* A helper, not ent->flags & IDENT_FLAG_NO_DRAW in the ifs: without it, 97 for 123
 * instructions. */
static __inline__ int cCockAlert_noDraw(const cIDBaseEnt *ent)
{
    return ent->flags & IDENT_FLAG_NO_DRAW;
}

/* One entry; retail has this written out for each of the four. The && tests stay flat: nested
 * ifs give 97 for 123 instructions. */
static __inline__ void cCockAlert_showEnt(cCockAlert *self, int i)
{
    if (cCockAlert_noDraw(self->ent[i]) && (self->showBits & COCKALERT_SHOW(i)))
        self->ent[i]->flags &= ~IDENT_FLAG_NO_DRAW;
    else if (!cCockAlert_noDraw(self->ent[i]) && !(self->showBits & COCKALERT_SHOW(i)))
        self->ent[i]->flags |= IDENT_FLAG_NO_DRAW;
}

/* func_00140E58 calls this through cCockAlert's table (the word at 0x41DCA4). It shows each
 * entry whose COCKALERT_SHOW bit is set and hides each whose bit is clear, clears the four
 * bits and advances the display. */
__attribute__((section(".text.func_0013C318")))
void func_0013C318(cCockAlert *self)
{
    cCockAlert_showEnt(self, 0);
    cCockAlert_showEnt(self, 1);
    cCockAlert_showEnt(self, 2);
    cCockAlert_showEnt(self, 3);
    /* One clear per bit: one mask of all four gives 114 for 123 instructions. */
    self->showBits &= ~COCKALERT_SHOW(0);
    self->showBits &= ~COCKALERT_SHOW(1);
    self->showBits &= ~COCKALERT_SHOW(2);
    self->showBits &= ~COCKALERT_SHOW(3);
    cIDBase_move(&self->base);
}

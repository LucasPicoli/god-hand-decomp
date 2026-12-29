/* sn-2.95.3-136 matched TU. */

#include "godhand/cModel.h"
#include "godhand/cCollisionScroll.h"

/* Unlink body from the owner's list, delete it and count it out; nothing when it is not listed.
 * Built with call_loop_pad: retail has a nop at 0x12EC8C in the search loop. */
__attribute__((section(".text.func_0012EC58")))
void func_0012EC58(cCollisionScroll *self, cCollisionScrollSolid *body)
{
    cCollisionScrollSolid *prev;
    cCollisionScrollSolid *cur;

    prev = 0;
    for (cur = self->firstBody; cur != 0 && body != cur; cur = cur->next)
        prev = cur;
    if (cur == 0)
        return;
    if (cur != self->firstBody)
        prev->next = cur->next;
    else
        self->firstBody = cur->next;
    /* a delete: retail tests the pointer again (0x12ECB8); without it, 37 for 38 instructions */
    if (cur != 0) {
        /* casts: cCollisionScroll.h leaves the table untyped, cVtEnt leaves the method untyped, and
         * the table's delta is in bytes. Entry 1 is the destructor; 3 also frees the body. */
        const cVtEnt *dtor = &((const cVtEnt *)cur->vt)[1];

        /* casts: as above */
        ((void (*)(void *, int))dtor->pfn)((char *)cur + dtor->delta, 3);
    }
    self->bodyNum--;
}

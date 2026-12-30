/* sn-2.95.3-136: func_00140718, rebuilds the item draw order with the selected item first (bright) and
 * the others dimmed, nearest-left items before the right ones. */
#include "godhand/TrackSet.h"

__attribute__((section(".text.func_00140718")))
void func_00140718(TrackSet *m, int sel, int force)
{
    int i;
    int n;

    if (m->wait != 0 && force == 0)
        return;
    m->wait += 10;
    n = 1;
    m->slotPtr[0] = &m->slot[sel];
    cIDBase_getIDWork(&m->slot[sel].base, 0)->colorBase.c[3] = 0x80;
    for (i = sel - 1; i >= 0; i--) {
        m->slotPtr[n++] = &m->slot[i];
        cIDBase_getIDWork(&m->slot[i].base, 0)->colorBase.c[3] = 0x20;
    }
    for (i = sel + 1; i < m->count; i++) {
        m->slotPtr[n++] = &m->slot[i];
        cIDBase_getIDWork(&m->slot[i].base, 0)->colorBase.c[3] = 0x20;
    }
}

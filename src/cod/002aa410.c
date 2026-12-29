/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDBase.h"
#include "godhand/globals.h"


/* Nonzero when *flags has any bit of mask. Retail walks a pointer to the flags beside the one to
 * the entry (0x2AA438, 0x2AA440), as a test given their address does; the helper is our guess. */
static __inline__ int flagOn(const int *flags, int mask)
{
    return *flags & mask;
}

/* Returns the active entry with this id; with no entry table or no such entry, the shared
 * spare entry. D_005CB300 is bytes in globals.h, so each return casts it. */
__attribute__((section(".text.cIDBase_getIDWork")))
cIDBaseEnt *cIDBase_getIDWork(cIDBaseObj *self, int id)
{
    int i;

    if (self->ent == 0)
        return (cIDBaseEnt *)D_005CB300; /* cast: the spare entry */
    for (i = 0; i < self->entNum; i++) {
        if (flagOn(&self->ent[i].flags, IDENT_FLAG_ACTIVE) && self->ent[i].id == id)
            return &self->ent[i];
    }
    return (cIDBaseEnt *)D_005CB300; /* cast: the spare entry */
}

/* TU: cCockItem [casino] - recovered C++ class. */
#include "include_asm.h"
#include "godhand/cIDManager.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"
#include "godhand/cCockItem.h"

extern int cDvd_ReadAlloc();
extern void cDvd_CheckWait();
extern char D_00583F20[];

/* Load the ticket's message pack, unless ticket already holds one: read the
 * file cIDManager_getLocalFileName names from D_0041E030 into ticket, wait for
 * the read, register it as id resource 0x19, build the ticket display from it
 * and start it playing (playing is set again after cIDBase_restartAnim). */
__attribute__((section(".text.cCockItem_LoadTicket")))
void cCockItem_LoadTicket(cCockItem *self) {
    char buf[0x40];
    cIDBaseObj *id;
    int r;

    if (self->ticket != 0) {
        return;
    }
    cIDManager_getLocalFileName(D_003C2388, buf, D_0041E030, -1);
    id = &self->ticketBase;
    r = cDvd_ReadAlloc(D_00583F20, buf, &self->ticket, &D_00754220, 0, 0, 0, 0);
    self->readId = r;
    cDvd_CheckWait(D_00583F20, r);
    cIDManager_setIDData(*D_003C2384, 0x19, self->ticket);
    cIDBase_initialize(id, 0x19, 0);
    cIDBase_restartAnim(id);
    id->playing = 1;
}

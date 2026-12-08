#include "godhand/cCockLastBossBar.h"
#include "godhand/cIDManager.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"

extern char D_00583F20[];
extern int cDvd_ReadAlloc(void *dvd, char *name, void **out, void *heap, int a, int b, int c, int d);
extern void cDvd_CheckWait(void *dvd, int id);
extern void cIDBase_initialize(cCockLastBossBar *self, int pack, int a);
extern void cIDBase_restartAnim(cCockLastBossBar *self);

/* Prepare the final boss bar for the room: load the message pack once, initialise the display and look the four entries up by id. */
__attribute__((section(".text.cCockLastBossBar_roomInit")))
void cCockLastBossBar_roomInit(cCockLastBossBar *self)
{
    char name[0x40];
    unsigned short i;
    if (self->data == 0) {
        cIDManager_getLocalFileName(D_003C2388, name, D_0041E090, -1);
        self->readId = cDvd_ReadAlloc(D_00583F20, name, &self->data, &D_00754220, 0, 0, 0, 0);
        cDvd_CheckWait(D_00583F20, self->readId);
        cIDManager_setIDData(*D_003C2384, COCKLASTBOSSBAR_MSG_PACK, self->data);
        cIDBase_initialize(self, COCKLASTBOSSBAR_MSG_PACK, 0);
    }
    cIDBase_restartAnim(self);
    self->unkA0 = 0x20000000;
    self->unkA4 = 1.0f;
    for (i = 0; i < COCKLASTBOSSBAR_ENT_NUM; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->base, i);
    }
    self->flag79 = 0;
    self->flag7A = 0;
    self->flag7B = 0;
    self->flag7C = 0;
}

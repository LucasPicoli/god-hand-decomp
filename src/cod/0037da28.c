/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/heapArena.h"
#include "godhand/criStm.h"
#include "godhand/menuCtl.h"
#include "godhand/StdStringInl.h"

__attribute__((section(".text.func_0037DA28")))
MenuCtl *func_0037DA28(MenuCtl *self)
{
    int i;
    int k;
    StdString *name = self->name;

    for (i = 9; i != -1; --i) {
        StdString_init(name);
        ++name;
    }
    StdString_init(&self->aixName);
    StdString_init(&self->afsName);
    StdString_init(&self->acxName);

    /* the fields before browser */
    func_003A52F0(self, 0, (char *)&self->browser - (char *)self);
    self->browser = func_00385A68(func_0030F550(sizeof(FileBrowser)),
                                  D_0045C130, 4, D_003F2878);
    func_003A52F0(self->slot, 0, sizeof(self->slot));
    /* snd and sndInfo in one call (0x37DB84) */
    func_003A52F0(&self->snd, 0, sizeof(self->snd) + sizeof(self->sndInfo));
    func_003A52F0(&self->page, 0, sizeof(self->page));
    func_003A52F0(&self->list, 0, sizeof(self->list));

    for (i = 0; i < 10; ++i) {
        self->slot[i].unk06 = 127;
        self->slot[i].unk08 = -128;
        self->slot[i].unk0A = -128;
    }
    self->list.unk06 = 127;
    self->list.unk08 = -128;
    self->list.unk0A = -128;
    for (k = 0; k < 5; ++k) {
        self->snd.index[k] = 127;
        self->snd.panL[k] = -128;
        self->snd.panR[k] = -128;
        self->page.index[k] = 127;
        self->page.panL[k] = -128;
        self->page.panR[k] = -128;
    }
    return self;
}

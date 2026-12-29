/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/cOmBase.h"
#include "godhand/pl00.h"

void cCamManager_setPartsCamera(void *cam, int mode);
void cPartsCamera_SetParts(void *parts, pl00 *obj, cOmBase *a2, cOmBase *a3);

__attribute__((section(".text.func_00124EC0")))
void func_00124EC0(pl00 *self)
{
    cCamManager *cam;
    void *parts;
    cOmBase *a;
    cOmBase *b;
    int n;
    int lim;
    int spill[2];

    cam = &D_00463050;
    cCamManager_setPartsCamera(cam, 0);
    parts = cam->partsCam;

    n = self->base.partNum;
    spill[0] = n;
    lim = 0x1B;
    if (lim < n) {
        a = self->base.children[0x1B];
    } else {
        a = 0;
    }

    n = self->base.partNum;
    spill[0] = n;
    lim = 0x1C;
    if (lim < n) {
        b = self->base.children[0x1C];
    } else {
        b = 0;
    }

    cPartsCamera_SetParts(parts, self, a, b);
    self->unk15F4 |= 2;
}

/* TU: cCamManager [camera] - recovered C++ class. */
#include "include_asm.h"
#include "godhand/cCamManager.h"

struct cCamManager;

__attribute__((section(".text.cCamManager_setPlCamera")))
void cCamManager_setPlCamera(struct cCamManager *self, unsigned char a1)
{
    int *a0 = (int *)self;    /* the body works on the manager as words */

    if (a0[0x1028/4] != 1 && a0[0x1028/4] != 0x10) {
        if (a1) {
            func_00138CA8(a0, a0, D_005CAFF0[0], a1);
        }
        a0[0x102C/4] = a0[0x1028/4];
        self->prevCamera = D_005CAFF0[0];
        D_005CAFF0[0] = (struct cCamera *)a0; /* (struct cCamera *): a0 is an int * here */
        a0[0x1028/4] = 1;
    }
}


__attribute__((section(".text.cCamManager_setMotCamera")))
void cCamManager_setMotCamera(char *a0, unsigned char a1)
{
    if (*(int *)(a0 + 0x1028) != 4 && *(int *)(a0 + 0x1028) != 0x10) {
        if (a1) {
            func_00138CA8(a0, a0 + 0x530, D_005CAFF0[0], a1);
        }
        *(int *)(a0 + 0x102C) = *(int *)(a0 + 0x1028);
        /* (cCamManager *): a0 is the manager, held as a char * */
        ((cCamManager *)a0)->prevCamera = D_005CAFF0[0];
        /* (struct cCamera *): the camera inside the manager */
        D_005CAFF0[0] = (struct cCamera *)(a0 + 0x530);
        *(int *)(a0 + 0x1028) = 4;
    }
}


__attribute__((section(".text.cCamManager_setSubScrCamera")))
void cCamManager_setSubScrCamera(cCamManager *self, unsigned char a1)
{
    if (self->mode != CAMMGR_MODE_SUBSCR && self->mode != 0x10) {
        if (a1) {
            func_00138CA8(self, &self->subScr, D_005CAFF0[0], a1);
        }
        self->prevMode = self->mode;
        self->prevCamera = D_005CAFF0[0];
        D_005CAFF0[0] = &self->subScr;
        cCamera_reset(&self->subScr);
        self->mode = CAMMGR_MODE_SUBSCR;
    }
}

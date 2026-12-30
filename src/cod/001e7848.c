/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/DogRace.h"
#include "godhand/CustomIDPanel.h"

extern int cCamManager_setSubScrCamera();
extern int cIDBase_release();

/* clone */


__attribute__((section(".text.func_001E7848")))
void func_001E7848(void *a0, int number) {
    /* (CustomIDWork *): a0 is untyped; the ID work record is at 0x1C4 */
    CustomIDWork_SetNumber((CustomIDWork *)((char *)a0 + 0x1C4), number);
}

/* clone */


__attribute__((section(".text.func_001E7868")))
void func_001E7868(void *a0, int number) {
    /* (CustomIDWork *): a0 is untyped; the ID work record is at 0x240 */
    CustomIDWork_SetNumber((CustomIDWork *)((char *)a0 + 0x240), number);
}

/* clone */


__attribute__((section(".text.func_001E7888")))
void func_001E7888(void *a0, int number) {
    /* (CustomIDWork *): a0 is untyped; the ID work record is at 0x2BC */
    CustomIDWork_SetNumber((CustomIDWork *)((char *)a0 + 0x2BC), number);
}

/* clone */


__attribute__((section(".text.func_001E78A8")))
void func_001E78A8(void *a0, int number) {
    /* (CustomIDWork *): a0 is untyped; the ID work record is at 0x338 */
    CustomIDWork_SetNumber((CustomIDWork *)((char *)a0 + 0x338), number);
}

/* clone */


__attribute__((section(".text.func_001E78C8")))
void func_001E78C8(void *a0, int number) {
    /* (CustomIDWork *): a0 is untyped; the ID work record is at 0x3B4 */
    CustomIDWork_SetNumber((CustomIDWork *)((char *)a0 + 0x3B4), number);
}

/* clone */


__attribute__((section(".text.func_001E78E8")))
void func_001E78E8(void *a0, int number) {
    /* (CustomIDWork *): a0 is untyped; the ID work record is at 0x430 */
    CustomIDWork_SetNumber((CustomIDWork *)((char *)a0 + 0x430), number);
}

/* clone */



__attribute__((section(".text.func_001EB718")))
void func_001EB718(DogRace *self, cVec *eye, cVec *target) {
    cVec *camEye;
    cVec *camTarget;

    cCamManager_setSubScrCamera(&D_00463050, 0);
    self->cam = &D_00463050.subScr;
    camEye = &D_00463050.subScr.eye;
    if (eye != camEye) {
        camEye->x = eye->x;
        camEye->y = eye->y;
        camEye->z = eye->z;
    }
    camTarget = &self->cam->target;
    if (camTarget != target) {
        camTarget->x = target->x;
        camTarget->y = target->y;
        camTarget->z = target->z;
    }
}

/* clone */



__attribute__((section(".text.func_001EB9F8")))
void func_001EB9F8(void) {
    cCamManager_setPlCamera(&D_00463050, 0);
}

/* clone */


__attribute__((section(".text.func_001ECBD0")))
void func_001ECBD0(void *a0) { cIDBase_release((char *)a0 + 0x10); }

/* clone */


__attribute__((section(".text.func_001ED490")))
void func_001ED490(DogRaceResult *self, int number) { CustomIDWork_SetNumber(&self->elem[37], number); }

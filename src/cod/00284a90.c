#include "godhand/cEmManage.h"
#include "godhand/cIDManager.h"
#include "godhand/drawQueue.h"
#include "godhand/cFont.h"

extern int D_00448CA0;
extern int D_00448E20;

__attribute__((section(".text.ResetStateVtable_284A90")))
void ResetStateVtable_284A90(int a0, int a1) {
    *(int *)((char *)a0 + 0x214) = (int)&D_00448CA0;
    func_002A84A8();
    if (*(int *)((char *)a0 + 0x15C4) != 0) {
        SetField_630_1C2370(*(int *)((char *)a0 + 0x15C4));
        *(int *)((char *)a0 + 0x15C4) = 0;
    }
    ChildOwner_releaseChild(a0);
    func_0028EB88(a0, a1);
}

/* 1 if either of the two actors the manager keeps in slots 0 and 1 is firing. */
__attribute__((section(".text.IsAnyActorActive_289418")))
int IsAnyActorActive_289418(void) {
    unsigned int i;
    cOmbb *bomb;
    for (i = 0; i < COMBB_ROOM_NUM; i++) {
        bomb = func_002948C8(&D_005864F0, i);
        if (bomb != 0) {
            if (cOmbb_ckFire(bomb) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((section(".text.ResetAltStateVtable_289788")))
void ResetAltStateVtable_289788(int a0, int a1) {
    *(int *)((char *)a0 + 0x214) = (int)&D_00448E20;
    func_002A84A8();
    if (*(int *)((char *)a0 + 0x15B0) != 0) {
        SetField_630_1C2370(*(int *)((char *)a0 + 0x15B0));
        *(int *)((char *)a0 + 0x15B0) = 0;
    }
    cCollisionSolidManage_ReleaseUnit_289E10(a0);
    func_0028EB88(a0, a1);
}

__attribute__((section(".text.BuildGifPacket_2A5930")))
void BuildGifPacket_2A5930(cFont *self) {
    int *t0;
    /* (char *): the definition takes char * */
    t0 = func_002A4F30((char *)self, 0x10);
    if (t0 != 0) {
        *(long *)((char *)t0 + 0x0) = 0x70000000;
        *(int *)((char *)t0 + 0x8) = 0x11000000;
        *(int *)((char *)t0 + 0xC) = 0;
        /* (void *): state.kind is an int */
        func_0031A650(D_00754C80, self->state.phase, self->state.phaseArg,
                      (void *)self->state.kind, t0);
    }
}

__attribute__((section(".text.cIDManager_systemInit")))
void cIDManager_systemInit(cIDManager *self, unsigned int *data) {
    func_003A52F0(self->job, 0, sizeof(self->job));
    self->poolUsed = 0;
    self->jobNum = 0;
    func_002ACCD8(self);
    cIDManager_setIDData(self, 1, data);
}

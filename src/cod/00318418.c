/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjBase.h"
#include "godhand/objFactory.h"
#include "godhand/globals.h"
#include "godhand/sndTiming.h"

extern char D_00450CE8[];

/* clone */



__attribute__((section(".text.func_00318418")))
void func_00318418(struct cObjBase *self, int flags) {
    self->vtable = D_00450B28;
    cObjBase__dtor(self, flags);
}

/* clone */



__attribute__((section(".text.func_00318518")))
void func_00318518(struct cObjBase *self, int flags) {
    self->vtable = D_00450C38;
    cObjBase__dtor(self, flags);
}

/* clone */



__attribute__((section(".text.func_0031A018")))
void func_0031A018(void *a0, int flags) {
    *(char**)((char*)a0+0x214) = D_00450CE8;
    cObj__dtor(a0, flags);
}

/* clone */



__attribute__((section(".text.func_00335B40")))
int func_00335B40(int *a0) {
    if (a0) {
        return *(int *)((char *)a0 + 36);
    }
    LSC_CallErrFunc(&D_00454D68);
    return -1;
}

/* clone */



__attribute__((section(".text.sdeIssLumpProcess")))
void sdeIssLumpProcess(void) {
    SndTiming *base = &D_0076A790;
    unsigned short *p = &base->lumpFlag;
    unsigned short v;
    v = *p;
    if (v & 0x1) {
        base->lumpFlag = v & 0xFFFE;
        SeqNode_setSubByKind(1, 1);
        v = base->lumpFlag;
    }
    if (v & 0x2) {
        base->lumpFlag = v & 0xFFFD;
        SeqNode_setSubByKind(1, 2);
    }
}

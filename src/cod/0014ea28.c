#include "godhand/cGameObj.h"
#include "godhand/cIDManager.h"
#include "godhand/cIDObj.h"
#include "godhand/newlibMalloc.h"
#include "godhand/newlibStdio.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"
#include "godhand/kagePacket.h"
#include "godhand/cDvd.h"
#include "godhand/cTaskManager.h"
#include "godhand/cTaskWork.h"
#include "godhand/menuCtl.h"
#include "godhand/adxPly.h"

/* sn-2.95.3-136 matched TU. */

extern int D_0041EBE8;
extern void (*D_003C4908)(void);
extern void func_0031C900(int a0);

/* The cObjBase part of the destructor: put this class's vtable back, then run
 * the cObj destructor. */
__attribute__((section(".text.cObjBase__dtor")))
void cObjBase__dtor(struct cObjBase *self, int flags) {
    self->vtable = (cVtEnt *)&D_0041EBE8;
    cObj__dtor(self, flags);
}

__attribute__((section(".text.cGameObj__dtor")))
void cGameObj__dtor(struct cGameObj *self, int flags) {
    self->vtable = D_0044AE28;
    cObjBase__dtor((struct cObjBase *)self, flags);
}

__attribute__((section(".text.func_00201228")))
void func_00201228(cDvd *self, cDvdJob *job) {
    func_003A52F0(job, 0, sizeof(cDvdJob));
}

__attribute__((section(".text.__terminate")))
void __terminate(void) {
    D_003C4908();
}

__attribute__((section(".text.func_00380EB0")))
void func_00380EB0(MenuCtl *a0, MenuInfo *a1, MenuList *a2)
{
    int t;
    /* (AdxPly **): the player handle at 0x30, by raw offset; the same twice below */
    ADXT_Stop(*(AdxPly **)((char*)a1+0x30));
    if (*(unsigned char*)((char*)a2+0x0) != 0) {
        *(char*)((char*)a2+0x0) = 0;
        func_0032B300(*(AdxPly **)((char*)a1+0x30), 0);
    }
    ADXT_Destroy(*(AdxPly **)((char*)a1+0x30));
    t = *(int*)((char*)a1+0x34);
    *(int*)((char*)a1+0x30) = 0;
    func_0031C900(t);
}

__attribute__((section(".text.__sinit")))
void __sinit(struct _reent *ptr)
{
    FILE *iob = ptr->__sf;
    ptr->__cleanup = func_003A6290;
    ptr->__sdidinit = 1;
    std(iob, 4, 0, ptr);
    std(&ptr->__sf[1], 9, 1, ptr);
    std(&ptr->__sf[2], 0xA, 2, ptr);
    ptr->__sglue._iobs = iob;
    ptr->__sglue._niobs = 3;
    ptr->__sglue._next = 0;
}

__attribute__((section(".text.func_003A7C70")))
void *func_003A7C70(unsigned int n)
{
    void *r;
    __malloc_lock(D_003FA62C);
    r = _malloc_r(D_003FA62C, n);
    __malloc_unlock(D_003FA62C);
    return r;
}

__attribute__((section(".text.func_00161500")))
void *func_00161500(cIDObj *self, char *name)
{
    char local[0x40];
    if (self->resHandle == 0) {
        int r;
        cIDManager_getLocalFileName(D_003C2388, local, name, -1);
        r = cDvd_ReadAlloc(&D_00583F20, local, &self->resHandle, &D_00754230, 0, 0, 0, 0);
        self->readId = r;
        cDvd_CheckWait(&D_00583F20, r);
    }
    return self->resHandle;
}

/* Remember the shadow data and its two work areas, and initialise each work
 * area. */
__attribute__((section(".text.cObjBase_KageInit")))
void cObjBase_KageInit(cObjBase *self, char *work, void *shadowData)
{
    int offset = 0;
    int left = 1;
    self->shadowData = shadowData;
    self->kageWork = work;
    do {
        left = left - 1;
        /* (KagePacket *): kageWork is a char * */
        func_0015EAC8((KagePacket *)(self->kageWork + offset));
        offset += sizeof(KagePacket);
    } while (left >= 0);
}

__attribute__((section(".text.cTaskManager_execute")))
int cTaskManager_execute(cTaskManager *self, void (*fn)(void), int pri)
{
    cTaskManagerVt *vt = self->vt;
    /* (char *): allocSlot's this is self moved by the entry's delta */
    int no = vt->allocSlot((char *)self + vt->allocDelta, pri);

    if (no != TASKMGR_NONE) {
        /* (cTaskWork *): works is the record array as bytes */
        func_002D5890((cTaskWork *)(self->works + no * TASKMGR_WORK_SIZE), fn);
    }
    func_002D5440(self, no);
    return no;
}

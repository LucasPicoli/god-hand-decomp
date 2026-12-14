/* sn-2.95.3-136 matched TU. */

#include "godhand/cMc.h"
#include "godhand/globals.h"
#include "godhand/cTaskWork.h"
#include "godhand/heapArena.h"
#include "godhand/cDvd.h"
#include "godhand/cTaskManager.h"

extern void func_0();
extern char cEvent_nullStr00[];
extern unsigned int D_00747A30;
extern void func_003A6C58(char *dst, char *src);
extern void cMc_Move(cMc *self);
extern void cMc_Trans(cMc *self);

extern void cMc_DllRelease(cMc *self);

/* Load the memory card module from disc into a heap block and link it.
 * With `pump` set the frame keeps running (move and draw) while the read
 * is pending. A failed link releases it again. The task reference is a typed
 * global: through a char array the address setup and the loop branch differ. */
__attribute__((section(".text.cMc_DllLoad")))
void cMc_DllLoad(cMc *self, int pump) {
    char name[0x80];
    int req;
    if (self->loaded == 1) return;
    if ((D_00747A30 & 0x400) != 0) {
        func_003A6C58(name, D_0044B0B0);
    } else {
        func_003A6C58(name, D_0044B0E8);
    }
    req = cDvd_ReadAlloc(&D_00583F20, name, &self->dll, &D_00754230, 0, 0, 0, 0);
    if (req == 0) return;
    while (cDvd_Check(&D_00583F20, req) != 0) {
        if (pump == 1) {
            cMc_Move(self);
            cMc_Trans(self);
        }
        cTaskWork_sleep(D_00752C00.cur, 1);
    }
    if (snDllLoaded(self->dll, 0) != 0) {
        cMc_DllRelease(self);
        return;
    }
    self->loaded = 1;
    func_0(cEvent_nullStr00);
}

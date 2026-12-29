/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/cScenario.h"
#include "godhand/gameWork.h"
#include "godhand/ptrVec.h"
#include "godhand/cObj.h"

extern void *cObjBaseArray_SearchOM(char *arr, long mask);

__attribute__((section(".text.cScenario_runExitFunc")))
/* Run exitFunc(exitArg) once. */
void cScenario_runExitFunc(cScenario *self) {
    void (*fp)(void *) = self->exitFunc;
    if (fp != 0) {
        fp(self->exitArg);
        self->exitFunc = 0;
    }
}

__attribute__((section(".text.cScenario_isOmBreak_2C51E8")))
/* isOmBreak for the object with this packed name. */
int cScenario_isOmBreak_2C51E8(cScenario *self, long name) {
    /* cObjBaseArray_SearchOM takes the list's handle as char * (0014fd98.c:3). */
    return cScenario_isOmBreak(self, cObjBaseArray_SearchOM((char *)&D_00754C58, name));
}

__attribute__((section(".text.ForwardListEntries_2C5470")))
void ForwardListEntries_2C5470(PtrVecRef *list) {
    void **s0;
    if (D_00747A78 & 0x08000000) return;
    for (s0 = list->v->begin; s0 < list->v->end; s0++) {
        func_00319520(*s0);
    }
}

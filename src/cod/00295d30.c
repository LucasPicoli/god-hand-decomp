/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEmWrap.h"

extern unsigned char D_0044A870[];
extern void func_0026E7A8(int a0, int a1);
extern void func_00297660(void *a0);

__attribute__((section(".text.cEmWrap_SetVital")))
void cEmWrap_SetVital(void *a0, int a1) {
    if (FindResolveActor_295978(a0)) {
        char *p = *(char **)((char *)a0 + 4);
        if (a1 >= *(short *)(p + 0x548)) {
            *(short *)(p + 0x54A) = *(unsigned short *)(p + 0x548);
        } else {
            *(short *)(p + 0x54A) = (short)a1;
        }
    }
}

__attribute__((section(".text.cEmWrap_SetRaderType")))
void cEmWrap_SetRaderType(void *a0, char a1) {
    if (FindResolveActor_295978(a0)) {
        *(char *)(*(char **)((char *)a0 + 4) + 0x531) = a1;
    }
}

__attribute__((section(".text.cEmWrap_setGoto")))
void cEmWrap_setGoto(cEmWrap *self, const cVec *pos, int kind, unsigned int reset, float time) {
    if (FindResolveActor_295978(self)) {
        if (self->actor->vital > 0) {
            if (func_003A5678(D_0044A870, self->actor->kind) == 0) {
                /* (cEm00 *): the wrapper's cEmActor is the enemy's view of the same object. */
                cEm00_setGoto((cEm00 *)self->actor, pos, kind, reset, time);
            }
        }
    }
}

__attribute__((section(".text.ResetObjectState_2962B0")))
void ResetObjectState_2962B0(void *a0) {
    *(int *)((char *)a0 + 0x38) = cCoreSave_getBlock180(&D_00569B70);
    func_00297660(a0);
    *(char *)((char *)a0 + 0x34) = 0;
    *(int *)((char *)a0 + 0) = 0;
}
